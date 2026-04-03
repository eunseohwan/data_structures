#include <stdio.h>
#include <stdlib.h>

struct CircularQueueStruct {
    int *key;
    int front;
    int rear;
    int size;
    int max_queue_size;
};

typedef struct CircularQueueStruct* CircularQueue;

CircularQueue MakeEmpty(int max);
int IsEmpty(CircularQueue Q);
int IsFull(CircularQueue Q);
void Dequeue(CircularQueue Q);
void Enqueue(CircularQueue Q, int x);
void PrintFirst(CircularQueue Q);
void PrintRear(CircularQueue Q);
void DeleteQueue(CircularQueue Q);
void QueueFull(CircularQueue Q);

int main(int argc, char* argv[]){
    char command;
    FILE *input;
    CircularQueue queue = NULL;
    int queueSize;
    int tmpNum;

    if (argc < 2) return -1;
    input = fopen(argv[1], "r");
    if (input == NULL) return -1;

    while(fscanf(input, " %c", &command) != EOF){
        switch(command){
            case 'n':
                fscanf(input, "%d", &queueSize);
                queue = MakeEmpty(queueSize);
                break;
            case 'e':
                fscanf(input, "%d", &tmpNum);
                Enqueue(queue, tmpNum);
                break;
            case 'd':
                Dequeue(queue);
                break;
            case 'f':
                PrintFirst(queue);
                break;
            case 'r':
                PrintRear(queue);
                break;
            default:
                break;
        }
    }
    
    if (queue != NULL) DeleteQueue(queue);
    fclose(input);
    return 0;
}

CircularQueue MakeEmpty(int max){
    CircularQueue newQ = (CircularQueue)malloc(sizeof(struct CircularQueueStruct));
    newQ->key = (int*)malloc(sizeof(int) * max);
    newQ->front = 0;   
    newQ->rear = -1;   
    newQ->size = 0;
    newQ->max_queue_size = max;
    return newQ;
}

int IsEmpty(CircularQueue Q){ //확인필요
    // TODO
    if(Q->size==0)
        return 1;
    else 
        return 0;

}

int IsFull(CircularQueue Q){ //확인필요
    // TODO
    if(Q->size==Q->max_queue_size)
        return 1;
    else
        return 0;
}

void Enqueue(CircularQueue Q, int x){
    // TODO
    if(IsFull(Q))
        QueueFull(Q);
    Q->rear = (Q->rear+1)%Q->max_queue_size;
    Q->key[Q->rear] = x;
    Q->size++;
    printf("Enqueue %d\n",x);
}

void Dequeue(CircularQueue Q){
    // TODO
    if(IsEmpty(Q)) 
        printf("Dequeue failed: Queue is Empty\n");
    else {
        printf("Dequeue %d\n",Q->key[Q->front]);
        Q->front = (Q->front+1)%Q->max_queue_size;
        Q->size--;

    }
    
}

void PrintFirst(CircularQueue Q){
    // TODO
    if(IsEmpty(Q))
        printf("Queue is empty!\n");
    else
        printf("Elemnet in the front: %d\n",Q->key[Q->front]);
}

void PrintRear(CircularQueue Q){
    // TODO
    if(IsEmpty(Q))
        printf("Queue is empty!\n");
    else
        printf("Elemnet in the rear: %d\n",Q->key[Q->rear]);
}

void DeleteQueue(CircularQueue Q){
    // TODO
    free(Q->key);
    free(Q);
}

void QueueFull(CircularQueue Q) {
    // TODO
    int* new = (int*)malloc(sizeof(int)*(Q->max_queue_size*2));
    for(int i=0; i<Q->size; i++) {
        new[i] = Q->key[(Q->front+i)%Q->max_queue_size];
    }
    free(Q->key);
    Q->key = new;
    Q->front = 0;
    Q->max_queue_size *=2;
    Q->rear = Q->size-1;
}