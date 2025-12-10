#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int rollNo;
    int age;
    struct Student *next;
};

struct Student* createNode(char name[], int rollNo, int age) {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    strcpy(newNode->name, name);
    newNode->rollNo = rollNo;
    newNode->age = age;
    newNode->next = NULL;
    return newNode;
}

void insertAtPosition(struct Student **head, char name[], int rollNo, int age, int position) {
    struct Student *newNode = createNode(name, rollNo, age);
    
    if (position == 1) {
        newNode->next = *head;
        *head = newNode;
        printf("Inserted at beginning\n");
        return;
    }
    
    struct Student *temp = *head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Position out of range\n");
        free(newNode);
        return;
    }
    
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted successfully\n");
}

void deleteNode(struct Student **head, int rollNo) {
    struct Student *temp = *head;
    struct Student *prev = NULL;
    
    if (temp != NULL && temp->rollNo == rollNo) {
        *head = temp->next;
        free(temp);
        printf("Deleted successfully\n");
        return;
    }
    
    while (temp != NULL && temp->rollNo != rollNo) {
        prev = temp;
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Roll number not found\n");
        return;
    }
    
    prev->next = temp->next;
    free(temp);
    printf("Deleted successfully\n");
}

void searchNode(struct Student *head, int rollNo) {
    struct Student *temp = head;
    int position = 1;
    
    while (temp != NULL) {
        if (temp->rollNo == rollNo) {
            printf("Found at position %d\n", position);
            printf("Name: %s, Roll: %d, Age: %d\n", temp->name, temp->rollNo, temp->age);
            return;
        }
        temp = temp->next;
        position++;
    }
    
    printf("Roll number not found\n");
}

void reverseList(struct Student **head) {
    struct Student *prev = NULL;
    struct Student *current = *head;
    struct Student *next = NULL;
    
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    
    *head = prev;
    printf("List reversed successfully\n");
}

void modifyRollNo(struct Student *head, int oldRollNo, int newRollNo) {
    struct Student *temp = head;
    
    while (temp != NULL) {
        if (temp->rollNo == oldRollNo) {
            temp->rollNo = newRollNo;
            printf("Roll number modified successfully\n");
            return;
        }
        temp = temp->next;
    }
    
    printf("Roll number not found\n");
}

void display(struct Student *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    struct Student *temp = head;
    printf("\n--- Student Records ---\n");
    while (temp != NULL) {
        printf("Name: %s, Roll: %d, Age: %d\n", temp->name, temp->rollNo, temp->age);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    struct Student *head = NULL;
    int choice, rollNo, age, position, newRollNo;
    char name[50];
    
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Insert Node\n");
        printf("2. Delete Node\n");
        printf("3. Search Node\n");
        printf("4. Reverse List\n");
        printf("5. Modify Roll Number\n");
        printf("6. Display List\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter roll number: ");
                scanf("%d", &rollNo);
                printf("Enter age: ");
                scanf("%d", &age);
                printf("Enter position: ");
                scanf("%d", &position);
                insertAtPosition(&head, name, rollNo, age, position);
                break;
                
            case 2:
                printf("Enter roll number to delete: ");
                scanf("%d", &rollNo);
                deleteNode(&head, rollNo);
                break;
                
            case 3:
                printf("Enter roll number to search: ");
                scanf("%d", &rollNo);
                searchNode(head, rollNo);
                break;
                
            case 4:
                reverseList(&head);
                break;
                
            case 5:
                printf("Enter old roll number: ");
                scanf("%d", &rollNo);
                printf("Enter new roll number: ");
                scanf("%d", &newRollNo);
                modifyRollNo(head, rollNo, newRollNo);
                break;
                
            case 6:
                display(head);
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