#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Stack {
    int top;
    char arr[MAX];
};

struct IntStack {
    int top;
    int arr[MAX];
};

void initStack(struct Stack *s) {
    s->top = -1;
}

void initIntStack(struct IntStack *s) {
    s->top = -1;
}

int isEmpty(struct Stack *s) {
    return s->top == -1;
}

int isIntEmpty(struct IntStack *s) {
    return s->top == -1;
}

void push(struct Stack *s, char value) {
    if (s->top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    s->arr[++(s->top)] = value;
}

void pushInt(struct IntStack *s, int value) {
    if (s->top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    s->arr[++(s->top)] = value;
}

char pop(struct Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->arr[(s->top)--];
}

int popInt(struct IntStack *s) {
    if (isIntEmpty(s)) {
        return 0;
    }
    return s->arr[(s->top)--];
}

char peek(struct Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->arr[s->top];
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
}

int precedence(char ch) {
    if (ch == '^')
        return 3;
    else if (ch == '*' || ch == '/')
        return 2;
    else if (ch == '+' || ch == '-')
        return 1;
    else
        return 0;
}

void infixToPostfix(char infix[], char postfix[]) {
    struct Stack s;
    initStack(&s);
    
    int i = 0, j = 0;
    
    while (infix[i] != '\0') {
        char ch = infix[i];
        
        // If operand, add to output
        if ((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            postfix[j++] = ch;
        }
        // If '(', push to stack
        else if (ch == '(') {
            push(&s, ch);
        }
        // If ')', pop until '('
        else if (ch == ')') {
            while (!isEmpty(&s) && peek(&s) != '(') {
                postfix[j++] = pop(&s);
            }
            pop(&s);  // Remove '('
        }
        // If operator
        else if (isOperator(ch)) {
            while (!isEmpty(&s) && precedence(peek(&s)) >= precedence(ch)) {
                postfix[j++] = pop(&s);
            }
            push(&s, ch);
        }
        
        i++;
    }
    
    // Pop remaining operators
    while (!isEmpty(&s)) {
        postfix[j++] = pop(&s);
    }
    
    postfix[j] = '\0';
}

int evaluatePostfix(char postfix[]) {
    struct IntStack s;
    initIntStack(&s);
    
    int i = 0;
    
    while (postfix[i] != '\0') {
        char ch = postfix[i];
        
        // If operand, push to stack
        if (ch >= '0' && ch <= '9') {
            pushInt(&s, ch - '0');
        }
        // If operator, pop two operands and apply operation
        else if (isOperator(ch)) {
            int val2 = popInt(&s);
            int val1 = popInt(&s);
            int result;
            
            switch (ch) {
                case '+': result = val1 + val2; break;
                case '-': result = val1 - val2; break;
                case '*': result = val1 * val2; break;
                case '/': 
                    if (val2 == 0) {
                        printf("Division by zero error\n");
                        return 0;
                    }
                    result = val1 / val2; 
                    break;
                case '^': 
                    result = 1;
                    for (int k = 0; k < val2; k++) {
                        result *= val1;
                    }
                    break;
                default: result = 0;
            }
            
            pushInt(&s, result);
        }
        
        i++;
    }
    
    return popInt(&s);
}

int main() {
    char infix[MAX], postfix[MAX];
    int choice;
    
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Convert Infix to Postfix\n");
        printf("2. Evaluate Postfix Expression\n");
        printf("3. Convert and Evaluate\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter infix expression: ");
                scanf("%s", infix);
                infixToPostfix(infix, postfix);
                printf("Postfix expression: %s\n", postfix);
                break;
                
            case 2:
                printf("Enter postfix expression (use single digits): ");
                scanf("%s", postfix);
                printf("Result: %d\n", evaluatePostfix(postfix));
                break;
                
            case 3:
                printf("Enter infix expression (use single digits): ");
                scanf("%s", infix);
                infixToPostfix(infix, postfix);
                printf("Postfix expression: %s\n", postfix);
                printf("Evaluation result: %d\n", evaluatePostfix(postfix));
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