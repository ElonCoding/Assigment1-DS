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

    if (head == -1) {
        head = new_node_index;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = head;
    } else {
        int tail = nodes[head].prev;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = tail;
        nodes[head].prev = new_node_index;
        nodes[tail].next = new_node_index;
        head = new_node_index;
    }
}

void insertAtEnd(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) {
        return;
    }
    nodes[new_node_index].data = data;

    if (head == -1) {
        head = new_node_index;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = head;
    } else {
        int tail = nodes[head].prev;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = tail;
        nodes[tail].next = new_node_index;
        nodes[head].prev = new_node_index;
    }
}

void printListForward() {
    if (head == -1) {
        return;
    }
    int temp = head;
    do {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    } while (temp != head);
    printf("\n");
}

void printListReverse() {
    if (head == -1) {
        return;
    }
    int temp = nodes[head].prev;
    do {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].prev;
    } while (temp != nodes[head].prev);
    printf("\n");
}

int main() {
    initializeFreeList();

    insertAtEnd(10);
    insertAtEnd(20);
    insertAtEnd(30);
    printListForward();
    printListReverse();

    insertAtEnd(40);
    printListForward();
    printListReverse();

    return 0;
}