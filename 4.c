#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int rollNo;
    int age;
};

// Bubble Sort
void bubbleSort(struct Student arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].rollNo > arr[j+1].rollNo) {
                struct Student temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Selection Sort
void selectionSort(struct Student arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int minIdx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j].rollNo < arr[minIdx].rollNo)
                minIdx = j;
        }
        struct Student temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

// Insertion Sort
void insertionSort(struct Student arr[], int n) {
    for (int i = 1; i < n; i++) {
        struct Student key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j].rollNo > key.rollNo) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

void display(struct Student arr[], int n) {
    printf("\nRollNo\tName\t\tAge\n");
    printf("--------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%s\t\t%d\n", arr[i].rollNo, arr[i].name, arr[i].age);
    }
}

int main() {
    struct Student students[5] = {
        {"Alice", 103, 20},
        {"Bob", 101, 19},
        {"Charlie", 105, 21},
        {"David", 102, 20},
        {"Eve", 104, 19}
    };
    int n = 5;
    
    printf("Original Array:");
    display(students, n);
    
    // Choose one sorting method
    bubbleSort(students, n);
    // selectionSort(students, n);
    // insertionSort(students, n);
    
    printf("\nAfter Sorting by Roll Number:");
    display(students, n);
    
    return 0;
}