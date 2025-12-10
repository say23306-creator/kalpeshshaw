#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    char pan[15];
    struct Employee *prev;
    struct Employee *next;
};

struct Employee* createNode(char pan[]) {
    struct Employee *newNode = (struct Employee*)malloc(sizeof(struct Employee));
    strcpy(newNode->pan, pan);
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertAtPosition(struct Employee **head, char pan[], int position) {
    struct Employee *newNode = createNode(pan);
    
    if (position == 1) {
        newNode->next = *head;
        if (*head != NULL)
            (*head)->prev = newNode;
        *head = newNode;
        printf("Inserted at beginning\n");
        return;
    }
    
    struct Employee *temp = *head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Position out of range\n");
        free(newNode);
        return;
    }
    
    newNode->next = temp->next;
    newNode->prev = temp;
    
    if (temp->next != NULL)
        temp->next->prev = newNode;
    
    temp->next = newNode;
    printf("Inserted successfully\n");
}

void deleteNode(struct Employee **head, char pan[]) {
    struct Employee *temp = *head;
    
    while (temp != NULL && strcmp(temp->pan, pan) != 0) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("PAN not found\n");
        return;
    }
    
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        *head = temp->next;
    
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    
    free(temp);
    printf("Deleted successfully\n");
}

void searchNode(struct Employee *head, char pan[]) {
    struct Employee *temp = head;
    int position = 1;
    
    while (temp != NULL) {
        if (strcmp(temp->pan, pan) == 0) {
            printf("Found at position %d\n", position);
            printf("PAN: %s\n", temp->pan);
            return;
        }
        temp = temp->next;
        position++;
    }
    
    printf("PAN not found\n");
}

void modifyPAN(struct Employee *head, char oldPan[], char newPan[]) {
    struct Employee *temp = head;
    
    while (temp != NULL) {
        if (strcmp(temp->pan, oldPan) == 0) {
            strcpy(temp->pan, newPan);
            printf("PAN modified successfully\n");
            return;
        }
        temp = temp->next;
    }
    
    printf("PAN not found\n");
}

void display(struct Employee *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    struct Employee *temp = head;
    printf("\n--- PAN Numbers ---\n");
    while (temp != NULL) {
        printf("PAN: %s\n", temp->pan);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    struct Employee *head = NULL;
    int choice, position;
    char pan[15], newPan[15];
    
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Insert Node\n");
        printf("2. Delete Node\n");
        printf("3. Search Node\n");
        printf("4. Modify PAN\n");
        printf("5. Display List\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter PAN number: ");
                scanf("%s", pan);
                printf("Enter position: ");
                scanf("%d", &position);
                insertAtPosition(&head, pan, position);
                break;
                
            case 2:
                printf("Enter PAN to delete: ");
                scanf("%s", pan);
                deleteNode(&head, pan);
                break;
                
            case 3:
                printf("Enter PAN to search: ");
                scanf("%s", pan);
                searchNode(head, pan);
                break;
                
            case 4:
                printf("Enter old PAN: ");
                scanf("%s", pan);
                printf("Enter new PAN: ");
                scanf("%s", newPan);
                modifyPAN(head, pan, newPan);
                break;
                
            case 5:
                display(head);
                break;
                
            case 6:
                printf("Exiting...\n");
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}