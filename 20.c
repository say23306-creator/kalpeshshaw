#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* insertBST(struct Node *root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    } else {
        printf("Duplicate value! Not inserted.\n");
    }
    
    return root;
}

void inorderTraversal(struct Node *root) {
    if (root == NULL)
        return;
    
    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
}

struct Node* findMin(struct Node *root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

struct Node* deleteNode(struct Node *root, int key) {
    if (root == NULL) {
        printf("Node not found\n");
        return root;
    }
    
    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // Node found - three cases
        
        // Case 1: No child (leaf node)
        if (root->left == NULL && root->right == NULL) {
            free(root);
            printf("Node deleted successfully\n");
            return NULL;
        }
        
        // Case 2: One child
        else if (root->left == NULL) {
            struct Node *temp = root->right;
            free(root);
            printf("Node deleted successfully\n");
            return temp;
        } else if (root->right == NULL) {
            struct Node *temp = root->left;
            free(root);
            printf("Node deleted successfully\n");
            return temp;
        }
        
        // Case 3: Two children
        else {
            struct Node *temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
            printf("Node deleted successfully\n");
        }
    }
    
    return root;
}

int main() {
    struct Node *root = NULL;
    int choice, data, key;
    
    while (1) {
        printf("\n=== BST DELETE MENU ===\n");
        printf("1. Insert Node\n");
        printf("2. Delete Node\n");
        printf("3. Inorder Traversal\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &data);
                root = insertBST(root, data);
                printf("Node inserted successfully\n");
                break;
                
            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &key);
                root = deleteNode(root, key);
                break;
                
            case 3:
                printf("Inorder Traversal: ");
                inorderTraversal(root);
                printf("\n");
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