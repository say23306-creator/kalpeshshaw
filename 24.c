#include <stdio.h>
#include <stdlib.h>

#define SIZE 10
#define EMPTY -1
#define DELETED -2

struct HashTable {
    int table[SIZE];
};

void initHashTable(struct HashTable *ht) {
    for (int i = 0; i < SIZE; i++) {
        ht->table[i] = EMPTY;
    }
    printf("Hash table initialized\n");
}

int hashFunction(int key) {
    return key % SIZE;
}

void insert(struct HashTable *ht, int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;
    
    // Linear probing
    while (ht->table[index] != EMPTY && ht->table[index] != DELETED) {
        if (ht->table[index] == key) {
            printf("Key %d already exists\n", key);
            return;
        }
        
        i++;
        index = (originalIndex + i) % SIZE;
        
        // Table is full
        if (i == SIZE) {
            printf("Hash table is full\n");
            return;
        }
    }
    
    ht->table[index] = key;
    printf("Key %d inserted at index %d\n", key, index);
}

int search(struct HashTable *ht, int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;
    
    while (ht->table[index] != EMPTY) {
        if (ht->table[index] == key) {
            return index;
        }
        
        i++;
        index = (originalIndex + i) % SIZE;
        
        // Searched entire table
        if (i == SIZE) {
            return -1;
        }
    }
    
    return -1;
}

void deleteKey(struct HashTable *ht, int key) {
    int index = search(ht, key);
    
    if (index == -1) {
        printf("Key %d not found\n", key);
        return;
    }
    
    ht->table[index] = DELETED;
    printf("Key %d deleted from index %d\n", key, index);
}

void display(struct HashTable *ht) {
    printf("\n=== Hash Table ===\n");
    printf("Index\tValue\n");
    printf("-----------------\n");
    
    for (int i = 0; i < SIZE; i++) {
        printf("%d\t", i);
        if (ht->table[i] == EMPTY) {
            printf("EMPTY\n");
        } else if (ht->table[i] == DELETED) {
            printf("DELETED\n");
        } else {
            printf("%d\n", ht->table[i]);
        }
    }
    printf("\n");
}

int main() {
    struct HashTable ht;
    initHashTable(&ht);
    
    int choice, key, index;
    
    while (1) {
        printf("\n=== HASH TABLE MENU ===\n");
        printf("1. Insert Key\n");
        printf("2. Search Key\n");
        printf("3. Delete Key\n");
        printf("4. Display Hash Table\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                insert(&ht, key);
                break;
                
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                index = search(&ht, key);
                if (index != -1) {
                    printf("Key %d found at index %d\n", key, index);
                } else {
                    printf("Key %d not found\n", key);
                }
                break;
                
            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteKey(&ht, key);
                break;
                
            case 4:
                display(&ht);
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