#include <iostream>

template<typename T>
class Vector {
private:
    T* dataArray;
    int currentSize;
    int capacity;

public:
    Vector() {
        dataArray = nullptr;
        currentSize = 0;
        capacity = 0;
    }

    ~Vector() {
        delete[] dataArray;
    }

    void push(const T& value) {
        if (currentSize == capacity) {
            if (capacity == 0) {
                capacity = 4;
            } else {
                capacity = capacity * 2;
            }

            T* newDataArray = new T[capacity];
            
            for (int i = 0; i < currentSize; ++i) {
                newDataArray[i] = dataArray[i];
            }
            
            delete[] dataArray;
            dataArray = newDataArray;
        }
        
        dataArray[currentSize] = value;
        currentSize = currentSize + 1;
    }

    void clear() {
        currentSize = 0;
    }

    int size() const {
        return currentSize;
    }

    T& operator[](int index) {
        return dataArray[index];
    }

    const T& operator[](int index) const {
        return dataArray[index];
    }
};

struct Edge {
    int destination;
    long long weight;
};

struct FlowEdge {
    int destination;
    int reverseEdgeIndex;
    int capacity;
    long long cost;
};

class Matchmaker {
private:
    int numberOfNodes;
    int numberOfEdges;
    int maxNodesCapacity;
    int maxDpTableSize;

    Vector<Edge>* adjacencyList;
    Vector<FlowEdge>* flowAdjacencyList;

    int* colors;
    int* queue;
    int* parentNodes;
    int* parentEdges;
    
    long long* distances;
    long long* dpTable;
    
    bool* isInQueue;

    const long long INF = 1000000000000000000LL;

    void addFlowEdge(int fromNode, int toNode, int capacity, long long cost) {
        int indexInFromNode = flowAdjacencyList[fromNode].size();
        int indexInToNode = flowAdjacencyList[toNode].size();
        
        FlowEdge forwardEdge;
        forwardEdge.destination = toNode;
        forwardEdge.reverseEdgeIndex = indexInToNode;
        forwardEdge.capacity = capacity;
        forwardEdge.cost = cost;
        
        FlowEdge backwardEdge;
        backwardEdge.destination = fromNode;
        backwardEdge.reverseEdgeIndex = indexInFromNode;
        backwardEdge.capacity = 0;
        backwardEdge.cost = -cost;
        
        flowAdjacencyList[fromNode].push(forwardEdge);
        flowAdjacencyList[toNode].push(backwardEdge);
    }

    bool checkBipartite() {
        for (int i = 1; i <= numberOfNodes; ++i) {
            colors[i] = 0;
        }
        
        int queueHead = 0;
        int queueTail = 0;

        for (int i = 1; i <= numberOfNodes; ++i) {
            if (colors[i] == 0) {
                colors[i] = 1;
                queue[queueTail] = i;
                queueTail = queueTail + 1;
                
                while (queueHead < queueTail) {
                    int currentNode = queue[queueHead];
                    queueHead = queueHead + 1;
                    
                    for (int j = 0; j < adjacencyList[currentNode].size(); ++j) {
                        int neighborNode = adjacencyList[currentNode][j].destination;
                        
                        if (colors[neighborNode] == 0) {
                            if (colors[currentNode] == 1) {
                                colors[neighborNode] = 2;
                            } else {
                                colors[neighborNode] = 1;
                            }
                            
                            queue[queueTail] = neighborNode;
                            queueTail = queueTail + 1;
                            
                        } else if (colors[neighborNode] == colors[currentNode]) {
                            return false;
                        }
                    }
                }
            }
        }
        
        return true;
    }

    long long solveBipartite() {
        int sourceNode = 0;
        int sinkNode = numberOfNodes + 1;

        for (int i = 0; i <= sinkNode; ++i) {
            flowAdjacencyList[i].clear();
        }
        
        for (int currentNode = 1; currentNode <= numberOfNodes; ++currentNode) {
            if (colors[currentNode] == 1) {
                addFlowEdge(sourceNode, currentNode, 1, 0);
                
                for (int i = 0; i < adjacencyList[currentNode].size(); ++i) {
                    int neighborNode = adjacencyList[currentNode][i].destination;
                    long long edgeWeight = adjacencyList[currentNode][i].weight;
                    
                    addFlowEdge(currentNode, neighborNode, 1, -edgeWeight);
                }
            } else {
                addFlowEdge(currentNode, sinkNode, 1, 0);
            }
        }

        long long totalWeight = 0;
        int maxQueueSize = numberOfNodes + 5;

        while (true) {
            for (int i = 0; i <= sinkNode; ++i) {
                distances[i] = INF;
                isInQueue[i] = false;
            }
            
            int queueHead = 0;
            int queueTail = 0;
            
            distances[sourceNode] = 0;
            isInQueue[sourceNode] = true;
            queue[queueTail] = sourceNode;
            queueTail = queueTail + 1;

            while (queueHead != queueTail) {
                int currentNode = queue[queueHead];
                queueHead = queueHead + 1;
                
                if (queueHead == maxQueueSize) {
                    queueHead = 0;
                }
                
                isInQueue[currentNode] = false;

                for (int i = 0; i < flowAdjacencyList[currentNode].size(); ++i) {
                    FlowEdge& currentEdge = flowAdjacencyList[currentNode][i];
                    
                    if (currentEdge.capacity > 0) {
                        long long newDistance = distances[currentNode] + currentEdge.cost;
                        
                        if (distances[currentEdge.destination] > newDistance) {
                            distances[currentEdge.destination] = newDistance;
                            parentNodes[currentEdge.destination] = currentNode;
                            parentEdges[currentEdge.destination] = i;
                            
                            if (isInQueue[currentEdge.destination] == false) {
                                queue[queueTail] = currentEdge.destination;
                                queueTail = queueTail + 1;
                                
                                if (queueTail == maxQueueSize) {
                                    queueTail = 0;
                                }
                                
                                isInQueue[currentEdge.destination] = true;
                            }
                        }
                    }
                }
            }

            if (distances[sinkNode] >= 0) {
                break;
            }

            totalWeight = totalWeight + (-distances[sinkNode]);
            
            int backtrackingNode = sinkNode;
            while (backtrackingNode != sourceNode) {
                int previousNode = parentNodes[backtrackingNode];
                int previousEdgeIndex = parentEdges[backtrackingNode];
                int reverseEdgeIndex = flowAdjacencyList[previousNode][previousEdgeIndex].reverseEdgeIndex;

                flowAdjacencyList[previousNode][previousEdgeIndex].capacity -= 1;
                flowAdjacencyList[backtrackingNode][reverseEdgeIndex].capacity += 1;
                
                backtrackingNode = previousNode;
            }
        }
        
        return totalWeight;
    }

    long long solveGeneralDP() {
        if (numberOfNodes > 24) {
            return 0;
        }

        int maxMaskValue = 1 << numberOfNodes;
        
        for (int i = 0; i < maxMaskValue; ++i) {
            dpTable[i] = -1;
        }
        
        dpTable[0] = 0;
        long long maximumResult = 0;

        for (int currentMask = 0; currentMask < maxMaskValue; ++currentMask) {
            if (dpTable[currentMask] == -1) {
                continue;
            }
            
            if (dpTable[currentMask] > maximumResult) {
                maximumResult = dpTable[currentMask];
            }

            int firstUnmatchedNode = -1;
            for (int i = 0; i < numberOfNodes; ++i) {
                if ((currentMask & (1 << i)) == 0) {
                    firstUnmatchedNode = i + 1;
                    break;
                }
            }
            
            if (firstUnmatchedNode == -1) {
                continue;
            }

            int skipNodeMask = currentMask | (1 << (firstUnmatchedNode - 1));
            if (dpTable[skipNodeMask] < dpTable[currentMask]) {
                dpTable[skipNodeMask] = dpTable[currentMask];
            }

            for (int i = 0; i < adjacencyList[firstUnmatchedNode].size(); ++i) {
                int neighborNode = adjacencyList[firstUnmatchedNode][i].destination;
                long long relationWeight = adjacencyList[firstUnmatchedNode][i].weight;
                
                if ((currentMask & (1 << (neighborNode - 1))) == 0) {
                    int matchedMask = currentMask | (1 << (firstUnmatchedNode - 1)) | (1 << (neighborNode - 1));
                    long long calculatedWeight = dpTable[currentMask] + relationWeight;
                    
                    if (dpTable[matchedMask] < calculatedWeight) {
                        dpTable[matchedMask] = calculatedWeight;
                    }
                }
            }
        }
        
        return maximumResult;
    }

public:
    Matchmaker() {
        numberOfNodes = 0;
        numberOfEdges = 0;
        maxNodesCapacity = 0;
        maxDpTableSize = 0;
        
        adjacencyList = nullptr;
        flowAdjacencyList = nullptr;
        
        colors = nullptr;
        queue = nullptr;
        parentNodes = nullptr;
        parentEdges = nullptr;
        
        distances = nullptr;
        dpTable = nullptr;
        isInQueue = nullptr;
    }

    ~Matchmaker() {
        delete[] adjacencyList;
        delete[] flowAdjacencyList;
        
        delete[] colors;
        delete[] queue;
        delete[] parentNodes;
        delete[] parentEdges;
        
        delete[] distances;
        delete[] dpTable;
        delete[] isInQueue;
    }

    void reset(int newNumberOfNodes) {
        numberOfNodes = newNumberOfNodes;
        int neededCapacity = numberOfNodes + 5;
        
        if (neededCapacity > maxNodesCapacity) {
            maxNodesCapacity = neededCapacity;
            
            delete[] adjacencyList; 
            adjacencyList = new Vector<Edge>[maxNodesCapacity];
            
            delete[] flowAdjacencyList; 
            flowAdjacencyList = new Vector<FlowEdge>[maxNodesCapacity];
            
            delete[] colors; 
            colors = new int[maxNodesCapacity];
            
            delete[] queue; 
            queue = new int[maxNodesCapacity];
            
            delete[] parentNodes; 
            parentNodes = new int[maxNodesCapacity];
            
            delete[] parentEdges; 
            parentEdges = new int[maxNodesCapacity];
            
            delete[] distances; 
            distances = new long long[maxNodesCapacity];
            
            delete[] isInQueue; 
            isInQueue = new bool[maxNodesCapacity];
        }

        int requiredDpSize = 0;
        if (numberOfNodes <= 24) {
            requiredDpSize = (1 << numberOfNodes);
        }
        
        if (requiredDpSize > maxDpTableSize) {
            delete[] dpTable;
            dpTable = new long long[requiredDpSize];
            maxDpTableSize = requiredDpSize;
        }

        for (int i = 0; i <= numberOfNodes + 1; ++i) {
            adjacencyList[i].clear();
        }
    }

    void addEdge(int nodeU, int nodeV, long long edgeWeight) {
        Edge forwardEdge;
        forwardEdge.destination = nodeV;
        forwardEdge.weight = edgeWeight;
        adjacencyList[nodeU].push(forwardEdge);
        
        Edge backwardEdge;
        backwardEdge.destination = nodeU;
        backwardEdge.weight = edgeWeight;
        adjacencyList[nodeV].push(backwardEdge);
    }

    long long solve() {
        if (checkBipartite() == true) {
            return solveBipartite();
        } else {
            return solveGeneralDP();
        }
    }
};

int main() {
    std::ios_base::sync_with_stdio(false); 
    std::cin.tie(NULL);
    
    int numberOfTestCases; 
    if (!(std::cin >> numberOfTestCases)) {
        return 0;
    }
    
    Matchmaker matchmakerSystem;
    
    for (int currentTest = 0; currentTest < numberOfTestCases; ++currentTest) {
        int numberOfPeople;
        int numberOfRelations;
        
        std::cin >> numberOfPeople >> numberOfRelations;
        
        matchmakerSystem.reset(numberOfPeople);
        
        for (int currentRelation = 0; currentRelation < numberOfRelations; ++currentRelation) {
            int personA;
            int personB;
            long long relationPotential;
            
            std::cin >> personA >> personB >> relationPotential;
            
            matchmakerSystem.addEdge(personA, personB, relationPotential);
        }
        
        long long maxTotalPotential = matchmakerSystem.solve();
        std::cout << maxTotalPotential << "\n";
    }
    
    return 0;
}