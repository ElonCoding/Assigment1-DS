#include <stdio.h>

#define MAX_NODES 10

struct Node {
    int data;
    int next;
    int prev;
};

struct Node nodes[MAX_NODES];
int head = -1;
int free_list_head = 0;

void initializeFreeList() {
    int i = 0;
    while (i < MAX_NODES - 1) {
        nodes[i].next = i + 1;
        nodes[i].prev = -1;
        i++;
    }
    nodes[MAX_NODES - 1].next = -1;
    nodes[MAX_NODES - 1].prev = -1;
}

int getNewNode() {
    if (free_list_head == -1) {
        return -1;
    }
    int node_index = free_list_head;
    free_list_head = nodes[free_list_head].next;
    return node_index;
}

void returnNode(int node_index) {
    nodes[node_index].next = free_list_head;
    free_list_head = node_index;
}

void insertAtBeginning(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) {
        return;
    }
    nodes[new_node_index].data = data;
    nodes[new_node_index].prev = -1;
    nodes[new_node_index].next = head;

    if (head != -1) {
        nodes[head].prev = new_node_index;
    }
    head = new_node_index;
}

void insertAtSpecificPosition(int data, int position) {
    if (position <= 0) {
        insertAtBeginning(data);
        return;
    }

    int new_node_index = getNewNode();
    if (new_node_index == -1) {
        return;
    }
    nodes[new_node_index].data = data;

    int temp = head;
    int i = 0;
    while (temp != -1 && i < position - 1) {
        temp = nodes[temp].next;
        i++;
    }

    if (temp == -1) {
        returnNode(new_node_index);
        return;
    }

    nodes[new_node_index].next = nodes[temp].next;
    nodes[new_node_index].prev = temp;

    if (nodes[temp].next != -1) {
        nodes[nodes[temp].next].prev = new_node_index;
    }
    nodes[temp].next = new_node_index;
}

void printListForward() {
    int temp = head;
    printf("Traversal in forward direction: ");
    while (temp != -1) {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    }
    printf("\n");
}

void printListReverse() {
    int temp = head;
    if (temp == -1) {
        printf("Traversal in reverse direction: \n");
        return;
    }

    while (nodes[temp].next != -1) {
        temp = nodes[temp].next;
    }

    printf("Traversal in reverse direction: ");
    while (temp != -1) {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].prev;
    }
    printf("\n");
}

int main() {
    initializeFreeList();

    insertAtBeginning(1);
    insertAtEnd(3);
    insertAtEnd(4);
    insertAtSpecificPosition(2, 1);

    printf("Created Doubly Linked List by inserting at specific position: \n");
    printListForward();
    printListReverse();

    return 0;
}