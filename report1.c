#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define INF INT_MAX

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

// Find minimum distance vertex
int findMinimum(int vertices, int distance[vertices], bool visited[vertices]) {
    int minDistance = INF;
    int minVertex = -1;

    for (int i = 0; i < vertices; ++i) {
        if (visited[i] == false && distance[i] < minDistance) {
            minDistance = distance[i];
            minVertex = i;
        }
    }

    return minVertex;
}

// Print path
void printPath(int parent[], int vertex) {
    if (parent[vertex] == -1) {
        printf("%d", vertex);
        return;
    }

    printPath(parent, parent[vertex]);
    printf(" -> %d", vertex);
}

// Print path and cost from MST
void printTreePath(int vertices, int tree[vertices][vertices],
                   int source, int destination) {

    int parent[vertices];
    int queue[vertices];
    bool visited[vertices];

    for (int i = 0; i < vertices; ++i) {
        parent[i] = -1;
        visited[i] = false;
    }

    int front = 0;
    int rear = 0;

    queue[rear++] = source;
    visited[source] = true;

    while (front < rear) {
        int current = queue[front++];

        if (current == destination) {
            break;
        }

        for (int neighbor = 0; neighbor < vertices; ++neighbor) {
            if (tree[current][neighbor] != 0 &&
                visited[neighbor] == false) {

                visited[neighbor] = true;
                parent[neighbor] = current;
                queue[rear++] = neighbor;
            }
        }
    }

    if (visited[destination] == false) {
        printf("Not Possible\n");
        return;
    }

    int path[vertices];
    int count = 0;
    int cost = 0;

    int current = destination;

    while (current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    printf("%d", path[count - 1]);

    for (int i = count - 2; i >= 0; --i) {
        printf(" -> %d", path[i]);
        cost += tree[path[i]][path[i + 1]];
    }

    printf(" (Cost: %d)\n", cost);
}

// Dijkstra Algorithm
void dijkstra(int vertices, int graph[vertices][vertices],
              int source, int destination) {

    int distance[vertices];
    int parent[vertices];
    bool visited[vertices];

    for (int i = 0; i < vertices; ++i) {
        distance[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    distance[source] = 0;

    for (int i = 0; i < vertices; ++i) {
        int currentVertex = findMinimum(vertices, distance, visited);

        if (currentVertex == -1) {
            break;
        }

        visited[currentVertex] = true;

        for (int j = 0; j < vertices; ++j) {
            if (graph[currentVertex][j] != 0 &&
                visited[j] == false &&
                distance[currentVertex] + graph[currentVertex][j] < distance[j]) {

                distance[j] = distance[currentVertex] + graph[currentVertex][j];
                parent[j] = currentVertex;
            }
        }
    }

    if (distance[destination] == INF) {
        printf("Not Possible\n");
    }
    else {
        printPath(parent, destination);
        printf(" (Cost: %d)\n", distance[destination]);
    }
}

// Find minimum cost vertex for Prim
int findMinVertex(int vertices, int minCost[vertices], bool included[vertices]) {
    int minimum = INF;
    int minVertex = -1;

    for (int vertex = 0; vertex < vertices; ++vertex) {
        if (included[vertex] == false && minCost[vertex] < minimum) {
            minimum = minCost[vertex];
            minVertex = vertex;
        }
    }

    return minVertex;
}

// Prim's Algorithm
void primMST(int vertices, int graph[vertices][vertices],
             int source, int destination) {

    int parent[vertices];
    int minCost[vertices];
    bool included[vertices];

    int tree[vertices][vertices];

    for (int i = 0; i < vertices; ++i) {
        for (int j = 0; j < vertices; ++j) {
            tree[i][j] = 0;
        }
    }

    for (int i = 0; i < vertices; ++i) {
        parent[i] = -1;
        minCost[i] = INF;
        included[i] = false;
    }

    minCost[0] = 0;

    for (int count = 0; count < vertices; ++count) {
        int currentVertex = findMinVertex(vertices, minCost, included);

        if (currentVertex == -1) {
            break;
        }

        included[currentVertex] = true;

        for (int neighbor = 0; neighbor < vertices; ++neighbor) {
            if (graph[currentVertex][neighbor] != 0 &&
                included[neighbor] == false &&
                graph[currentVertex][neighbor] < minCost[neighbor]) {

                minCost[neighbor] = graph[currentVertex][neighbor];
                parent[neighbor] = currentVertex;
            }
        }
    }

    int totalEdges = 0;

    for (int i = 0; i < vertices; ++i) {
        if (included[i]) {
            totalEdges++;
        }
    }

    if (totalEdges != vertices) {
        printf("Not Possible\n");
        return;
    }

    for (int i = 1; i < vertices; ++i) {
        tree[i][parent[i]] = graph[i][parent[i]];
        tree[parent[i]][i] = graph[i][parent[i]];
    }

    printTreePath(vertices, tree, source, destination);
}

// Find root using path compression
int findRoot(int parent[], int vertex) {
    if (parent[vertex] != vertex) {
        parent[vertex] = findRoot(parent, parent[vertex]);
    }

    return parent[vertex];
}

// Union by rank
void unionSets(int parent[], int rank[],
               int firstVertex, int secondVertex) {

    int firstRoot = findRoot(parent, firstVertex);
    int secondRoot = findRoot(parent, secondVertex);

    if (firstRoot == secondRoot) {
        return;
    }

    if (rank[firstRoot] < rank[secondRoot]) {
        parent[firstRoot] = secondRoot;
    }
    else if (rank[firstRoot] > rank[secondRoot]) {
        parent[secondRoot] = firstRoot;
    }
    else {
        parent[secondRoot] = firstRoot;
        rank[firstRoot]++;
    }
}

// Sort edges by weight
void sortEdges(int edges, Edge edgeList[]) {
    for (int i = 1; i < edges; ++i) {
        Edge current = edgeList[i];
        int j = i - 1;

        while (j >= 0 && edgeList[j].weight > current.weight) {
            edgeList[j + 1] = edgeList[j];
            j--;
        }

        edgeList[j + 1] = current;
    }
}

// Kruskal's Algorithm
void kruskal(int vertices, int edges, Edge edgeList[],
             int source, int destination) {

    int parent[vertices];
    int rank[vertices];

    int tree[vertices][vertices];

    for (int i = 0; i < vertices; ++i) {
        for (int j = 0; j < vertices; ++j) {
            tree[i][j] = 0;
        }
    }

    for (int i = 0; i < vertices; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }

    sortEdges(edges, edgeList);

    int selectedEdges = 0;

    for (int edge = 0; edge < edges && selectedEdges < vertices - 1; ++edge) {

        Edge currentEdge = edgeList[edge];

        int sourceRoot = findRoot(parent, currentEdge.source);
        int destinationRoot = findRoot(parent, currentEdge.destination);

        if (sourceRoot != destinationRoot) {

            tree[currentEdge.source][currentEdge.destination] = currentEdge.weight;
            tree[currentEdge.destination][currentEdge.source] = currentEdge.weight;

            unionSets(parent, rank,
                      currentEdge.source, currentEdge.destination);

            selectedEdges++;
        }
    }

    if (selectedEdges != vertices - 1) {
        printf("Not Possible\n");
        return;
    }

    printTreePath(vertices, tree, source, destination);
}

// Main function
int main(void) {

    FILE *file = fopen("graph.txt", "r");

    if (file == NULL) {
        printf("Error: graph.txt file not found!\n");
        return 1;
    }

    int vertices, edges;

    if (fscanf(file, "%d %d", &vertices, &edges) != 2 ||
        vertices <= 0 || edges < 0) {

        printf("Invalid input!\n");
        fclose(file);
        return 1;
    }

    int graph[vertices][vertices];
    Edge edgeList[edges > 0 ? edges : 1];

    for (int i = 0; i < vertices; ++i) {
        for (int j = 0; j < vertices; ++j) {
            graph[i][j] = 0;
        }
    }

    // Read graph edges
    for (int i = 0; i < edges; ++i) {
        int u, v, w;

        if (fscanf(file, "%d %d %d", &u, &v, &w) != 3 ||
            u < 0 || u >= vertices ||
            v < 0 || v >= vertices ||
            u == v || w <= 0) {

            printf("Invalid edge input!\n");
            fclose(file);
            return 1;
        }

        graph[u][v] = w;
        graph[v][u] = w;

        edgeList[i].source = u;
        edgeList[i].destination = v;
        edgeList[i].weight = w;
    }

    int source, destination;
    int removeU, removeV;

    if (fscanf(file, "%d %d", &source, &destination) != 2 ||
        fscanf(file, "%d %d", &removeU, &removeV) != 2 ||
        source < 0 || source >= vertices ||
        destination < 0 || destination >= vertices ||
        removeU < 0 || removeU >= vertices ||
        removeV < 0 || removeV >= vertices) {

        printf("Invalid source, destination or edge!\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    // Original graph
    printf("Shortest Path: ");
    dijkstra(vertices, graph, source, destination);

    printf("Kruskal Path:  ");
    kruskal(vertices, edges, edgeList, source, destination);

    printf("Prim Path:     ");
    primMST(vertices, graph, source, destination);

    // Remove specified edge
    printf("After Removing Edge (%d,%d):\n", removeU, removeV);

    graph[removeU][removeV] = 0;
    graph[removeV][removeU] = 0;

    int newEdgeCount = 0;
    Edge newEdgeList[edges > 0 ? edges : 1];

    for (int i = 0; i < edges; ++i) {
        if (!((edgeList[i].source == removeU &&
               edgeList[i].destination == removeV) ||
              (edgeList[i].source == removeV &&
               edgeList[i].destination == removeU))) {

            newEdgeList[newEdgeCount++] = edgeList[i];
        }
    }

    // Updated graph
    printf("Updated Shortest Path: ");
    dijkstra(vertices, graph, source, destination);

    printf("Updated Kruskal Path:  ");
    kruskal(vertices, newEdgeCount, newEdgeList,
            source, destination);

    printf("Updated Prim Path:     ");
    primMST(vertices, graph, source, destination);

    return 0;
}
