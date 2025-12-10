#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Stack {
    int top;
    int arr[MAX];
};

void initStack(struct Stack *s) {
    s->top = -1;
}

int isEmpty(struct Stack *s) {
    return s->top == -1;
}

int isFull(struct Stack *s) {
    return s->top == MAX - 1;
}

void push(struct Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        return;
    }
    s->arr[++(s->top)] = value;
}

int pop(struct Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        return -1;
    }
    return s->arr[(s->top)--];
}

void decimalToBinary(int num) {
    struct Stack s;
    initStack(&s);
    
    if (num == 0) {
        printf("Binary: 0\n");
        return;
    }
    
    int original = num;
    while (num > 0) {
        push(&s, num % 2);
        num = num / 2;
    }
    
    printf("Binary of %d: ", original);
    while (!isEmpty(&s)) {
        printf("%d", pop(&s));
    }
    printf("\n");
}

void decimalToOctal(int num) {
    struct Stack s;
    initStack(&s);
    
    if (num == 0) {
        printf("Octal: 0\n");
        return;
    }
    
    int original = num;
    while (num > 0) {
        push(&s, num % 8);
        num = num / 8;
    }
    
    printf("Octal of %d: ", original);
    while (!isEmpty(&s)) {
        printf("%d", pop(&s));
    }
    printf("\n");
}

void decimalToHexadecimal(int num) {
    struct Stack s;
    initStack(&s);
    
    if (num == 0) {
        printf("Hexadecimal: 0\n");
        return;
    }
    
    int original = num;
    while (num > 0) {
        push(&s, num % 16);
        num = num / 16;
    }
    
    printf("Hexadecimal of %d: ", original);
    while (!isEmpty(&s)) {
        int digit = pop(&s);
        if (digit < 10)
            printf("%d", digit);
        else
            printf("%c", 'A' + (digit - 10));
    }
    printf("\n");
}

int main() {
    int num, choice;
    
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Decimal to Binary\n");
        printf("2. Decimal to Octal\n");
        printf("3. Decimal to Hexadecimal\n");
        printf("4. Convert to All\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        if (choice == 5) {
            printf("Exiting...\n");
            break;
        }
        
        printf("Enter decimal number: ");
        scanf("%d", &num);
        
        if (num < 0) {
            printf("Please enter a positive number\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                decimalToBinary(num);
                break;
                
            case 2:
                decimalToOctal(num);
                break;
                
            case 3:
                decimalToHexadecimal(num);
                break;
                
            case 4:
                decimalToBinary(num);
                decimalToOctal(num);
                decimalToHexadecimal(num);
                break;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}