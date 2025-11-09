# Doubly Linked List - Logic Documentation

## Overview
This implementation uses a pre-allocated array of nodes with both forward and backward links. Each node contains data, next pointer, and prev pointer (array indices).

## Core Logic Components

### 1. Memory Management Logic
```c
// Initialize free list - links all nodes in a chain
void initializeFreeList() {
    int i = 0;
    while (i < MAX_NODES - 1) {
        nodes[i].next = i + 1;
        nodes[i].prev = -1;  // No previous in free list
        i++;
    }
    nodes[MAX_NODES - 1].next = -1;
    nodes[MAX_NODES - 1].prev = -1;
}

// Get available node from free list
int getNewNode() {
    if (free_list_head == -1) {
        return -1;  // No free nodes available
    }
    int node_index = free_list_head;
    free_list_head = nodes[free_list_head].next;  // Move free list head
    return node_index;
}

// Return node to free list
void returnNode(int node_index) {
    nodes[node_index].next = free_list_head;
    free_list_head = node_index;
}
```

### 2. Node Structure Logic
```c
struct Node {
    int data;
    int next;  // Forward link (array index)
    int prev;  // 🔑 KEY: Backward link (array index)
};
```

### 3. Insertion at Beginning Logic
```c
void insertAtBeginning(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    nodes[new_node_index].prev = -1;     // 🔑 KEY: No previous for new head
    nodes[new_node_index].next = head;   // Point to current head
    
    if (head != -1) {
        nodes[head].prev = new_node_index;  // 🔑 KEY: Update old head's prev
    }
    head = new_node_index;  // Update head
}
```

### 4. Insertion at End Logic
```c
void insertAtEnd(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    nodes[new_node_index].next = -1;  // New tail
    
    if (head == -1) {
        nodes[new_node_index].prev = -1;  // First node
        head = new_node_index;
    } else {
        int temp = head;
        while (nodes[temp].next != -1) {  // Find last node
            temp = nodes[temp].next;
        }
        nodes[new_node_index].prev = temp;  // Link to previous tail
        nodes[temp].next = new_node_index;  // Link previous tail to new
    }
}
```

### 5. Insertion at Specific Position Logic
```c
void insertAtSpecificPosition(int data, int position) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (position == 0) {
        insertAtBeginning(data);
        return;
    }
    
    int temp = head;
    int i = 0;
    while (temp != -1 && i < position - 1) {  // Navigate to position-1
        temp = nodes[temp].next;
        i++;
    }
    
    if (temp == -1) {
        returnNode(new_node_index);
        return;
    }
    
    // 🔑 KEY: Update both forward and backward links
    nodes[new_node_index].next = nodes[temp].next;
    nodes[new_node_index].prev = temp;
    
    if (nodes[temp].next != -1) {
        nodes[nodes[temp].next].prev = new_node_index;
    }
    nodes[temp].next = new_node_index;
}
```

### 6. Deletion at Beginning Logic
```c
void deleteAtBeginning() {
    if (head == -1) return;
    
    int temp = head;
    head = nodes[head].next;  // Move head
    
    if (head != -1) {
        nodes[head].prev = -1;  // 🔑 KEY: Update new head's prev
    }
    
    returnNode(temp);  // Return old head to free list
}
```

### 7. Deletion at End Logic
```c
void deleteAtEnd() {
    if (head == -1) return;
    
    if (nodes[head].next == -1) {  // Only one node
        returnNode(head);
        head = -1;
        return;
    }
    
    int temp = head;
    while (nodes[temp].next != -1) {  // Find last node
        temp = nodes[temp].next;
    }
    
    // 🔑 KEY: Update previous node's next pointer
    nodes[nodes[temp].prev].next = -1;
    returnNode(temp);
}
```

### 8. Deletion at Specific Position Logic
```c
void deleteAtSpecificPosition(int position) {
    if (head == -1) return;
    
    if (position == 0) {
        deleteAtBeginning();
        return;
    }
    
    int temp = head;
    int i = 0;
    while (temp != -1 && i < position) {  // Navigate to position
        temp = nodes[temp].next;
        i++;
    }
    
    if (temp == -1) return;  // Position out of range
    
    // 🔑 KEY: Update both neighbors
    if (nodes[temp].prev != -1) {
        nodes[nodes[temp].prev].next = nodes[temp].next;
    }
    if (nodes[temp].next != -1) {
        nodes[nodes[temp].next].prev = nodes[temp].prev;
    }
    
    returnNode(temp);
}
```

### 9. Swap Two Nodes Logic
```c
void swapNodes(int data1, int data2) {
    if (data1 == data2) return;
    
    // Find both nodes
    int curr1 = head, curr2 = head;
    while (curr1 != -1 && nodes[curr1].data != data1) {
        curr1 = nodes[curr1].next;
    }
    while (curr2 != -1 && nodes[curr2].data != data2) {
        curr2 = nodes[curr2].next;
    }
    
    if (curr1 == -1 || curr2 == -1) return;
    
    // 🔑 KEY: Swap data (simpler than swapping links)
    int temp = nodes[curr1].data;
    nodes[curr1].data = nodes[curr2].data;
    nodes[curr2].data = temp;
}
```

### 10. Bidirectional Traversal Logic
```c
void printListForward() {
    int temp = head;
    while (temp != -1) {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    }
    printf("\n");
}

void printListReverse() {
    if (head == -1) return;
    
    int temp = head;
    while (nodes[temp].next != -1) {  // Find last node
        temp = nodes[temp].next;
    }
    
    // 🔑 KEY: Traverse backward using prev links
    while (temp != -1) {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].prev;
    }
    printf("\n");
}
```

## Key Logic Patterns

1. **Memory Management**: Same as Singly Linked List
2. **Bidirectional Links**: Each node has both `next` and `prev` pointers
3. **Insertion Logic**: Update both forward and backward links
4. **Deletion Logic**: Update both neighbors' links
5. **Traversal Logic**: Forward until -1, reverse from tail to head
6. **Swap Logic**: Swap data instead of links (simpler approach)

## Data Structure
- Uses array indices instead of pointers
- Pre-allocated array of `MAX_NODES` (10) nodes
- Each node contains `int data`, `int next`, and `int prev` (array indices)
- Global variables: `head` and `free_list_head`
- 🔑 KEY: Bidirectional linking allows reverse traversal