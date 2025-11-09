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

void swapNodes(int data1, int data2) {
    if (head == -1 || data1 == data2) {
        return;
    }

    int prev1 = -1;
    int curr1 = head;
    int prev2 = -1;
    int curr2 = head;
    int found1 = 0;
    int found2 = 0;

    int temp = head;
    do {
        if (nodes[temp].data == data1) {
            curr1 = temp;
            found1 = 1;
        }
        if (nodes[temp].data == data2) {
            curr2 = temp;
            found2 = 1;
        }
        if (found1 && found2) {
            break;
        }
        prev1 = temp;
        temp = nodes[temp].next;
    } while (temp != head);

    if (!found1 || !found2) {
        return;
    }

    temp = head;
    do {
        if (nodes[nodes[temp].next].data == data1) {
            prev1 = temp;
        }
        if (nodes[nodes[temp].next].data == data2) {
            prev2 = temp;
        }
        temp = nodes[temp].next;
    } while (temp != head);

    if (curr1 == head) {
        head = curr2;
    } else if (curr2 == head) {
        head = curr1;
    }

    if (curr1 == tail) {
        tail = curr2;
    } else if (curr2 == tail) {
        tail = curr1;
    }

    if (prev1 != -1) {
        nodes[prev1].next = curr2;
    }
    if (prev2 != -1) {
        nodes[prev2].next = curr1;
    }

    int temp_next = nodes[curr1].next;
    nodes[curr1].next = nodes[curr2].next;
    nodes[curr2].next = temp_next;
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
    insertAtBeginning(40);
    printList();

    swapNodes(20, 40);
    printList();

    swapNodes(10, 30);
    printList();

    return 0;
}