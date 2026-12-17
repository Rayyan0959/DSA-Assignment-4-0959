#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

// Helper for clean double-to-string formatting compatible with older MinGW too
string formatDouble(double val) {
    ostringstream oss;
    oss << fixed << setprecision(1) << val;
    return oss.str();
}

string formatInt(int val) {
    ostringstream oss;
    oss << val;
    return oss.str();
}

// ==========================================
// MANDATORY PROGRAM IDENTIFICATION BANNER
// ==========================================
void displayBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char dateStr[20];
    char timeStr[20];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", ltm);
    strftime(timeStr, sizeof(timeStr), "%I:%M:%S %p", ltm);

    cout << "====================================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 4\n";
    cout << "Student Name: Rayyan Elahi\n";
    cout << "Roll Number: F24-0959\n";
    cout << "Date       : " << dateStr << "\n";
    cout << "Time       : " << timeStr << "\n";
    cout << "Project    : Tarbela Ghazi Information & Navigation System\n";
    cout << "====================================================================\n\n";
}

// ==========================================
// PART 1: HASH TABLE (CHAINING & LINEAR PROBING)
// ==========================================
const int TABLE_SIZE = 15; // m = 11 + (59 % 5) = 15
const int RR = 59;

int computeAsciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.length(); i++) {
        sum += static_cast<unsigned char>(key[i]);
    }
    return sum;
}

int hashFunction(const string& key) {
    return (computeAsciiSum(key) + RR) % TABLE_SIZE;
}

struct HashNode {
    string key;
    HashNode* next;
    HashNode(const string& k) : key(k), next(NULL) {}
};

class ChainingHashTable {
private:
    HashNode* buckets[TABLE_SIZE];
    int itemCount;

public:
    ChainingHashTable() : itemCount(0) {
        for (int i = 0; i < TABLE_SIZE; i++) buckets[i] = NULL;
    }

    ~ChainingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = buckets[i];
            while (curr != NULL) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void insert(const string& key) {
        int idx = hashFunction(key);
        HashNode* newNode = new HashNode(key);
        if (buckets[idx] == NULL) {
            buckets[idx] = newNode;
        } else {
            cout << "  [Chaining Collision] Key \"" << key << "\" collided at index " << idx << "\n";
            HashNode* curr = buckets[idx];
            while (curr->next != NULL) curr = curr->next;
            curr->next = newNode;
        }
        itemCount++;
    }

    bool search(const string& key) const {
        int idx = hashFunction(key);
        HashNode* curr = buckets[idx];
        while (curr != NULL) {
            if (curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }

    bool remove(const string& key) {
        int idx = hashFunction(key);
        HashNode* curr = buckets[idx];
        HashNode* prev = NULL;
        while (curr != NULL) {
            if (curr->key == key) {
                if (prev == NULL) buckets[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                itemCount--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        cout << "\n  --- Chaining Hash Table (Size = " << TABLE_SIZE << ") ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "  Bucket [" << setw(2) << i << "]: ";
            if (buckets[i] == NULL) {
                cout << "NULL\n";
            } else {
                HashNode* curr = buckets[i];
                while (curr != NULL) {
                    cout << "[" << curr->key << "]";
                    if (curr->next != NULL) cout << " -> ";
                    curr = curr->next;
                }
                cout << " -> NULL\n";
            }
        }
        cout << fixed << setprecision(4);
        cout << "  Stored Keys: " << itemCount << " | Load Factor: "
             << (static_cast<double>(itemCount) / TABLE_SIZE) << "\n";
    }
};

class LinearProbingHashTable {
private:
    string table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    int totalCollisions;

public:
    LinearProbingHashTable() : totalCollisions(0) {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }

    void insert(const string& key) {
        int homeIdx = hashFunction(key);
        int idx = homeIdx;
        int probes = 0;

        while (occupied[idx]) {
            probes++;
            totalCollisions++;
            idx = (idx + 1) % TABLE_SIZE;
        }

        table[idx] = key;
        occupied[idx] = true;

        if (probes > 0) {
            cout << "  [Linear Probing Collision] \"" << key << "\" (Home=" << homeIdx
                 << ") had " << probes << " collision(s) -> Inserted at Index " << idx << "\n";
        } else {
            cout << "  [Direct Insert] \"" << key << "\" -> Inserted at Index " << idx << "\n";
        }
    }

    void display() const {
        cout << "\n  --- Linear Probing Hash Table (Size = " << TABLE_SIZE << ") ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "  Slot [" << setw(2) << i << "]: ";
            if (occupied[i]) cout << table[i] << "\n";
            else cout << "<EMPTY>\n";
        }
        cout << "  Total Insertion Collisions (Probes): " << totalCollisions << "\n";
    }
};

void runPart1() {
    cout << "\n================ PART 1: HASHING & COLLISION HANDLING ================\n";
    string keys[10] = {
        "Home of Rayyan Elahi",
        "Tarbela Dam",
        "Ghazi Barotha Barrage",
        "Main Bazar Ghazi",
        "THQ Hospital Ghazi",
        "Ghazi Bus Stand",
        "Government Degree College Ghazi",
        "Sobra City Park",
        "Qaziabad Market",
        "Tarbela Sports Complex"
    };

    cout << "1. Hash Index Calculations (m = 15, RR = 59):\n";
    for (int i = 0; i < 10; i++) {
        int sum = computeAsciiSum(keys[i]);
        int h = hashFunction(keys[i]);
        cout << "  " << setw(2) << (i + 1) << ". \"" << keys[i] << "\" | ASCII Sum = "
             << sum << " | h(key) = (" << sum << " + 59) % 15 = " << h << "\n";
    }

    cout << "\n2. Inserting into Separate Chaining Hash Table:\n";
    ChainingHashTable cht;
    for (int i = 0; i < 10; i++) cht.insert(keys[i]);
    cht.display();

    cout << "\n3. Searching & Deleting in Chaining Hash Table:\n";
    string existKey = "Tarbela Dam";
    string missingKey = "Haripur Railway Station";
    cout << "  Search Existing (\"" << existKey << "\"): " << (cht.search(existKey) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  Search Non-Existing (\"" << missingKey << "\"): " << (cht.search(missingKey) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  Deleting \"" << existKey << "\"...\n";
    cht.remove(existKey);
    cht.display();

    cout << "\n4. Inserting into Linear Probing Hash Table:\n";
    LinearProbingHashTable lpht;
    for (int i = 0; i < 10; i++) lpht.insert(keys[i]);
    lpht.display();
}

// ==========================================
// PART 2: BINARY SEARCH TREE (BST)
// ==========================================
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(NULL), right(NULL) {}
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, int key) {
        if (node == NULL) return new BSTNode(key);
        if (key < node->key) node->left = insertRec(node->left, key);
        else if (key > node->key) node->right = insertRec(node->right, key);
        return node;
    }

    void inorderRec(BSTNode* node) const {
        if (!node) return;
        inorderRec(node->left);
        cout << node->key << " ";
        inorderRec(node->right);
    }

    void preorderRec(BSTNode* node) const {
        if (!node) return;
        cout << node->key << " ";
        preorderRec(node->left);
        preorderRec(node->right);
    }

    void postorderRec(BSTNode* node) const {
        if (!node) return;
        postorderRec(node->left);
        postorderRec(node->right);
        cout << node->key << " ";
    }

    int heightRec(BSTNode* node) const {
        if (node == NULL) return -1; // Empty tree = -1, single node = 0
        int lh = heightRec(node->left);
        int rh = heightRec(node->right);
        return 1 + (lh > rh ? lh : rh);
    }

    BSTNode* minNode(BSTNode* node) const {
        BSTNode* curr = node;
        while (curr && curr->left != NULL) curr = curr->left;
        return curr;
    }

    BSTNode* deleteRec(BSTNode* node, int key) {
        if (node == NULL) return NULL;
        if (key < node->key) {
            node->left = deleteRec(node->left, key);
        } else if (key > node->key) {
            node->right = deleteRec(node->right, key);
        } else {
            if (node->left == NULL) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == NULL) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* succ = minNode(node->right);
            node->key = succ->key;
            node->right = deleteRec(node->right, succ->key);
        }
        return node;
    }

    void printStructureRec(BSTNode* node, int space) const {
        if (node == NULL) return;
        space += 6;
        printStructureRec(node->right, space);
        cout << "\n";
        for (int i = 6; i < space; i++) cout << " ";
        cout << node->key << "\n";
        printStructureRec(node->left, space);
    }

    void destroyRec(BSTNode* node) {
        if (!node) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    BST() : root(NULL) {}
    ~BST() { destroyRec(root); }

    void insert(int key) { root = insertRec(root, key); }
    void remove(int key) { root = deleteRec(root, key); }
    int getRootKey() const { return root ? root->key : -1; }

    bool search(int key) const {
        BSTNode* curr = root;
        while (curr != NULL) {
            if (key == curr->key) return true;
            curr = (key < curr->key) ? curr->left : curr->right;
        }
        return false;
    }

    int findMin() const {
        BSTNode* m = minNode(root);
        return m ? m->key : -1;
    }

    int findMax() const {
        BSTNode* curr = root;
        while (curr && curr->right != NULL) curr = curr->right;
        return curr ? curr->key : -1;
    }

    int getHeight() const { return heightRec(root); }

    void displayTraversals() const {
        cout << "  Inorder Traversal  : "; inorderRec(root); cout << "\n";
        cout << "  Preorder Traversal : "; preorderRec(root); cout << "\n";
        cout << "  Postorder Traversal: "; postorderRec(root); cout << "\n";
    }

    void displayTree() const {
        cout << "  BST Structure (Rotated 90 deg CCW, Root on Left):\n";
        printStructureRec(root, 0);
        cout << "\n";
    }
};

void runPart2() {
    cout << "\n================ PART 2: BINARY SEARCH TREE (BST) ================\n";
    int keys[10];
    cout << "1. Generated Keys (key_i = (59 + 13 * i) % 100):\n  ";
    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << "key_" << i << "=" << keys[i] << (i < 9 ? ", " : "\n");
    }

    BST tree;
    for (int i = 0; i < 10; i++) tree.insert(keys[i]);

    cout << "\n2. Initial BST Structure:\n";
    tree.displayTree();

    cout << "3. Traversals & Metrics:\n";
    tree.displayTraversals();
    cout << "  Tree Height (edges): " << tree.getHeight() << "\n";
    cout << "  Smallest Key       : " << tree.findMin() << "\n";
    cout << "  Largest Key        : " << tree.findMax() << "\n";

    int target = keys[5]; // key_5 = 24
    cout << "\n4. Searching for key_5 (" << target << "): "
         << (tree.search(target) ? "FOUND" : "NOT FOUND") << "\n";

    int rootVal = keys[0]; // key_0 = 59
    cout << "\n5. Deleting Root Node (key_0 = " << rootVal << ") using Inorder Successor...\n";
    tree.remove(rootVal);
    tree.displayTree();
    cout << "  Updated Inorder Traversal: ";
    tree.displayTraversals();
}

// ==========================================
// PARTS 3 & 4: WEIGHTED GRAPH, BFS, DFS, MIN-HEAP & DIJKSTRA
// ==========================================
const int NUM_VERTICES = 7;
const double INF_DIST = 1e9;

struct AdjNode {
    int dest;
    string destName;
    double weight;
    AdjNode* next;
    AdjNode(int d, const string& name, double w) : dest(d), destName(name), weight(w), next(NULL) {}
};

struct HeapItem {
    int vertex;
    double dist;
};

class BinaryMinHeap {
private:
    HeapItem heap[100];
    int heapSize;
    int opCount;

    bool isSmaller(const HeapItem& a, const HeapItem& b) const {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex; // Tie-breaker: smaller vertex first
    }

    void swapItems(int i, int j) {
        HeapItem temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (isSmaller(heap[idx], heap[parent])) {
                swapItems(idx, parent);
                idx = parent;
            } else break;
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int smallest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < heapSize && isSmaller(heap[left], heap[smallest])) smallest = left;
            if (right < heapSize && isSmaller(heap[right], heap[smallest])) smallest = right;

            if (smallest != idx) {
                swapItems(idx, smallest);
                idx = smallest;
            } else break;
        }
    }

public:
    BinaryMinHeap() : heapSize(0), opCount(0) {}

    bool isEmpty() const { return heapSize == 0; }

    void display(const string& operationLabel) {
        opCount++;
        if (opCount <= 5) {
            cout << "    [Heap Op #" << opCount << ": " << operationLabel << "] Internal Array: ";
            if (heapSize == 0) {
                cout << "[EMPTY]\n";
            } else {
                for (int i = 0; i < heapSize; i++) {
                    cout << "(v=" << heap[i].vertex << ", d=" << heap[i].dist << ")";
                    if (i < heapSize - 1) cout << " ";
                }
                cout << "\n";
            }
        }
    }

    void insert(int vertex, double dist) {
        heap[heapSize].vertex = vertex;
        heap[heapSize].dist = dist;
        heapSize++;
        heapifyUp(heapSize - 1);
        display("insert(v=" + formatInt(vertex) + ", d=" + formatDouble(dist) + ")");
    }

    HeapItem extractMin() {
        HeapItem minItem = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        if (heapSize > 0) heapifyDown(0);
        display("extractMin() -> (v=" + formatInt(minItem.vertex) + ", d=" + formatDouble(minItem.dist) + ")");
        return minItem;
    }
};

class CityGraph {
private:
    string locations[NUM_VERTICES];
    AdjNode* adj[NUM_VERTICES];

    // Insert neighbor sorted alphabetically by location name
    void addDirectedEdgeSorted(int u, int v, double w) {
        AdjNode* newNode = new AdjNode(v, locations[v], w);
        if (adj[u] == NULL || locations[v] < adj[u]->destName) {
            newNode->next = adj[u];
            adj[u] = newNode;
        } else {
            AdjNode* curr = adj[u];
            while (curr->next != NULL && curr->next->destName < locations[v]) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    void dfsHelper(int u, bool visited[]) const {
        visited[u] = true;
        cout << "[" << u << ": " << locations[u] << "] ";
        AdjNode* curr = adj[u];
        while (curr != NULL) {
            if (!visited[curr->dest]) {
                dfsHelper(curr->dest, visited);
            }
            curr = curr->next;
        }
    }

public:
    CityGraph() {
        locations[0] = "Ghazi Barotha Barrage";
        locations[1] = "Ghazi Bus Stand";
        locations[2] = "Government Degree College Ghazi";
        locations[3] = "Main Bazar Ghazi";
        locations[4] = "Sobra City Park";
        locations[5] = "THQ Hospital Ghazi";
        locations[6] = "Tarbela Dam";
        for (int i = 0; i < NUM_VERTICES; i++) adj[i] = NULL;
    }

    ~CityGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjNode* curr = adj[i];
            while (curr != NULL) {
                AdjNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void addRoad(int u, int v, double km) {
        addDirectedEdgeSorted(u, v, km);
        addDirectedEdgeSorted(v, u, km);
    }

    void displayVerticesAndAdjList() const {
        cout << "1. Seven Selected Locations (Tarbela Ghazi):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  Vertex " << i << ": " << locations[i] << "\n";
        }

        cout << "\n2. Weighted Adjacency List (Neighbors sorted alphabetically):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  [" << i << "] " << locations[i] << " -> ";
            AdjNode* curr = adj[i];
            while (curr != NULL) {
                cout << "(" << curr->dest << ": " << curr->destName << ", " << curr->weight << " km)";
                if (curr->next != NULL) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }

    void bfs(int startVertex) const {
        bool visited[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;

        int queue[50];
        int front = 0, rear = 0;

        visited[startVertex] = true;
        queue[rear++] = startVertex;

        cout << "  BFS Order from Vertex " << startVertex << " (" << locations[startVertex] << "):\n    ";
        while (front < rear) {
            int u = queue[front++];
            cout << "[" << u << ": " << locations[u] << "] ";
            AdjNode* curr = adj[u];
            while (curr != NULL) {
                if (!visited[curr->dest]) {
                    visited[curr->dest] = true;
                    queue[rear++] = curr->dest;
                }
                curr = curr->next;
            }
        }
        cout << "\n";
    }

    void dfs(int startVertex) const {
        bool visited[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;

        cout << "  DFS Order from Vertex " << startVertex << " (" << locations[startVertex] << "):\n    ";
        dfsHelper(startVertex, visited);
        cout << "\n";
    }

    void dijkstra(int startVertex, int destVertex) const {
        double dist[NUM_VERTICES];
        int parent[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) {
            dist[i] = INF_DIST;
            parent[i] = -1;
        }

        BinaryMinHeap pq;
        dist[startVertex] = 0.0;
        cout << "  First 5 Min-Heap Operations during Dijkstra Execution:\n";
        pq.insert(startVertex, 0.0);

        while (!pq.isEmpty()) {
            HeapItem top = pq.extractMin();
            int u = top.vertex;
            double d = top.dist;

            // Lazy deletion check
            if (d > dist[u]) continue;

            AdjNode* curr = adj[u];
            while (curr != NULL) {
                int v = curr->dest;
                double w = curr->weight;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.insert(v, dist[v]);
                }
                curr = curr->next;
            }
        }

        cout << "\n  Shortest Distances from Start Vertex " << startVertex << " (" << locations[startVertex] << "):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "    To [" << i << "] " << left << setw(33) << locations[i]
                 << ": " << fixed << setprecision(1) << dist[i] << " km\n";
        }

        // Reconstruct path to destVertex
        int path[NUM_VERTICES];
        int pathLen = 0;
        for (int v = destVertex; v != -1; v = parent[v]) {
            path[pathLen++] = v;
        }

        cout << "\n  Shortest Path from [" << startVertex << "] " << locations[startVertex]
             << " to [" << destVertex << "] " << locations[destVertex] << ":\n    ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << locations[path[i]] << " (" << path[i] << ")";
            if (i > 0) cout << " -> ";
        }
        cout << "\n  Total Shortest Distance: " << fixed << setprecision(1) << dist[destVertex] << " km\n";
    }
};

void runPart3And4() {
    cout << "\n================ PART 3 & PART 4: GRAPH, BFS, DFS & DIJKSTRA ================\n";
    CityGraph g;
    // 10 distinct bidirectional road connections (Driving mode, km)
    g.addRoad(3, 1, 1.2); // Main Bazar Ghazi <-> Ghazi Bus Stand
    g.addRoad(3, 5, 1.8); // Main Bazar Ghazi <-> THQ Hospital Ghazi
    g.addRoad(3, 2, 2.4); // Main Bazar Ghazi <-> Govt Degree College Ghazi
    g.addRoad(1, 0, 3.5); // Ghazi Bus Stand <-> Ghazi Barotha Barrage
    g.addRoad(1, 5, 1.5); // Ghazi Bus Stand <-> THQ Hospital Ghazi
    g.addRoad(5, 4, 4.2); // THQ Hospital Ghazi <-> Sobra City Park
    g.addRoad(2, 4, 3.1); // Govt Degree College Ghazi <-> Sobra City Park
    g.addRoad(2, 6, 6.8); // Govt Degree College Ghazi <-> Tarbela Dam
    g.addRoad(4, 6, 5.0); // Sobra City Park <-> Tarbela Dam
    g.addRoad(0, 2, 4.6); // Ghazi Barotha Barrage <-> Govt Degree College Ghazi

    g.displayVerticesAndAdjList();

    int startVertex = RR % 7;       // 59 % 7 = 3
    int destVertex = (RR + 3) % 7;  // 62 % 7 = 6

    cout << "\n3. Graph Traversals (Start Vertex = " << startVertex << "):\n";
    g.bfs(startVertex);
    g.dfs(startVertex);

    cout << "\n4. Dijkstra's Shortest Path Algorithm (Start = " << startVertex
         << ", Destination = " << destVertex << "):\n";
    g.dijkstra(startVertex, destVertex);
}

// ==========================================
// PART 5: TOPOLOGICAL SORTING (KAHN'S ALGORITHM) & CYCLE DETECTION
// ==========================================
void runKahnTopologicalSort(int adjMatrix[6][6], string courses[6]) {
    int indegree[6];
    for (int i = 0; i < 6; i++) indegree[i] = 0;

    for (int u = 0; u < 6; u++) {
        for (int v = 0; v < 6; v++) {
            if (adjMatrix[u][v] == 1) indegree[v]++;
        }
    }

    cout << "  Initial Indegrees: ";
    for (int i = 0; i < 6; i++) cout << "C" << i << "=" << indegree[i] << " ";
    cout << "\n";

    // Array-based queue
    int queue[20];
    int front = 0, rear = 0;
    for (int i = 0; i < 6; i++) {
        if (indegree[i] == 0) queue[rear++] = i;
    }

    int topoOrder[6];
    int processedCount = 0;

    while (front < rear) {
        int u = queue[front++];
        topoOrder[processedCount++] = u;

        for (int v = 0; v < 6; v++) {
            if (adjMatrix[u][v] == 1) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    queue[rear++] = v;
                }
            }
        }
    }

    if (processedCount == 6) {
        cout << "  Valid Topological Ordering Found (Processed " << processedCount << "/6 vertices):\n    ";
        for (int i = 0; i < 6; i++) {
            cout << "[" << topoOrder[i] << ": " << courses[topoOrder[i]] << "]";
            if (i < 5) cout << " -> ";
        }
        cout << "\n";
    } else {
        cout << "  [CYCLE DETECTED] Valid topological ordering does NOT exist! Only "
             << processedCount << " of 6 vertices could be processed.\n";
    }
}

void runPart5() {
    cout << "\n================ PART 5: TOPOLOGICAL SORT & CYCLE DETECTION ================\n";
    string courses[6] = {
        "Programming Fundamentals",
        "Object-Oriented Programming",
        "Discrete Structures",
        "Data Structures",
        "Database Systems",
        "Design & Analysis of Algorithms"
    };

    int dag[6][6];
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            dag[i][j] = 0;
        }
    }

    // 7 Directed Dependency Edges (A -> B means A is prerequisite for B)
    dag[0][1] = 1; // PF -> OOP
    dag[0][2] = 1; // PF -> Discrete Structures
    dag[1][3] = 1; // OOP -> Data Structures
    dag[2][3] = 1; // Discrete Structures -> Data Structures
    dag[1][4] = 1; // OOP -> Database Systems
    dag[3][5] = 1; // Data Structures -> Algorithms
    dag[4][5] = 1; // Database Systems -> Algorithms

    cout << "1. Initial Directed Acyclic Graph (DAG) Dependencies:\n";
    for (int u = 0; u < 6; u++) {
        for (int v = 0; v < 6; v++) {
            if (dag[u][v] == 1) {
                cout << "  (" << u << ") " << courses[u] << " -> (" << v << ") " << courses[v] << "\n";
            }
        }
    }

    cout << "\n2. Running Kahn's Algorithm on Acyclic Graph:\n";
    runKahnTopologicalSort(dag, courses);

    cout << "\n3. Introducing Reverse Edge: (1) OOP -> (0) Programming Fundamentals to create a cycle...\n";
    dag[1][0] = 1; // Reverse of existing edge 0 -> 1
    runKahnTopologicalSort(dag, courses);
}

int main() {
    int choice;
    do {
        displayBanner();
        cout << "MENU - SELECT PRACTICAL TASK:\n";
        cout << "  1. Part 1: Hash Table (Chaining & Linear Probing)\n";
        cout << "  2. Part 2: Binary Search Tree (BST)\n";
        cout << "  3. Parts 3 & 4: Graph (BFS, DFS) & Dijkstra with Min-Heap\n";
        cout << "  4. Part 5: Topological Sorting & Cycle Detection\n";
        cout << "  5. Run All Parts Sequentially\n";
        cout << "  0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runPart1(); break;
            case 2: runPart2(); break;
            case 3: runPart3And4(); break;
            case 4: runPart5(); break;
            case 5:
                runPart1();
                runPart2();
                runPart3And4();
                runPart5();
                break;
            case 0:
                cout << "Exiting Navigation System.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        if (choice != 0) {
            cout << "\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
            cout << "\n";
        }
    } while (choice != 0);

    return 0;
}
