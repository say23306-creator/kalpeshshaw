#include <stdio.h>

// Check if already sorted in descending order
int isSortedDescending(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        if (arr[i] < arr[i+1])
            return 0;
    }
    return 1;
}

// Bubble Sort (Descending)
void bubbleSortDesc(int arr[], int n) {
    if (isSortedDescending(arr, n)) {
        printf("Array is already sorted in descending order!\n");
        return;
    }
    
    for (int i = 0; i < n-1; i++) {
        int swapped = 0;
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] < arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;  // Early termination
    }
}

// Selection Sort (Descending)
void selectionSortDesc(int arr[], int n) {
    if (isSortedDescending(arr, n)) {
        printf("Array is already sorted in descending order!\n");
        return;
    }
    
    for (int i = 0; i < n-1; i++) {
        int maxIdx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] > arr[maxIdx])
                maxIdx = j;
        }
        int temp = arr[maxIdx];
        arr[maxIdx] = arr[i];
        arr[i] = temp;
    }
}

// Insertion Sort (Descending)
void insertionSortDesc(int arr[], int n) {
    if (isSortedDescending(arr, n)) {
        printf("Array is already sorted in descending order!\n");
        return;
    }
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j] < key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[50] = {64, 34, 25, 12, 22, 11, 90, 88, 45, 50};
    int n = 10;
    
    printf("Original Array: ");
    display(arr, n);
    
    bubbleSortDesc(arr, n);
    
    printf("Sorted Array (Descending): ");
    display(arr, n);
    
    return 0;
}