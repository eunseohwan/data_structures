#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 10

typedef struct Stack {
    int* key;
    int top;
    int capacity;
} Stack;

// stack operation functions
Stack* CreateStack();
void Push(Stack* s, int x);
int Pop(Stack* s);
int Top(Stack* s);
void DeleteStack(Stack* s);
int IsEmpty(Stack* s);
int IsFull(Stack* s);
void StackFull(Stack* s);

// postfix evaluation function
void PostfixEvaluation(Stack* s, char token);

// function implementations
Stack* CreateStack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->key = (int*)malloc(sizeof(int) * MAX_STACK_SIZE);
    s->capacity = MAX_STACK_SIZE;
    s->top = -1;
    return s;
}

int IsFull(Stack* s) {
    /* TODO: Check if stack is full - return 1 if stack is full, 0 otherwise */
    if (s->top==s->capacity-1)
        return 1;
    else
        return 0;
}

int IsEmpty(Stack* s) {
    /* TODO: Check if stack is empty - return 1 if stack is empty, 0 otherwise */
    if (s->top<0)
        return 1;
    else
        return 0;
}

void Push(Stack* s, int x) {
    /* TODO: Implement Push operation */
    if(IsFull(s)) 
        StackFull(s);
    s->key[++s->top] = x;
}

int Pop(Stack* s) {
    /* TODO: Implement Pop operation */
    if (IsEmpty(s)) {
        printf("\nStackis Empty!");
        exit(1);
    }
    return s->key[s->top--];
}

int Top(Stack* s) {
    /* TODO: Implement Top getter */
    return s->key[s->top];

}

void DeleteStack(Stack* s) {
    free(s->key);
    free(s);
}

void StackFull(Stack* s) {
    /* TODO: Implement stack full handling - double the capacity */
    int* new = malloc(sizeof(int)*s->capacity*2);
    for (int i = 0; i<=s->top; i++) {
        new[i] = s->key[i];
    }
    free(s->key);
    s->key = new;
    s->capacity *=2;
}

void PostfixEvaluation(Stack* s, char token) {
    /* TODO: Implement postfix evaluation logic */
    if(token>='0'&&token<='9') {
        int num = token-'0';
        Push(s,num);
    }
    else if(token=='+'||token=='-'||token=='*'||token=='/'||token=='%') {
        int s1 = Pop(s);
        int s2 = Pop(s);
        if(token=='+')
            Push(s,s2+s1);
        else if(token=='-')
            Push(s,s2-s1);
        else if(token=='*')
            Push(s,s2*s1);
        else if(token=='%')
            Push(s,s2%s1);
        else if(token=='/')
            Push(s,s2/s1);
    }

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file_name>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: File '%s' not found.\n", argv[1]);
        return 1;
    }

    Stack* s = CreateStack();
    char ch;

    printf("Top numbers: ");

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '!') {
                printf("\nPostfix Evaluation is Done!");
                break;}
        PostfixEvaluation(s, ch);
        printf("%d ", Top(s));
    }

    printf("\n");
    printf("evaluation result: %d\n", Pop(s));

    fclose(fp);
    DeleteStack(s);
    return 0;
}
