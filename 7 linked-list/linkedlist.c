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

void print_list(const struct Node *head) {
    // walk with a pointer until it is NULL, printing each value
    const struct Node *pointer = head;
    while (pointer != NULL) {
        printf("%d ", pointer->value);
        pointer = pointer->next;
    }
}

size_t list_length(const struct Node *head) {
    // count the nodes by walking the chain.
    // a pointer does not remember a length, so you find it by walking.
    const struct Node *pointer = head;
    size_t length = 0;
    while (pointer != NULL) {
        length += 1;
        pointer = pointer->next;
    }
    return length;
}

void free_list(struct Node *head) {
    /*
    your first instinct might be just to get a pointer
    and just like keep traversing pointer->next,
    but that pointer is sitting in a different place of memory
    than head, so freeing the pointer does nothing.
    We have to free the actual head.
    */
    while (head != NULL) {
        struct Node *next = head->next;  // read node 2's address out of node 3
        free(head);                      // release node 3
        head = next;                     // now the head slot holds node 2
    }
}

int main(void) {
    struct Node *head = NULL; // empty list
    head = push_front(head, 1);
    head = push_front(head, 2);
    head = push_front(head, 3);
    
    // printf("%d\n", head->value);
    print_list(head);
    printf("\n");
    size_t length = list_length(head);
    printf("length = %zu\n", length);
    free_list(head);

    return 0;
}