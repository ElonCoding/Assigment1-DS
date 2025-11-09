#include <stdio.h>

#define MAX_NODES 10

struct Node {
    int data;
    int next;
};

struct Node nodes[MAX_NODES];
int head = -1;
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
    nodes[new_node_index].next = head;
    head = new_node_index;
}

void deleteAtEnd() {
    if (head == -1) {
        return;
    }

    if (nodes[head].next == -1) {
        returnNode(head);
        head = -1;
        return;
    }

    int temp = head;
    while (nodes[nodes[temp].next].next != -1) {
        temp = nodes[temp].next;
    }
    
    returnNode(nodes[temp].next);
    nodes[temp].next = -1;
}

void printList() {
    int temp = head;
    printf("Created Singly Linked List: ");
    while (temp != -1) {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    }
    printf("\n");
}

int main() {
    initializeFreeList();

    insertAtBeginning(1);
    insertAtBeginning(2);
    insertAtBeginning(3);
    insertAtBeginning(4);
    insertAtBeginning(5);

    printf("Before deletion: ");
    printList();

    deleteAtEnd();
    printf("After deletion at end: ");
    printList();

    deleteAtEnd();
    printf("After another deletion at end: ");
    printList();

    return 0;
}