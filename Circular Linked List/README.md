# Circular Linked List - Logic Documentation

## Overview
This implementation uses a pre-allocated array of nodes forming a circular structure. The last node points back to the first node, creating a circular chain. Uses both head and tail pointers for efficient operations.

## Core Logic Components

### 1. Memory Management Logic
```c
// Initialize free list - links all nodes in a chain
void initializeFreeList() {
    int i = 0;
    while (i < MAX_NODES - 1) {
        nodes[i].next = i + 1;
        i++;
    }
    nodes[MAX_NODES - 1].next = -1;
}

// Get available node from free list
int getNewNode() {
    if (free_list_head == -1) {
        return -1;  // No free nodes available
    }
    int node_index = free_list_head;
    free_list_head = nodes[free_list_head].next;
    return node_index;
}

// Return node to free list
void returnNode(int node_index) {
    nodes[node_index].next = free_list_head;
    free_list_head = node_index;
}
```

### 2. Circular Structure Logic
```c
// 🔑 KEY: Maintain both head and tail pointers
int head = -1;
int tail = -1;

struct Node {
    int data;
    int next;  // Circular link (array index)
};
```

### 3. Insertion at Beginning Logic
```c
void insertAtBeginning(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (head == -1) {
        // 🔑 KEY: First node - points to itself
        head = new_node_index;
        tail = new_node_index;
        nodes[new_node_index].next = head;  // Circular link
    } else {
        nodes[new_node_index].next = head;  // Point to current head
        head = new_node_index;              // Update head
        nodes[tail].next = head;            // 🔑 KEY: Tail points to new head
    }
}
```

### 4. Insertion at End Logic
```c
void insertAtEnd(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    nodes[new_node_index].next = head;  // 🔑 KEY: Always points to head (circular)
    
    if (head == -1) {
        head = new_node_index;
        tail = new_node_index;
    } else {
        nodes[tail].next = new_node_index;  // Current tail points to new node
        tail = new_node_index;              // Update tail
    }
}
```

### 5. Insertion at Specific Position Logic
```c
void insertAtSpecificPosition(int data, int position) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (head == -1) {
        // 🔑 KEY: First node - circular structure
        head = new_node_index;
        tail = new_node_index;
        nodes[new_node_index].next = head;
        return;
    }
    
    if (position == 0) {
        insertAtBeginning(data);
        returnNode(new_node_index);
        return;
    }
    
    int temp = head;
    int prev = -1;
    int i = 0;
    
    // 🔑 KEY: Navigate circularly, stop at position or back to head
    do {
        if (i == position - 1) {
            nodes[new_node_index].next = nodes[temp].next;
            nodes[temp].next = new_node_index;
            
            if (temp == tail) {  // 🔑 KEY: Update tail if inserted at end
                tail = new_node_index;
            }
            return;
        }
        prev = temp;
        temp = nodes[temp].next;
        i++;
    } while (temp != head && i < position);
    
    returnNode(new_node_index);  // Position out of range
}
```

### 6. Deletion at Beginning Logic
```c
void deleteAtBeginning() {
    if (head == -1) return;
    
    int temp = head;
    
    if (head == tail) {
        // 🔑 KEY: Only one node
        head = -1;
        tail = -1;
    } else {
        head = nodes[head].next;              // Move head
        nodes[tail].next = head;              // 🔑 KEY: Tail points to new head
    }
    
    returnNode(temp);
}
```

### 7. Deletion at End Logic
```c
void deleteAtEnd() {
    if (head == -1) return;
    
    if (head == tail) {
        // 🔑 KEY: Only one node
        returnNode(head);
        head = -1;
        tail = -1;
        return;
    }
    
    int temp = head;
    int prev = -1;
    
    // 🔑 KEY: Navigate to find node before tail
    while (nodes[temp].next != tail) {
        temp = nodes[temp].next;
    }
    
    returnNode(tail);               // Return old tail
    tail = temp;                    // Update tail
    nodes[tail].next = head;        // 🔑 KEY: New tail points to head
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
    int prev = -1;
    int i = 0;
    
    // 🔑 KEY: Navigate circularly
    do {
        if (i == position) {
            nodes[prev].next = nodes[temp].next;  // Bypass the node
            
            if (temp == tail) {  // 🔑 KEY: Update tail if deleted last node
                tail = prev;
            }
            
            returnNode(temp);
            return;
        }
        prev = temp;
        temp = nodes[temp].next;
        i++;
    } while (temp != head && i <= position);
}
```

### 9. Swap Two Nodes Logic
```c
void swapNodes(int data1, int data2) {
    if (data1 == data2) return;
    
    // Find both nodes
    int curr1 = head, curr2 = head;
    do {
        if (nodes[curr1].data == data1) break;
        curr1 = nodes[curr1].next;
    } while (curr1 != head);
    
    do {
        if (nodes[curr2].data == data2) break;
        curr2 = nodes[curr2].next;
    } while (curr2 != head);
    
    if (nodes[curr1].data != data1 || nodes[curr2].data != data2) return;
    
    // 🔑 KEY: Swap data (simpler than swapping links in circular list)
    int temp = nodes[curr1].data;
    nodes[curr1].data = nodes[curr2].data;
    nodes[curr2].data = temp;
}
```

### 10. Circular Traversal Logic
```c
void printList() {
    if (head == -1) return;
    
    int temp = head;
    do {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    } while (temp != head);  // 🔑 KEY: Loop until back to head
    
    printf("\n");
}
```

## Key Logic Patterns

1. **Memory Management**: Same as other implementations
2. **Circular Structure**: Last node points to head, tail points to head
3. **Dual Pointers**: Both head and tail maintained for efficiency
4. **Insertion Logic**: Update circular links, handle head/tail updates
5. **Deletion Logic**: Update circular links, handle head/tail updates
6. **Traversal Logic**: Do-while loop until back to head
7. **Position Operations**: Navigate circularly, handle wrap-around

## Data Structure
- Uses array indices instead of pointers
- Pre-allocated array of `MAX_NODES` (10) nodes
- Each node contains `int data` and `int next` (array index)
- Global variables: `head`, `tail`, and `free_list_head`
- 🔑 KEY: Circular linking where tail.next = head