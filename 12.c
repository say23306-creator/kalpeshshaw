#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char aadhar[15];
    struct Node *prev, *next;
};

struct Node *head = NULL;

struct Node* createNode(char aadhar[]) {
    struct Node *node = (struct Node*)malloc(sizeof(struct Node));
    strcpy(node->aadhar, aadhar);
    node->prev = node->next = NULL;
    return node;
}

void insert() {
    char aadhar[15];
    int pos;
    printf("Enter Aadhar: ");
    scanf("%s", aadhar);
    printf("Enter position: ");
    scanf("%d", &pos);
    
    struct Node *newNode = createNode(aadhar);
    
    // Insert at beginning
    if(pos == 1) {
        newNode->next = head;
        if(head != NULL)
            head->prev = newNode;
        head = newNode;
        printf("Inserted!\n");
        return;
    }
    
    // Insert at other positions
    struct Node *temp = head;
    for(int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    
    if(temp == NULL) {
        printf("Invalid position!\n");
        free(newNode);
        return;
    }
    
    newNode->next = temp->next;
    newNode->prev = temp;
    
    if(temp->next != NULL)
        temp->next->prev = newNode;
    
    temp->next = newNode;
    printf("Inserted!\n");
}

void deleteNode() {
    if(head == NULL) {
        printf("Empty list!\n");
        return;
    }
    
    char aadhar[15];
    printf("Enter Aadhar to delete: ");
    scanf("%s", aadhar);
    
    struct Node *temp = head;
    
    // Search for the node
    while(temp != NULL && strcmp(temp->aadhar, aadhar) != 0) {
        temp = temp->next;
    }
    
    if(temp == NULL) {
        printf("Not found!\n");
        return;
    }
    
    // Delete first node
    if(temp->prev == NULL) {
        head = temp->next;
        if(head != NULL)
            head->prev = NULL;
    }
    // Delete other nodes
    else {
        temp->prev->next = temp->next;
        if(temp->next != NULL)
            temp->next->prev = temp->prev;
    }
    
    free(temp);
    printf("Deleted!\n");
}

void search() {
    if(head == NULL) {
        printf("Empty list!\n");
        return;
    }
    
    char aadhar[15];
    printf("Enter Aadhar to search: ");
    scanf("%s", aadhar);
    
    struct Node *temp = head;
    int pos = 1;
    
    while(temp != NULL) {
        if(strcmp(temp->aadhar, aadhar) == 0) {
            printf("Found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    
    printf("Not found!\n");
}

void modify() {
    if(head == NULL) {
        printf("Empty list!\n");
        return;
    }
    
    char oldAadhar[15], newAadhar[15];
    printf("Enter Aadhar to modify: ");
    scanf("%s", oldAadhar);
    
    struct Node *temp = head;
    
    while(temp != NULL) {
        if(strcmp(temp->aadhar, oldAadhar) == 0) {
            printf("Enter new Aadhar: ");
            scanf("%s", newAadhar);
            strcpy(temp->aadhar, newAadhar);
            printf("Modified!\n");
            return;
        }
        temp = temp->next;
    }
    
    printf("Not found!\n");
}

void display() {
    if(head == NULL) {
        printf("Empty list!\n");
        return;
    }
    
    struct Node *temp = head;
    printf("\nAadhar Numbers:\n");
    while(temp != NULL) {
        printf("%s\n", temp->aadhar);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice;
    
    while(1) {
        printf("\n--- MENU ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Modify\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        if(choice == 1) insert();
        else if(choice == 2) deleteNode();
        else if(choice == 3) search();
        else if(choice == 4) modify();
        else if(choice == 5) display();
        else if(choice == 6) {
            printf("Exiting...\n");
            break;
        }
        else printf("Invalid!\n");
    }
    
    return 0;
}