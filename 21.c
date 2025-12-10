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

int findMin(struct Node *root) {
    if (root == NULL) {
        printf("Tree is empty\n");
        return -1;
    }
    
    while (root->left != NULL) {
        root = root->left;
    }
    
    return root->data;
}

int findMax(struct Node *root) {
    if (root == NULL) {
        printf("Tree is empty\n");
        return -1;
    }
    
    while (root->right != NULL) {
        root = root->right;
    }
    
    return root->data;
}

int main() {
    struct Node *root = NULL;
    int choice, data, minVal, maxVal;
    
    while (1) {
        printf("\n=== BST MIN/MAX MENU ===\n");
        printf("1. Insert Node\n");
        printf("2. Inorder Traversal\n");
        printf("3. Find Minimum Element\n");
        printf("4. Find Maximum Element\n");
        printf("5. Exit\n");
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
                printf("Inorder Traversal: ");
                inorderTraversal(root);
                printf("\n");
                break;
                
            case 3:
                minVal = findMin(root);
                if (minVal != -1)
                    printf("Minimum element: %d\n", minVal);
                break;
                
            case 4:
                maxVal = findMax(root);
                if (maxVal != -1)
                    printf("Maximum element: %d\n", maxVal);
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