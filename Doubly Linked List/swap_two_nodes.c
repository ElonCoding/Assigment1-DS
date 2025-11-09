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

void swapNodes(int x, int y) {
    if (x == y) {
        return;
    }

    int prevX = -1, currX = head;
    while (currX != -1 && nodes[currX].data != x) {
        prevX = currX;
        currX = nodes[currX].next;
    }

    int prevY = -1, currY = head;
    while (currY != -1 && nodes[currY].data != y) {
        prevY = currY;
        currY = nodes[currY].next;
    }

    if (currX == -1 || currY == -1) {
        return;
    }

    if (prevX != -1) {
        nodes[prevX].next = currY;
    } else {
        head = currY;
    }

    if (prevY != -1) {
        nodes[prevY].next = currX;
    } else {
        head = currX;
    }

    int temp = nodes[currX].next;
    nodes[currX].next = nodes[currY].next;
    nodes[currY].next = temp;

    temp = nodes[currX].prev;
    nodes[currX].prev = nodes[currY].prev;
    nodes[currY].prev = temp;

    if (nodes[currX].next != -1) {
        nodes[nodes[currX].next].prev = currX;
    }
    if (nodes[currY].next != -1) {
        nodes[nodes[currY].next].prev = currY;
    }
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

    insertAtBeginning(5);
    insertAtBeginning(4);
    insertAtBeginning(3);
    insertAtBeginning(2);
    insertAtBeginning(1);

    printf("Created Doubly Linked List: \n");
    printListForward();
    printListReverse();

    swapNodes(2, 4);
    printf("After swapping nodes 2 and 4: \n");
    printListForward();
    printListReverse();

    return 0;
}