#include <stdio.h>
#include <stdlib.h>

// Node for adjacency list
struct AdjNode {
    int dest;
    struct AdjNode* next;
};

// Graph structure
struct Graph {
    int vertices;
    struct AdjNode** adjList;
};

// Create a new adjacency node
struct AdjNode* createNode(int dest) {
    struct AdjNode* newNode = (struct AdjNode*)malloc(sizeof(struct AdjNode));
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

// Create graph
struct Graph* createGraph(int vertices) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->vertices = vertices;
    graph->adjList = (struct AdjNode**)malloc(vertices * sizeof(struct AdjNode*));
    for (int i = 0; i < vertices; i++) graph->adjList[i] = NULL;
    return graph;
}

// Add edge (undirected)
void addEdge(struct Graph* graph, int src, int dest) {
    struct AdjNode* newNode = createNode(dest);
    newNode->next = graph->adjList[src];
    graph->adjList[src] = newNode;
    newNode = createNode(src);
    newNode->next = graph->adjList[dest];
    graph->adjList[dest] = newNode;
}

// BFS traversal
void BFS(struct Graph* graph, int start) {
    int* visited = (int*)calloc(graph->vertices, sizeof(int));
    int* queue = (int*)malloc(graph->vertices * sizeof(int));
    int front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);
        struct AdjNode* temp = graph->adjList[current];
        while (temp) {
            int adj = temp->dest;
            if (!visited[adj]) {
                visited[adj] = 1;
                queue[rear++] = adj;
            }
            temp = temp->next;
        }
    }
    free(visited);
    free(queue);
}

int main() {
    struct Graph* graph = createGraph(5);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 4);
    addEdge(graph, 1, 2);
    printf("BFS from 0: ");
    BFS(graph, 0);  // Output: 0 1 4 2 ...
    printf("\n");
    return 0;
}