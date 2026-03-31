#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
typedef int Boolean;

/* Structure */
typedef struct Node* NodePtr;
typedef NodePtr List;
typedef NodePtr Position;
typedef int ElementType;

struct Node {
    ElementType element;
    Position next;
};

/* Function prototypes */
List CreateEmptyList(void);
Boolean isEmpty(List l);
Position Find(ElementType x, List l);
Position FindPrevious(ElementType x, List l);
void Insert(ElementType x, Position p, List l);
void Delete(ElementType x, List l);
void DeleteList(List l);
void PrintList(List l);

int main(int argc, char* argv[]) {
    char cmd;
    int key1, key2;
    FILE* input;
    Position header = NULL;
    Position temp = NULL;

    if (argc <= 1) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    header = CreateEmptyList();

    while (fscanf(input, " %c", &cmd) == 1) {
        switch (cmd) {
            // Insert command: i x y - Insert x after y or header
            case 'i':
                fscanf(input, "%d %d", &key1, &key2);

                if (key2 == -1) {
                    temp = header;
                } else {
                    temp = Find(key2, header);
                }

                Insert(key1, temp, header);
                break;

            // Delete command: d x - Delete x from the list
            case 'd':
                fscanf(input, "%d", &key1);
                Delete(key1, header);
                break;

            // Find command: f x - Find the previous node of x
            case 'f':
                fscanf(input, "%d", &key1);
                temp = FindPrevious(key1, header);
                if (temp == NULL) {
                    printf("Could not find %d in the list.\n", key1);
                } else if (temp == header) {
                    printf("Key of the previous node of %d is header.\n", key1);
                } else {
                    printf("Key of the previous node of %d is %d.\n", key1, temp->element);
                }
                break;

            // Print command: p - Print the list
            case 'p':
                PrintList(header);
                break;

            default:
                break;
        }
    }

    DeleteList(header);
    fclose(input);
    return 0;
}

/* Function definitions */
List CreateEmptyList(void) {
    List l = (List)malloc(sizeof(struct Node));
    if (l == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    // header node initialization
    l->element = -1;
    l->next = NULL;
    return l;
}

Boolean isEmpty(List l) {
    return (l->next == NULL);
}

Position Find(ElementType x, List l) {
	/* Todo 1: Implement the Find function */
	Position P;
	P = l->next;
	while(P != NULL && P->element!=x)
		P=P->next;
	return P;
}

Position FindPrevious(ElementType x, List l) {
    /* Todo 2: Implement the FindPrevious function */
	Position P;
	P=l;
	while(P->next!=NULL && P->next->element!=x)
		P=P->next;
    if (P->next == NULL)
        return NULL;
	return P;
}

void Insert(ElementType x, Position p, List l) {
    /* Todo 3: Implement the Insert function */
	if( p == NULL) {
		printf("Insertion(%d) Failed: cannot find the location to be inserted.\n",x);
		return;
	}
	Position T;
	T = malloc(sizeof(struct Node));
	if( T == NULL) {
		printf("error\n");
		return;
	}
	T->element = x;
	T->next = p->next;
	p->next = T;
}

void Delete(ElementType x, List l) { //?
    /* Todo 4: Implement the Delete function */
	Position P,T;
	P = FindPrevious(x,l);
	if(P== NULL || P->next == NULL) {
		printf("Deletion Failed: element %d is not in the list.\n",x);
		return;
	}
	T = P->next;
	P->next = T->next;
	free(T);
}

void DeleteList(List l) {
    /* Todo 5: Implement the DeleteList function */
	Position P,T;
	P = l->next;
	l->next = NULL;
	while(P!=NULL)
	{
		T = P->next;
		free(P);
		P = T;
	}
}

void PrintList(List l) {
    /* Todo 6: Implement the PrintList function */
	Position P=l->next;
	if(l==NULL||P==NULL)
		printf("your list is empty");
	while(P!=NULL) {
		printf("%d ",P->element);
		P=P->next;
	}
	printf("\n");
}
