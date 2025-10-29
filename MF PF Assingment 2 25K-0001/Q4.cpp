//Momin Faisal 25K-0001
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10
int stack[MAX_SIZE];
int top = -1;

void push() {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow. Cannot push element.\n");
    } else {
        int val;
        printf("Enter element to push: ");
        scanf("%d", &val);
        top++;
        stack[top] = val;
        printf("%d pushed to stack.\n", val);
    }
}

void pop() {
    if (top <= -1) {
        printf("Stack Underflow. Cannot pop element.\n");
    } else {
        printf("%d popped from stack.\n", stack[top]);
        top--;
    }
}

void peek() {
    if (top <= -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Top element is: %d\n", stack[top]);
    }
}

void display() {
    if (top <= -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Elements in stack are: ");
        for (int i = top; i >= 0; i--) {
            printf("%d ", stack[i]);
        }
        printf("\n");
    }
}

int main() {
    int choice = 0;

    while (choice != 5) {
        printf("\n--- Stack Operations Menu ---\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
