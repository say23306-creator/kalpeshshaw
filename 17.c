#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct Deque {
    int arr[MAX];
    int front;
    int rear;
};

void initDeque(struct Deque *dq) {
    dq->front = -1;
    dq->rear = -1;
}

int isEmpty(struct Deque *dq) {
    return dq->front == -1;
}

int isFull(struct Deque *dq) {
    return (dq->front == 0 && dq->rear == MAX - 1) || (dq->front == dq->rear + 1);
}

void enqueueFront(struct Deque *dq, int value) {
    if (isFull(dq)) {
        printf("Deque is full\n");
        return;
    }
    
    if (isEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else if (dq->front == 0) {
        dq->front = MAX - 1;
    } else {
        dq->front--;
    }
    
    dq->arr[dq->front] = value;
    printf("Enqueued at front: %d\n", value);
}

void enqueueRear(struct Deque *dq, int value) {
    if (isFull(dq)) {
        printf("Deque is full\n");
        return;
    }
    
    if (isEmpty(dq)) {
        dq->front = 0;
        dq->rear = 0;
    } else if (dq->rear == MAX - 1) {
        dq->rear = 0;
    } else {
        dq->rear++;
    }
    
    dq->arr[dq->rear] = value;
    printf("Enqueued at rear: %d\n", value);
}

int dequeueFront(struct Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty\n");
        return -1;
    }
    
    int value = dq->arr[dq->front];
    
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else if (dq->front == MAX - 1) {
        dq->front = 0;
    } else {
        dq->front++;
    }
    
    return value;
}

int dequeueRear(struct Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty\n");
        return -1;
    }
    
    int value = dq->arr[dq->rear];
    
    if (dq->front == dq->rear) {
        dq->front = -1;
        dq->rear = -1;
    } else if (dq->rear == 0) {
        dq->rear = MAX - 1;
    } else {
        dq->rear--;
    }
    
    return value;
}

int peekFront(struct Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty\n");
        return -1;
    }
    return dq->arr[dq->front];
}

void display(struct Deque *dq) {
    if (isEmpty(dq)) {
        printf("Deque is empty\n");
        return;
    }
    
    printf("\n--- Deque Elements ---\n");
    printf("Front -> ");
    
    int i = dq->front;
    if (dq->front <= dq->rear) {
        while (i <= dq->rear) {
            printf("%d ", dq->arr[i]);
            i++;
        }
    } else {
        while (i < MAX) {
            printf("%d ", dq->arr[i]);
            i++;
        }
        i = 0;
        while (i <= dq->rear) {
            printf("%d ", dq->arr[i]);
            i++;
        }
    }
    
    printf("<- Rear\n\n");
}

int main() {
    struct Deque dq;
    initDeque(&dq);
    
    int choice, value;
    
    while (1) {
        printf("\n=== DEQUE MENU ===\n");
        printf("1. Enqueue at Front\n");
        printf("2. Enqueue at Rear\n");
        printf("3. Dequeue from Front\n");
        printf("4. Dequeue from Rear\n");
        printf("5. Peek Front Element\n");
        printf("6. Display All Elements\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueueFront(&dq, value);
                break;
                
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueueRear(&dq, value);
                break;
                
            case 3:
                value = dequeueFront(&dq);
                if (value != -1)
                    printf("Dequeued from front: %d\n", value);
                break;
                
            case 4:
                value = dequeueRear(&dq);
                if (value != -1)
                    printf("Dequeued from rear: %d\n", value);
                break;
                
            case 5:
                value = peekFront(&dq);
                if (value != -1)
                    printf("Front element: %d\n", value);
                break;
                
            case 6:
                display(&dq);
                break;
                
            case 7:
                printf("Exiting...\n");
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}