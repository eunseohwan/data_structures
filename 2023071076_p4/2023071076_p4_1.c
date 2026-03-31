#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 10

typedef struct Stack {
    int* key;
    int top;
    int capacity;
} Stack;

/* TODO: precedence table */

// stack operation 함수
Stack* CreateStack();
void Push(Stack* s, int x);
int Pop(Stack* s);
int Top(Stack* s);
void DeleteStack(Stack* s);
int IsEmpty(Stack* s);
int IsFull(Stack* s);
void StackFull(Stack* s);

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

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file_name> <output_file_name>\n", argv[0]);
        return 1;
    }

    FILE* fin = fopen(argv[1], "r");
    if (fin == NULL) {
        printf("Error: File '%s' not found.\n", argv[1]);
        return 1;
    }

    FILE* fout = fopen(argv[2], "w");
    if (fout == NULL) {
        printf("Error: File '%s' not found.\n", argv[2]);
        return 1;
    }

    Stack* s = CreateStack();
    char ch;

    /* TODO: Implement infix to postfix conversion logic */
    while((ch=fgetc(fin))!=EOF) {
        if(ch>='0'&&ch<='9') 
            fputc(ch,fout);
        else if(ch=='(') 
            Push(s,ch);
        else if(ch==')') {
            while(!IsEmpty(s)&&Top(s)!='(')
                fputc(Pop(s),fout);
            Pop(s);
        }
        else if(ch=='*'||ch=='/'||ch=='%') {
            while(!IsEmpty(s)&&(Top(s)=='*'||Top(s)=='/'||Top(s)=='%'))
                fputc(Pop(s),fout);
            Push(s,ch);
        }
        else if(ch =='+'||ch=='-') {
            while(!IsEmpty(s)&&(Top(s)=='%'||Top(s)=='*'||Top(s)=='/'||Top(s)=='+'||Top(s)=='-')) {
                fputc(Pop(s),fout);
            }
            Push(s,ch);
        }

    }
    while(!IsEmpty(s)) 
        fputc(Pop(s),fout);
    fputc('!',fout);

    printf("Infix to Postfix conversion is Done!\n");

    fclose(fin);
    fclose(fout);
    DeleteStack(s);
    return 0;
}
