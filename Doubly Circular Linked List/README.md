# Doubly Circular Linked List - Logic Documentation

## Overview
This implementation combines doubly linked list (bidirectional links) with circular structure. Each node has both forward and backward links, and the list forms a complete circle where the last node connects back to the first.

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
    free_list_head = nodes[free_list_head].next;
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
    int prev;  // Backward link (array index)
};

// 🔑 KEY: Only head pointer needed - can derive tail from head.prev
int head = -1;
```

### 3. Insertion at Beginning Logic
```c
void insertAtBeginning(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (head == -1) {
        // 🔑 KEY: First node - circular doubly links
        head = new_node_index;
        nodes[new_node_index].next = head;  // Points to self
        nodes[new_node_index].prev = head;  // Points to self
    } else {
        // 🔑 KEY: Get tail from head's prev (circular property)
        int tail = nodes[head].prev;
        
        nodes[new_node_index].next = head;    // New node points to current head
        nodes[new_node_index].prev = tail;    // New node points to tail
        nodes[head].prev = new_node_index;    // Current head's prev points to new node
        nodes[tail].next = new_node_index;    // Tail's next points to new node
        head = new_node_index;                // Update head
    }
}
```

### 4. Insertion at End Logic
```c
void insertAtEnd(int data) {
    int new_node_index = getNewNode();
    if (new_node_index == -1) return;
    
    nodes[new_node_index].data = data;
    
    if (head == -1) {
        // 🔑 KEY: First node - circular doubly links
        head = new_node_index;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = head;
    } else {
        // 🔑 KEY: Get tail from head's prev (circular property)
        int tail = nodes[head].prev;
        
        nodes[new_node_index].next = head;    // New tail points to head
        nodes[new_node_index].prev = tail;    // New tail points to old tail
        nodes[tail].next = new_node_index;    // Old tail points to new tail
        nodes[head].prev = new_node_index;    // Head's prev points to new tail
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
        // 🔑 KEY: First node - circular doubly structure
        head = new_node_index;
        nodes[new_node_index].next = head;
        nodes[new_node_index].prev = head;
        return;
    }
    
    if (position == 0) {
        insertAtBeginning(data);
        returnNode(new_node_index);
        return;
    }
    
    int temp = head;
    int i = 0;
    
    // 🔑 KEY: Navigate circularly until position or back to head
    do {
        if (i == position - 1) {
            // 🔑 KEY: Insert with full circular doubly linking
            int next_node = nodes[temp].next;
            
            nodes[new_node_index].next = next_node;
            nodes[new_node_index].prev = temp;
            nodes[temp].next = new_node_index;
            nodes[next_node].prev = new_node_index;
            
            return;
        }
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
    
    if (nodes[head].next == head) {
        // 🔑 KEY: Only one node
        head = -1;
    } else {
        // 🔑 KEY: Get tail from head's prev
        int tail = nodes[head].prev;
        
        head = nodes[head].next;              // Move head
        nodes[head].prev = tail;              // New head's prev points to tail
        nodes[tail].next = head;              // Tail's next points to new head
    }
    
    returnNode(temp);
}
```

### 7. Deletion at End Logic
```c
void deleteAtEnd() {
    if (head == -1) return;
    
    if (nodes[head].next == head) {
        // 🔑 KEY: Only one node
        returnNode(head);
        head = -1;
        return;
    }
    
    // 🔑 KEY: Get tail from head's prev (circular property)
    int tail = nodes[head].prev;
    int prev_to_tail = nodes[tail].prev;
    
    nodes[prev_to_tail].next = head;  // New tail points to head
    nodes[head].prev = prev_to_tail;  // Head's prev points to new tail
    
    returnNode(tail);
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
    
    // 🔑 KEY: Navigate circularly
    do {
        if (i == position) {
            // 🔑 KEY: Update both forward and backward links
            nodes[nodes[temp].prev].next = nodes[temp].next;
            nodes[nodes[temp].next].prev = nodes[temp].prev;
            
            returnNode(temp);
            return;
        }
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
    
    // 🔑 KEY: Swap data (simpler than swapping links in circular doubly list)
    int temp = nodes[curr1].data;
    nodes[curr1].data = nodes[curr2].data;
    nodes[curr2].data = temp;
}
```

### 10. Bidirectional Circular Traversal Logic
```c
void printListForward() {
    if (head == -1) return;
    
    int temp = head;
    do {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].next;
    } while (temp != head);  // 🔑 KEY: Loop until back to head
    
    printf("\n");
}

void printListReverse() {
    if (head == -1) return;
    
    // 🔑 KEY: Start from head's prev (tail) and go backward
    int temp = nodes[head].prev;
    do {
        printf("%d ", nodes[temp].data);
        temp = nodes[temp].prev;
    } while (temp != nodes[head].prev);  // Loop until back to start
    
    printf("\n");
}
```

## Key Logic Patterns

1. **Memory Management**: Same as other implementations
2. **Circular Doubly Links**: Each node has both `next` and `prev`, forming complete circle
3. **Tail Access**: Always available via `nodes[head].prev` (circular property)
4. **Insertion Logic**: Update 4 links (new node's next/prev, neighbors' links)
5. **Deletion Logic**: Update 2 links (bypass the deleted node)
6. **Traversal Logic**: Do-while loops until back to starting point
7. **Position Operations**: Navigate circularly, handle wrap-around

## Data Structure
- Uses array indices instead of pointers
- Pre-allocated array of `MAX_NODES` (10) nodes
- Each node contains `int data`, `int next`, and `int prev` (array indices)
- Global variables: `head` and `free_list_head`
- 🔑 KEY: Complete circular structure where head.prev = tail and tail.next = head
- 🔑 KEY: Bidirectional traversal in circular manner