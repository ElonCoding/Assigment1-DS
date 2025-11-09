#include <stdio.h>

#define MAX_NODES 10

struct Node {
    int data;
    int next;
};

struct Node nodes[MAX_NODES];
int head = -1;
int tail = -1;
int free_list_head = 0;

void initializeFreeList() {
    int i = 0;
    while (i < MAX_NODES - 1) {
        nodes[i].next = i + 1;
        i++;
    }
    nodes[MAX_NODES - 1].next = -1;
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
        tail = new_node_index;
        nodes[new_node_index].next = head;
    } else {
        nodes[new_node_index].next = head;
        head = new_node_index;
        nodes[tail].next = head;
    }
}

void insertAtSpecificPosition(int data, int position) {
    if (position < 1) {
        return;
    }
    if (position == 1) {
        insertAtBeginning(data);
        return;
    }

    int new_node_index = getNewNode();
    if (new_node_index == -1) {
        return;
    }
    nodes[new_node_index].data = data;

    if (head == -1) {
        head = new_node_index;
        tail = new_node_index;
        nodes[new_node_index].next = head;
        return;
    }

    int temp = head;
    int i = 1;
    while (i < position - 1 && temp != tail) {
        temp = nodes[temp].next;
        i++;
    }

    nodes[new_node_index].next = nodes[temp].next;
    nodes[temp].next = new_node_index;
    if (temp == tail) {
        tail = new_node_index;
    }
}

void printList() {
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

int main() {
    initializeFreeList();

    insertAtBeginning(10);
    insertAtBeginning(20);
    insertAtBeginning(30);
    printList();

    insertAtSpecificPosition(15, 2);
    printList();

    insertAtSpecificPosition(5, 1);
    printList();

    insertAtSpecificPosition(25, 4);
    printList();

    return 0;
}