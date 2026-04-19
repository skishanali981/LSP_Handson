#include "dll.h"
#include <stdlib.h>
#include <memory.h>
#include <stdio.h>

/*More functions*/
int remove_data_from_dll_by_data_ptr(dll_t *dll, void *data) {
    if (!dll || !data) return -1;

    // Head node deletion
    if (data == dll->head->data) {
        dll_node_t *old_head = dll->head;
        dll->head = old_head->right;
        if (dll->head != NULL)
            dll->head->left = NULL;  // disconnect left ptr of new head
        free(old_head);
        return 0;
    }

    // Search for node
    dll_node_t *temp = dll->head;
    while (temp != NULL && temp->data != data) {
        temp = temp->right;
    }
    if (temp == NULL) return -1;  // not found

    // Unlink the node
    dll_node_t *left_node  = temp->left;
    dll_node_t *right_node = temp->right;
    if (left_node)  left_node->right = right_node;
    if (right_node) right_node->left = left_node;

    free(temp);
    return 0;
}

/*return 0 if empty, -1 if not empty*/
int
is_dll_empty (dll_t *dll){
    if (!dll || !dll->head)
        return 0;
    return -1;
}

/* delete all nodes from a dll, but do not free appln data*/
void
drain_dll (dll_t *dll){
    if (!dll || !dll->head)
        return;
    dll_node_t *temp = calloc(1, sizeof(dll_node_t));
    dll_node_t *buffer = calloc(1, sizeof(dll_node_t));
    temp = dll->head;
    while(temp){
        buffer = temp;
        temp = temp->right;
        free(buffer);
    }
    printf("The Buffer has been drained successfully: \n");
}