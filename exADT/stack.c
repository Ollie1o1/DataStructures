#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 4

// Stack structure
struct Stack {
    int* array;
    int top;
    int capacity;
};

// Initialize stack
void initStack(struct Stack* stack) {
    stack->array = (int*)malloc(INITIAL_CAPACITY * sizeof(int));
    stack->top = -1;
    stack->capacity = INITIAL_CAPACITY;
}

// Push element
void push(struct Stack* stack, int data) {
    if (stack->top + 1 == stack->capacity) {
        stack->capacity *= 2;
        stack->array = (int*)realloc(stack->array, stack->capacity * sizeof(int));
    }
    stack->array[++stack->top] = data;
}

// Pop element
int pop(struct Stack* stack) {
    if (stack->top == -1) return -1;  // Empty
    return stack->array[stack->top--];
}

// Peek top element
int peek(struct Stack* stack) {
    if (stack->top == -1) return -1;
    return stack->array[stack->top];
}

int main() {
    struct Stack stack;
    initStack(&stack);
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);
    printf("Peek: %d\n", peek(&stack));  // 30
    printf("Pop: %d\n", pop(&stack));    // 30
    free(stack.array);
    return 0;
}
