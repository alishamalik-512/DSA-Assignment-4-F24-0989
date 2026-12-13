#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <limits>
using namespace std;

const int RR = 89;
const int TABLE_SIZE = 11 + (RR % 5);
const int V = 7;
const int INF = 1000000000;

const string STUDENT_NAME = "Alisha Malik";
const string ROLL_NO = "F24-0989";

const string hashKeys[10] = {
    "Home of Alisha Malik",
    "Attock City Junction Railway Station",
    "Main Bus Stand Attock City",
    "Jinnah Park Attock",
    "Asfand Yar Bukhari Shaheed Park",
    "Sarafa Bazar Attock",
    "E Library Attock",
    "Fawara Chowk Attock",
    "Lalazar Hockey Stadium Attock",
    "Nafees Chowk Attock"
};

const string locationNames[V] = {
    "Attock City Junction Railway Station",
    "E Library Attock",
    "Fawara Chowk Attock",
    "Jinnah Park Attock",
    "Main Bus Stand Attock City",
    "Nafees Chowk Attock",
    "Sarafa Bazar Attock"
};

// ==================== BANNER ====================

void showBanner() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    char dateTime[80];
    strftime(dateTime, sizeof(dateTime),
             "%d-%m-%Y %I:%M:%S %p", ltm);

    cout << "============================================================\n";
    cout << "       UNIVERSITY/CITY INFORMATION AND NAVIGATION SYSTEM\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4\n";
    cout << "Student: " << STUDENT_NAME
         << "    Roll No: " << ROLL_NO << "\n";
    cout << "Date and Time: " << dateTime << "\n";
    cout << "============================================================\n";
}

// ==================== PART 1: HASH TABLE ====================

struct ChainNode {
    string key;
    ChainNode *next;

    ChainNode(const string &k) {
        key = k;
        next = NULL;
    }
};

int hashFunction(const string &key) {
    int sum = 0;

    for (size_t i = 0; i < key.length(); ++i) {
        sum += (unsigned char)key[i];
    }

    return (sum + RR) % TABLE_SIZE;
}

void displayChaining(ChainNode *table[]) {
    cout << "\nSEPARATE CHAINING TABLE\n";

    for (int i = 0; i < TABLE_SIZE; ++i) {
        cout << "Index " << setw(2) << i << " : ";

        ChainNode *p = table[i];

        if (p == NULL) {
            cout << "EMPTY";
        }

        while (p != NULL) {
            cout << "[" << p->key << "]";

            if (p->next != NULL) {
                cout << " -> ";
            }

            p = p->next;
        }

        cout << "\n";
    }
}

bool searchChaining(ChainNode *table[], const string &key) {
    int index = hashFunction(key);

    ChainNode *p = table[index];

    while (p != NULL) {
        if (p->key == key) {
            return true;
        }

        p = p->next;
    }

    return false;
}

bool deleteChaining(ChainNode *table[], const string &key) {
    int index = hashFunction(key);

    ChainNode *p = table[index];
    ChainNode *prev = NULL;

    while (p != NULL) {
        if (p->key == key) {
            if (prev != NULL) {
                prev->next = p->next;
            } else {
                table[index] = p->next;
            }

            delete p;
            return true;
        }

        prev = p;
        p = p->next;
    }

    return false;
}

void runHashTable() {
    ChainNode *chain[TABLE_SIZE];

    for (int i = 0; i < TABLE_SIZE; ++i) {
        chain[i] = NULL;
    }

    string linear[TABLE_SIZE];
    bool occupied[TABLE_SIZE] = {false};

    int chainCollisions = 0;
    int linearCollisions = 0;

    cout << "\n========== PART 1: HASH TABLE AND COLLISION HANDLING ==========\n";

    cout << "Hash table size = 11 + (89 mod 5) = "
         << TABLE_SIZE << "\n";

    cout << "Hash function: h(key) = (ASCII Sum(key) + 89) mod 15\n";

    cout << "\nKEY HASH INDEX CALCULATIONS AND CHAINING INSERTION\n";

    for (int i = 0; i < 10; ++i) {
        int sum = 0;

        for (size_t j = 0; j < hashKeys[i].length(); ++j) {
            sum += (unsigned char)hashKeys[i][j];
        }

        int index = hashFunction(hashKeys[i]);

        cout << i + 1 << ". " << hashKeys[i] << "\n";
        cout << "   ASCII Sum = " << sum
             << ", Index = (" << sum << " + 89) mod 15 = "
             << index << "\n";

        ChainNode *node = new ChainNode(hashKeys[i]);

        if (chain[index] == NULL) {
            chain[index] = node;
        } else {
            ++chainCollisions;

            ChainNode *p = chain[index];

            while (p->next != NULL) {
                p = p->next;
            }

            p->next = node;
        }
    }

    displayChaining(chain);

    cout << "\nKEYS THAT COLLIDE IN SEPARATE CHAINING:\n";

    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (chain[i] != NULL && chain[i]->next != NULL) {
            cout << "Index " << i << ": ";

            ChainNode *p = chain[i];

            while (p != NULL) {
                cout << p->key;

                if (p->next != NULL) {
                    cout << " | ";
                }

                p = p->next;
            }

            cout << "\n";
        }
    }

    cout << "Separate chaining insertion collisions = "
         << chainCollisions << "\n";

    cout << "\nSearch existing key: " << hashKeys[0] << " -> ";

    if (searchChaining(chain, hashKeys[0])) {
        cout << "FOUND\n";
    } else {
        cout << "NOT FOUND\n";
    }

    cout << "Search missing key: Attock Fort -> ";

    if (searchChaining(chain, "Attock Fort")) {
        cout << "FOUND\n";
    } else {
        cout << "NOT FOUND\n";
    }

    cout << "Load factor before deletion = 10 / 15 = "
         << fixed << setprecision(3)
         << 10.0 / TABLE_SIZE << "\n";

    cout << "Delete existing key: " << hashKeys[9] << " -> ";

    if (deleteChaining(chain, hashKeys[9])) {
        cout << "DELETED\n";
    } else {
        cout << "NOT FOUND\n";
    }

    displayChaining(chain);

    cout << "Load factor after deletion = 9 / 15 = "
         << 9.0 / TABLE_SIZE << "\n";

    cout << "\nLINEAR PROBING USING THE SAME ORIGINAL 10 KEYS\n";

    for (int i = 0; i < 10; ++i) {
        int home = hashFunction(hashKeys[i]);
        int pos = home;
        int probes = 0;

        while (occupied[pos] && probes < TABLE_SIZE) {
            ++linearCollisions;

            cout << "Collision for '" << hashKeys[i]
                 << "' at index " << pos
                 << "; checking next slot.\n";

            pos = (pos + 1) % TABLE_SIZE;
            ++probes;
        }

        if (probes == TABLE_SIZE) {
            cout << "Could not insert key: table is full.\n";
        } else {
            linear[pos] = hashKeys[i];
            occupied[pos] = true;

            cout << "Inserted '" << hashKeys[i]
                 << "' at index " << pos
                 << " (home index " << home << ")\n";
        }
    }

    cout << "\nLINEAR PROBING TABLE\n";

    for (int i = 0; i < TABLE_SIZE; ++i) {
        cout << "Index " << setw(2) << i << " : ";

        if (occupied[i]) {
            cout << linear[i];
        } else {
            cout << "EMPTY";
        }

        cout << "\n";
    }

    cout << "Linear probing insertion collisions = "
         << linearCollisions << "\n";

    cout << "\nCOMPARISON OF BOTH METHODS\n";

    cout << "Separate Chaining collisions = "
         << chainCollisions << "\n";

    cout << "Linear Probing collisions = "
         << linearCollisions << "\n";

    if (chainCollisions < linearCollisions) {
        cout << "Separate Chaining had fewer counted collisions.\n";
    } else if (linearCollisions < chainCollisions) {
        cout << "Linear Probing had fewer counted collisions.\n";
    } else {
        cout << "Both methods had the same counted collisions.\n";
    }

    for (int i = 0; i < TABLE_SIZE; ++i) {
        ChainNode *p = chain[i];

        while (p != NULL) {
            ChainNode *next = p->next;
            delete p;
            p = next;
        }
    }
}

// ==================== PART 2: BINARY SEARCH TREE ====================

struct BSTNode {
    int key;
    BSTNode *left;
    BSTNode *right;

    BSTNode(int k) {
        key = k;
        left = NULL;
        right = NULL;
    }
};

BSTNode *bstInsert(BSTNode *root, int key) {
    if (root == NULL) {
        return new BSTNode(key);
    }

    if (key < root->key) {
        root->left = bstInsert(root->left, key);
    } else if (key > root->key) {
        root->right = bstInsert(root->right, key);
    }

    return root;
}

bool bstSearch(BSTNode *root, int key) {
    if (root == NULL) {
        return false;
    }

    if (root->key == key) {
        return true;
    }

    if (key < root->key) {
        return bstSearch(root->left, key);
    }

    return bstSearch(root->right, key);
}

BSTNode *bstMinimum(BSTNode *root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }

    return root;
}

BSTNode *bstDelete(BSTNode *root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = bstDelete(root->left, key);
    } else if (key > root->key) {
        root->right = bstDelete(root->right, key);
    } else {
        if (root->left == NULL) {
            BSTNode *r = root->right;
            delete root;
            return r;
        }

        if (root->right == NULL) {
            BSTNode *l = root->left;
            delete root;
            return l;
        }

        BSTNode *successor = bstMinimum(root->right);

        root->key = successor->key;

        root->right = bstDelete(root->right, successor->key);
    }

    return root;
}

void inorder(BSTNode *r) {
    if (r != NULL) {
        inorder(r->left);
        cout << r->key << " ";
        inorder(r->right);
    }
}

void preorder(BSTNode *r) {
    if (r != NULL) {
        cout << r->key << " ";
        preorder(r->left);
        preorder(r->right);
    }
}

void postorder(BSTNode *r) {
    if (r != NULL) {
        postorder(r->left);
        postorder(r->right);
        cout << r->key << " ";
    }
}

int treeHeight(BSTNode *r) {
    if (r == NULL) {
        return -1;
    }

    int l = treeHeight(r->left);
    int right = treeHeight(r->right);

    return (l > right ? l : right) + 1;
}

void displayBST(BSTNode *r, int space = 0) {
    if (r == NULL) {
        return;
    }

    space += 5;

    displayBST(r->right, space);

    cout << "\n";

    for (int i = 5; i < space; ++i) {
        cout << ' ';
    }

    cout << r->key << "\n";

    displayBST(r->left, space);
}

void destroyBST(BSTNode *r) {
    if (r != NULL) {
        destroyBST(r->left);
        destroyBST(r->right);
        delete r;
    }
}

void runBST() {
    cout << "\n========== PART 2: BINARY SEARCH TREE ==========\n";

    int keys[10];

    cout << "Generated keys: ";

    for (int i = 0; i < 10; ++i) {
        keys[i] = (RR + 13 * i) % 100;

        cout << keys[i];

        if (i < 9) {
            cout << ", ";
        }
    }

    cout << "\nInsertion order: i = 0 to 9\n";

    BSTNode *root = NULL;

    for (int i = 0; i < 10; ++i) {
        root = bstInsert(root, keys[i]);
    }

    cout << "\nBST STRUCTURE BEFORE ROOT DELETION:\n";

    displayBST(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nTree height in edges = "
         << treeHeight(root) << "\n";

    BSTNode *mn = bstMinimum(root);
    BSTNode *mx = root;

    while (mx != NULL && mx->right != NULL) {
        mx = mx->right;
    }

    if (mn != NULL) {
        cout << "Smallest key = " << mn->key << "\n";
    }

    if (mx != NULL) {
        cout << "Largest key = " << mx->key << "\n";
    }

    cout << "Search key_5 = " << keys[5] << " -> ";

    if (bstSearch(root, keys[5])) {
        cout << "FOUND\n";
    } else {
        cout << "NOT FOUND\n";
    }

    cout << "\nDelete root key_0 = " << keys[0]
         << " using inorder successor.\n";

    root = bstDelete(root, keys[0]);

    cout << "UPDATED BST STRUCTURE:\n";

    displayBST(root);

    cout << "Updated inorder: ";
    inorder(root);

    cout << "\n";

    destroyBST(root);
}

// ==================== PART 3: GRAPH, BFS AND DFS ====================

struct Road {
    int to;
    int weight;
};

vector<Road> graph[V];

bool graphReady = false;

void clearGraph() {
    for (int i = 0; i < V; ++i) {
        graph[i].clear();
    }

    graphReady = false;
}

bool roadExists(int a, int b) {
    for (size_t i = 0; i < graph[a].size(); ++i) {
        if (graph[a][i].to == b) {
            return true;
        }
    }

    return false;
}

void addRoad(int a, int b, int weight) {
    Road road1;
    road1.to = b;
    road1.weight = weight;

    graph[a].push_back(road1);

    Road road2;
    road2.to = a;
    road2.weight = weight;

    graph[b].push_back(road2);
}

void sortedNeighbours(int u, int out[], int &count) {
    count = 0;

    for (size_t i = 0; i < graph[u].size(); ++i) {
        out[count++] = graph[u][i].to;
    }

    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (locationNames[out[j]] > locationNames[out[j + 1]]) {
                int t = out[j];
                out[j] = out[j + 1];
                out[j + 1] = t;
            }
        }
    }
}

void displayAdjacencyList() {
    cout << "\nADJACENCY LIST (road distances in km)\n";

    for (int i = 0; i < V; ++i) {
        cout << i << " - " << locationNames[i] << " : ";

        int nbr[V];
        int count = 0;

        sortedNeighbours(i, nbr, count);

        for (int j = 0; j < count; ++j) {
            int w = 0;

            for (size_t k = 0; k < graph[i].size(); ++k) {
                if (graph[i][k].to == nbr[j]) {
                    w = graph[i][k].weight;
                }
            }

            cout << nbr[j] << " (" << locationNames[nbr[j]]
                 << ", " << fixed << setprecision(2)
                 << w / 100.0 << " km)  ";
        }

        if (count == 0) {
            cout << "No roads";
        }

        cout << "\n";
    }
}

void bfs(int start) {
    bool visited[V] = {false};

    int q[100];
    int front = 0;
    int rear = 0;

    visited[start] = true;
    q[rear++] = start;

    cout << "BFS order: ";

    while (front < rear) {
        int u = q[front++];

        cout << u << " (" << locationNames[u] << ")  ";

        int nbr[V];
        int count;

        sortedNeighbours(u, nbr, count);

        for (int i = 0; i < count; ++i) {
            if (!visited[nbr[i]]) {
                visited[nbr[i]] = true;
                q[rear++] = nbr[i];
            }
        }
    }

    cout << "\n";
}

void dfsVisit(int u, bool visited[]) {
    visited[u] = true;

    cout << u << " (" << locationNames[u] << ")  ";

    int nbr[V];
    int count;

    sortedNeighbours(u, nbr, count);

    for (int i = 0; i < count; ++i) {
        if (!visited[nbr[i]]) {
            dfsVisit(nbr[i], visited);
        }
    }
}

void dfs(int start) {
    bool visited[V] = {false};

    cout << "DFS order: ";

    dfsVisit(start, visited);

    cout << "\n";
}

bool graphConnected() {
    bool visited[V] = {false};

    int q[100];
    int front = 0;
    int rear = 0;
    int total = 0;

    visited[0] = true;
    q[rear++] = 0;

    while (front < rear) {
        int u = q[front++];
        ++total;

        for (size_t i = 0; i < graph[u].size(); ++i) {
            int v = graph[u][i].to;

            if (!visited[v]) {
                visited[v] = true;
                q[rear++] = v;
            }
        }
    }

    return total == V;
}

void runGraph() {
    clearGraph();

    cout << "\n========== PART 3: GRAPH, BFS AND DFS ==========\n";

    cout << "Selected Attock locations:\n";

    for (int i = 0; i < V; ++i) {
        cout << i << " = " << locationNames[i] << "\n";
    }

    cout << "\nEnter 10 different bidirectional road connections.\n";
    cout << "Use Google Maps driving distances in km.\n";
    cout << "Use the same travel mode for all roads.\n";

    int entered = 0;

    while (entered < 10) {
        int a, b;
        double km;

        cout << "Road " << entered + 1 << " (from to km): ";

        if (!(cin >> a >> b >> km)) {
            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Enter two vertex numbers and a positive distance.\n";

            continue;
        }

        if (a < 0 || a >= V || b < 0 || b >= V ||
            a == b || km <= 0 || roadExists(a, b)) {

            cout << "Invalid or duplicate road. Try again.\n";

            continue;
        }

        addRoad(a, b, (int)(km * 100.0 + 0.5));

        ++entered;
    }

    if (!graphConnected()) {
        cout << "\nThe graph is not connected.\n";
        cout << "Please run option 3 again and enter roads connecting all seven locations.\n";

        clearGraph();

        return;
    }

    graphReady = true;

    cout << "\nConnectivity check: all seven vertices are connected.\n";

    displayAdjacencyList();

    int start = RR % V;

    cout << "\nPersonalized starting vertex = 89 mod 7 = "
         << start << "\n";

    bfs(start);
    dfs(start);

    cout << "\nSave three original Google Maps route screenshots separately for your report.\n";
}

// ==================== PART 4: DIJKSTRA AND MIN-HEAP ====================

struct HeapItem {
    int distance;
    int vertex;
};

class MinHeap {
    HeapItem a[1000];
    int n;

    bool smaller(const HeapItem &x, const HeapItem &y) {
        if (x.distance != y.distance) {
            return x.distance < y.distance;
        }

        return x.vertex < y.vertex;
    }

    void swapItems(int i, int j) {
        HeapItem t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

public:
    MinHeap() {
        n = 0;
    }

    bool empty() const {
        return n == 0;
    }

    void display() const {
        cout << "Heap array: ";

        if (n == 0) {
            cout << "EMPTY";
        }

        for (int i = 0; i < n; ++i) {
            cout << "(vertex " << a[i].vertex
                 << ", " << fixed << setprecision(2)
                 << a[i].distance / 100.0 << " km) ";
        }

        cout << "\n";
    }

    void insert(int distance, int vertex, int &shown) {
        if (n >= 1000) {
            return;
        }

        a[n].distance = distance;
        a[n].vertex = vertex;

        int i = n++;

        while (i > 0) {
            int p = (i - 1) / 2;

            if (!smaller(a[i], a[p])) {
                break;
            }

            swapItems(i, p);
            i = p;
        }

        if (shown < 5) {
            ++shown;

            cout << "Successful heap operation " << shown
                 << ": insert(vertex " << vertex
                 << ", distance " << fixed << setprecision(2)
                 << distance / 100.0 << " km)\n";

            display();
        }
    }

    HeapItem extractMin(int &shown) {
        HeapItem result = a[0];

        --n;

        if (n > 0) {
            a[0] = a[n];

            int i = 0;

            while (true) {
                int l = 2 * i + 1;
                int r = 2 * i + 2;
                int smallestIndex = i;

                if (l < n && smaller(a[l], a[smallestIndex])) {
                    smallestIndex = l;
                }

                if (r < n && smaller(a[r], a[smallestIndex])) {
                    smallestIndex = r;
                }

                if (smallestIndex == i) {
                    break;
                }

                swapItems(i, smallestIndex);
                i = smallestIndex;
            }
        }

        if (shown < 5) {
            ++shown;

            cout << "Successful heap operation " << shown
                 << ": extractMin(vertex " << result.vertex
                 << ", distance " << fixed << setprecision(2)
                 << result.distance / 100.0 << " km)\n";

            display();
        }

        return result;
    }
};

void runDijkstra() {
    cout << "\n========== PART 4: DIJKSTRA WITH OWN MIN-HEAP ==========\n";

    if (!graphReady) {
        cout << "Graph not available.\n";
        cout << "Run menu option 3 first and enter the 10 road distances.\n";

        return;
    }

    int start = RR % V;
    int destination = (RR + 3) % V;

    int dist[V];
    int parent[V];

    for (int i = 0; i < V; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }

    MinHeap heap;

    int heapOperationsShown = 0;

    dist[start] = 0;

    cout << "Starting vertex = " << start
         << ", destination vertex = " << destination << "\n";

    cout << "\nFIRST FIVE SUCCESSFUL HEAP OPERATIONS:\n";

    heap.insert(0, start, heapOperationsShown);

    while (!heap.empty()) {
        HeapItem item = heap.extractMin(heapOperationsShown);

        int u = item.vertex;

        if (item.distance > dist[u]) {
            continue;
        }

        for (size_t i = 0; i < graph[u].size(); ++i) {
            int v = graph[u][i].to;
            int w = graph[u][i].weight;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;

                heap.insert(dist[v], v, heapOperationsShown);
            }
        }
    }

    cout << "\nSHORTEST DISTANCES AND PREDECESSORS FROM VERTEX "
         << start << "\n";

    for (int i = 0; i < V; ++i) {
        cout << i << " (" << locationNames[i] << "): ";

        if (dist[i] == INF) {
            cout << "UNREACHABLE";
        } else {
            cout << fixed << setprecision(2)
                 << dist[i] / 100.0 << " km";
        }

        cout << ", predecessor = ";

        if (parent[i] == -1) {
            cout << "NONE";
        } else {
            cout << parent[i] << " (" << locationNames[parent[i]] << ")";
        }

        cout << "\n";
    }

    if (dist[destination] == INF) {
        cout << "No route exists to destination.\n";
        return;
    }

    int path[V];
    int count = 0;
    int current = destination;

    while (current != -1 && count < V) {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nShortest path from " << start
         << " to " << destination << ": ";

    for (int i = count - 1; i >= 0; --i) {
        cout << path[i];

        if (i > 0) {
            cout << " -> ";
        }
    }

    cout << "\nPath locations: ";

    for (int i = count - 1; i >= 0; --i) {
        cout << locationNames[path[i]];

        if (i > 0) {
            cout << " -> ";
        }
    }

    cout << "\nTotal shortest distance = "
         << fixed << setprecision(2)
         << dist[destination] / 100.0 << " km\n";

    cout << "\nA min-heap quickly selects the vertex with the smallest tentative distance.\n";

    cout << "With an adjacency list and binary min-heap, "
         << "Dijkstra's time complexity is O((V + E) log V).\n";
}

// ==================== PART 5: TOPOLOGICAL SORTING ====================

const int C = 6;

const string courseNames[C] = {
    "Programming Fundamentals",
    "Object-Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

bool dependency[C][C];

void addDependency(int from, int to) {
    dependency[from][to] = true;
}

bool topologicalSort(bool showSteps) {
    int indegree[C] = {0};

    for (int i = 0; i < C; ++i) {
        for (int j = 0; j < C; ++j) {
            if (dependency[i][j]) {
                ++indegree[j];
            }
        }
    }

    if (showSteps) {
        cout << "INDEGREES:\n";

        for (int i = 0; i < C; ++i) {
            cout << courseNames[i] << " = "
                 << indegree[i] << "\n";
        }
    }

    int q[100];
    int front = 0;
    int rear = 0;

    for (int i = 0; i < C; ++i) {
        if (indegree[i] == 0) {
            q[rear++] = i;
        }
    }

    if (showSteps) {
        cout << "\nInitial zero-indegree vertices: ";

        for (int i = front; i < rear; ++i) {
            cout << courseNames[q[i]] << " | ";
        }

        cout << "\n";
    }

    int order[C];
    int processed = 0;

    while (front < rear) {
        int u = q[front++];

        order[processed++] = u;

        if (showSteps) {
            cout << "Process: " << courseNames[u] << "\n";
        }

        for (int v = 0; v < C; ++v) {
            if (dependency[u][v]) {
                --indegree[v];

                if (showSteps) {
                    cout << "  Indegree of "
                         << courseNames[v]
                         << " becomes " << indegree[v] << "\n";
                }

                if (indegree[v] == 0) {
                    q[rear++] = v;
                }
            }
        }
    }

    if (processed == C) {
        cout << "\nValid topological order: ";

        for (int i = 0; i < processed; ++i) {
            cout << courseNames[order[i]];

            if (i < processed - 1) {
                cout << " -> ";
            }
        }

        cout << "\nProcessed vertices = "
             << processed << " of " << C << "\n";

        return true;
    }

    cout << "\nCycle detected: no valid topological ordering exists.\n";

    cout << "Processed vertices = "
         << processed << " of " << C << "\n";

    return false;
}

void runTopological() {
    cout << "\n========== PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION ==========\n";

    for (int i = 0; i < C; ++i) {
        for (int j = 0; j < C; ++j) {
            dependency[i][j] = false;
        }
    }

    // Initial directed acyclic graph with eight edges.

    addDependency(0, 1);
    addDependency(0, 2);
    addDependency(1, 3);
    addDependency(1, 4);
    addDependency(2, 3);
    addDependency(2, 4);
    addDependency(3, 5);
    addDependency(4, 5);

    cout << "COURSES / TASKS:\n";

    for (int i = 0; i < C; ++i) {
        cout << i << " = " << courseNames[i] << "\n";
    }

    cout << "\nINITIAL DEPENDENCY EDGES:\n";

    for (int i = 0; i < C; ++i) {
        for (int j = 0; j < C; ++j) {
            if (dependency[i][j]) {
                cout << courseNames[i]
                     << " -> " << courseNames[j] << "\n";
            }
        }
    }

    cout << "\nA) KAHN'S ALGORITHM ON THE ACYCLIC GRAPH\n";

    bool firstResult = topologicalSort(true);

    cout << "Initial graph result: ";

    if (firstResult) {
        cout << "ACYCLIC\n";
    } else {
        cout << "CYCLIC\n";
    }

    cout << "\nB) CYCLE DETECTION BY ADDING REVERSE EDGE\n";

    cout << "Adding reverse edge: Object-Oriented Programming -> Programming Fundamentals\n";

    addDependency(1, 0);

    bool secondResult = topologicalSort(false);

    cout << "After adding reverse edge: ";

    if (secondResult) {
        cout << "ACYCLIC\n";
    } else {
        cout << "CYCLE DETECTED\n";
    }
}

// ==================== MAIN MENU ====================

void showMenu() {
    cout << "\n===================== MAIN MENU =====================\n";

    cout << "1. Hash Table (Chaining and Linear Probing)\n";
    cout << "2. Binary Search Tree (BST)\n";
    cout << "3. Graph Representation, BFS and DFS\n";
    cout << "4. Dijkstra's Algorithm using Own Min-Heap\n";
    cout << "5. Topological Sorting and Cycle Detection\n";
    cout << "0. Exit\n";

    cout << "Enter your choice: ";
}

int main() {
    showBanner();

    int choice;

    do {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a menu number.\n";

            continue;
        }

        switch (choice) {
            case 1:
                runHashTable();
                break;

            case 2:
                runBST();
                break;

            case 3:
                runGraph();
                break;

            case 4:
                runDijkstra();
                break;

            case 5:
                runTopological();
                break;

            case 0:
                cout << "Program closed. Thank you!\n";
                break;

            default:
                cout << "Invalid choice. Please select 0 to 5.\n";
        }

    } while (choice != 0);

    return 0;
}
