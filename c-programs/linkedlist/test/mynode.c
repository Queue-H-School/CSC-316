
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    struct Node *next;
    int value;
};

struct Node *createNode(int value)
{
    struct Node *temp = malloc(sizeof(struct Node));
    temp->value = value;
    temp->next = NULL;
    return temp;

}

void printList(struct Node *head)
{
    struct Node *current = head;
    while (current != NULL)
    {
        printf("Value = %d\tNext = %p\n", current->value, current->next);
        current = current->next;

    }
}

void freeList(struct Node *head)
{
    struct Node *current = head;
    while (current != NULL)
    {
        struct Node *nextNode = current->next;
        free(current);
        current = nextNode;
    }
}

int main(void)
{
    printf("%zu\n", sizeof(struct Node));
    printf("%zu\n", sizeof(int));
    printf("%zu\n", sizeof(struct Node*));

    struct Node *a = createNode(10);
    struct Node *b = createNode(20);
    struct Node *c = createNode(30);
    a->next = b;
    b->next = c;

    printList(a);
    freeList(a);

    return 0;
}