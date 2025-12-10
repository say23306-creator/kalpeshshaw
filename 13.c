#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node* createNode(int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void createList(struct Node **head) {
    int n, data;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Invalid number\n");
        return;
    }
    
    printf("Enter element 1: ");
    scanf("%d", &data);
    *head = createNode(data);
    struct Node *temp = *head;
    
    for (int i = 2; i <= n; i++) {
        printf("Enter element %d: ", i);
        scanf("%d", &data);
        temp->next = createNode(data);
        temp = temp->next;
    }
    
    temp->next = *head;  // Make it circular
    printf("Circular list created successfully\n");
}

void deleteFromPosition(struct Node **head, int position) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    struct Node *temp = *head;
    struct Node *prev = NULL;
    
    // If only one node
    if (temp->next == *head) {
        if (position == 1) {
            free(temp);
            *head = NULL;
            printf("Deleted successfully\n");
            return;
        } else {
            printf("Position out of range\n");
            return;
        }
    }
    
    // Delete first node
    if (position == 1) {
        // Find last node
        while (temp->next != *head) {
            temp = temp->next;
        }
        temp->next = (*head)->next;
        struct Node *toDelete = *head;
        *head = (*head)->next;
        free(toDelete);
        printf("Deleted successfully\n");
        return;
    }
    
    // Delete from other positions
    temp = *head;
    for (int i = 1; i < position && temp->next != *head; i++) {
        prev = temp;
        temp = temp->next;
    }
    
    if (temp->next == *head && position > 1) {
        // Check if we reached the desired position
        int count = 1;
        struct Node *counter = *head;
        do {
            count++;
            counter = counter->next;
        } while (counter != *head);
        
        if (position > count) {
            printf("Position out of range\n");
            return;
        }
    }
    
    prev->next = temp->next;
    free(temp);
    printf("Deleted successfully\n");
}

void searchElement(struct Node *head, int key) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    struct Node *temp = head;
    int position = 1;
    
    do {
        if (temp->data == key) {
            printf("Element %d found at position %d\n", key, position);
            return;
        }
        temp = temp->next;
        position++;
    } while (temp != head);
    
    printf("Element not found\n");
}

void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    struct Node *temp = head;
    printf("\n--- Circular List ---\n");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to start)\n\n");
}

int main() {
    struct Node *head = NULL;
    int choice, position, key;
    
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Create List\n");
        printf("2. Delete from Position\n");
        printf("3. Search Element\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createList(&head);
                break;
                
            case 2:
                printf("Enter position to delete: ");
                scanf("%d", &position);
                deleteFromPosition(&head, position);
                break;
                
            case 3:
                printf("Enter element to search: ");
                scanf("%d", &key);
                searchElement(head, key);
                break;
                
            case 4:
                display(head);
                break;
                
            case 5:
                printf("Exiting...\n");
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}