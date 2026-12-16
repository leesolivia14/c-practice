#include <stdio.h>
#include <stdlib.h>

// what is a linked list really?
// a list of nodes.
// what is a node then?
// it has a value for itself and a pointer for the next node.
struct Node {
    int value;
    struct Node *next;
};

struct Node *push_front(struct Node *head, int value) {
    // malloc a new node, but check if we have allocatable memory first
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        return head;
    }

    // set its value 
    node->value = value;
    // pointa its next at the old head
    node->next = head;

    // return the new node as the new head
    return node;
}

int main(void) {
    struct Node *head = NULL; // empty list
    head = push_front(head, 1);
    head = push_front(head, 2);
    printf("%d\n", head->value);
    return 0;
}