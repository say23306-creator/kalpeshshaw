#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct Queue {
    int arr[MAX];
    int front;
    int rear;
};

void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(struct Queue *q) {
    return q->front == -1;
}

void enqueue(struct Queue *q, int value) {
    if (q->rear == MAX - 1) {
        printf("Queue full\n");
        return;
    }
    
    if (isEmpty(q)) {
        q->front = 0;
    }
    
    q->arr[++(q->rear)] = value;
}

int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        return -1;
    }
    
    int value = q->arr[q->front];
    
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;
    }
    
    return value;
}

void createGraph(int graph[][MAX], int vertices) {
    printf("\nEnter adjacency matrix (%d x %d):\n", vertices, vertices);
    printf("(Enter 1 if edge exists, 0 otherwise)\n");
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            printf("Edge from %d to %d: ", i, j);
            scanf("%d", &graph[i][j]);
        }
    }
    
    printf("Graph created successfully\n");
}

void BFS(int graph[][MAX], int vertices, int start) {
    int visited[MAX] = {0};
    struct Queue q;
    initQueue(&q);
    
    printf("\nBFS Traversal starting from vertex %d: ", start);
    
    visited[start] = 1;
    enqueue(&q, start);
    
    while (!isEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);
        
        for (int i = 0; i < vertices; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = 1;
                enqueue(&q, i);
            }
        }
    }
    
    printf("\n");
}

void displayGraph(int graph[][MAX], int vertices) {
    printf("\nAdjacency Matrix:\n");
    printf("   ");
    for (int i = 0; i < vertices; i++) {
        printf("%d ", i);
    }
    printf("\n");
    
    for (int i = 0; i < vertices; i++) {
        printf("%d: ", i);
        for (int j = 0; j < vertices; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int graph[MAX][MAX] = {0};
    int vertices, choice, start;
    int graphCreated = 0;
    
    while (1) {
        printf("\n=== BFS MENU ===\n");
        printf("1. Create Graph\n");
        printf("2. Display Graph\n");
        printf("3. Perform BFS\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter number of vertices (max %d): ", MAX);
                scanf("%d", &vertices);
                
                if (vertices <= 0 || vertices > MAX) {
                    printf("Invalid number of vertices\n");
                    break;
                }
                
                createGraph(graph, vertices);
                graphCreated = 1;
                break;
                
            case 2:
                if (!graphCreated) {
                    printf("Please create graph first\n");
                    break;
                }
                displayGraph(graph, vertices);
                break;
                
            case 3:
                if (!graphCreated) {
                    printf("Please create graph first\n");
                    break;
                }
                
                printf("Enter starting vertex (0 to %d): ", vertices - 1);
                scanf("%d", &start);
                
                if (start < 0 || start >= vertices) {
                    printf("Invalid vertex\n");
                    break;
                }
                
                BFS(graph, vertices, start);
                break;
                
            case 4:
                printf("Exiting...\n");
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}