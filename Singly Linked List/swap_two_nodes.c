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

void swapNodes(int data1, int data2) {
    if (data1 == data2) {
        return;
    }

    int prev1 = -1;
    int curr1 = head;
    while (curr1 != -1 && nodes[curr1].data != data1) {
        prev1 = curr1;
        curr1 = nodes[curr1].next;
    }

    int prev2 = -1;
    int curr2 = head;
    while (curr2 != -1 && nodes[curr2].data != data2) {
        prev2 = curr2;
        curr2 = nodes[curr2].next;
    }

    if (curr1 == -1 || curr2 == -1) {
        return;
    }

    if (prev1 != -1) {
        nodes[prev1].next = curr2;
    } else {
        head = curr2;
    }

    if (prev2 != -1) {
        nodes[prev2].next = curr1;
    } else {
        head = curr1;
    }

    int temp = nodes[curr1].next;
    nodes[curr1].next = nodes[curr2].next;
    nodes[curr2].next = temp;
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

    printf("Before swapping: ");
    printList();

    swapNodes(2, 4);
    printf("After swapping 2 and 4: ");
    printList();

    swapNodes(1, 5);
    printf("After swapping 1 and 5: ");
    printList();

    swapNodes(3, 3);
    printf("After swapping 3 and 3 (same node): ");
    printList();

    return 0;
}