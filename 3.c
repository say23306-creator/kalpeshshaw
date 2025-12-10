#include <stdio.h>
#include <string.h>

// Binary Search (for sorted array)
int binarySearch(char arr[][50], int size, char *target) {
    int left = 0, right = size - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid], target);
        
        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            left = mid + 1;
        else
            right = mid - 1;
    }
    
    return -1;
}

// Linear Search (for unsorted array)
int linearSearch(char arr[][50], int size, char *target) {
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i], target) == 0)
            return i;
    }
    return -1;
}

int main() {
    // Sorted array
    char sortedArr[][50] = {"apple", "banana", "cherry", "date", "grape"};
    int sortedSize = 5;
    
    // Unsorted array
    char unsortedArr[][50] = {"grape", "apple", "date", "banana", "cherry"};
    int unsortedSize = 5;
    
    char target[50];
    printf("Enter word to search: ");
    scanf("%s", target);
    
    // Binary search on sorted array
    int result1 = binarySearch(sortedArr, sortedSize, target);
    printf("Binary Search (Sorted): Index = %d\n", result1);
    
    // Linear search on unsorted array
    int result2 = linearSearch(unsortedArr, unsortedSize, target);
    printf("Linear Search (Unsorted): Index = %d\n", result2);
    
    return 0;
}