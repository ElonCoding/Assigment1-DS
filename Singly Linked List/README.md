# Singly Linked List - Logic Documentation

## Overview
This implementation uses a pre-allocated array of nodes instead of dynamic memory allocation. Each node contains data and a next pointer (array index).

## Core Logic Components

### 1. Memory Management Logic
```c
// Initialize free list - links all nodes in a chain
void initializeFreeList() {
    int i = 0;
    while (i < MAX_NODES - 1) {
        nodes[i].next = i + 1;  // Link current node to next
        i++;
    }
    nodes[MAX_NODES - 1].next = -1;  // End marker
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

### 2. Insertion at Beginning Logic
```c
void insertAtBeginning(int data) {
    int new_node_index = getNewNode();  // Get free node
    if (new_node_index == -1) return;   // Check availability
    
    nodes[new_node_index].data = data;   // Set data
    nodes[new_node_index].next = head;  // Point to current head
    head = new_node_index;                // Update head pointer
}
```

### 3. Insertion at End Logic
```c
void insertAtEnd(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    nodes[new_node_index].next = -1;  // New tail points to -1
    
    if (head == -1) {
        head = new_node_index;  // First node
    } else {
        int temp = head;
        while (nodes[temp].next != -1) {  // Find last node
            temp = nodes[temp].next;
        }
        nodes[temp].next = new_node_index;  // Link last node to new node
    }
}
```

### 4. Insertion at Specific Position Logic
```c
void insertAtSpecificPosition(int data, int position) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (position == 0) {
        insertAtBeginning(data);  // Handle position 0
        return;
    }
    
    int temp = head;
    int i = 0;
    while (temp != -1 && i < position - 1) {  // Navigate to position-1
        temp = nodes[temp].next;
        i++;
    }
    
    if (temp == -1) {
        returnNode(new_node_index);  // Position out of range
        return;
    }
    
    nodes[new_node_index].next = nodes[temp].next;  // Link new node
    nodes[temp].next = new_node_index;              // Link previous node
}
```

### 5. Deletion at Beginning Logic
```c
void deleteAtBeginning() {
    if (head == -1) return;  // Empty list
    
    int temp = head;
    head = nodes[head].next;  // Move head to next node
    returnNode(temp);         // Return old head to free list
}
```

### 6. Deletion at End Logic
```c
void deleteAtEnd() {
    if (head == -1) return;
    
    if (nodes[head].next == -1) {  // Only one node
        returnNode(head);
        head = -1;
        return;
    }
    
    int temp = head;
    int prev = -1;
    while (nodes[temp].next != -1) {  // Find last node and its predecessor
        prev = temp;
        temp = nodes[temp].next;
    }
    
    nodes[prev].next = -1;  // Set new tail
    returnNode(temp);       // Return old tail to free list
}
```

### 7. Deletion at Specific Position Logic
```c
void deleteAtSpecificPosition(int position) {
    if (head == -1) return;
    
    if (position == 0) {
        deleteAtBeginning();  // Handle position 0
        return;
    }
    
    int temp = head;
    int prev = -1;
    int i = 0;
    while (temp != -1 && i < position) {  // Navigate to position
        prev = temp;
        temp = nodes[temp].next;
        i++;
    }
    
    if (temp == -1) return;  // Position out of range
    
    nodes[prev].next = nodes[temp].next;  // Bypass the node
    returnNode(temp);                     // Return to free list
}
```

### 8. Swap Two Nodes Logic
```c
void swapNodes(int data1, int data2) {
    if (data1 == data2) return;  // Same data, no swap needed
    
    // Find both nodes and their predecessors
    int prev1 = -1, curr1 = head;
    while (curr1 != -1 && nodes[curr1].data != data1) {
        prev1 = curr1;
        curr1 = nodes[curr1].next;
    }
    
    int prev2 = -1, curr2 = head;
    while (curr2 != -1 && nodes[curr2].data != data2) {
        prev2 = curr2;
        curr2 = nodes[curr2].next;
    }
    
    if (curr1 == -1 || curr2 == -1) return;  // One or both not found
    
    // Update head if necessary
    if (prev1 != -1) nodes[prev1].next = curr2;
    else head = curr2;
    
    if (prev2 != -1) nodes[prev2].next = curr1;
    else head = curr1;
    
    // Swap next pointers
    int temp = nodes[curr1].next;
    nodes[curr1].next = nodes[curr2].next;
    nodes[curr2].next = temp;
}
```

### 9. Traversal Logic
```c
void printList() {
    int temp = head;
    while (temp != -1) {  // 🔑 KEY: Loop until end (-1)
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;  // Move to next node
    }
    printf("\n");
}
```

## Key Logic Patterns

1. **Memory Management**: Free list management with `getNewNode()` and `returnNode()`
2. **Insertion Logic**: Get node → Set data → Update links → Update head
3. **Deletion Logic**: Find node → Update neighbors → Return to free list
4. **Traversal Logic**: Loop until -1 (end of list)
5. **Position-based Operations**: Navigate to position-1, then insert/delete
6. **Swap Logic**: Find nodes + predecessors → Swap links → Update head if needed

## Data Structure
- Uses array indices instead of pointers
- Pre-allocated array of `MAX_NODES` (10) nodes
- Each node contains `int data` and `int next` (array index)
- Global variables: `head` and `free_list_head`