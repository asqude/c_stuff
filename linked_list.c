#include <stdio.h>
#include <stdlib.h>

// Define the Node structure
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 1. ADD: Appends a new node to the end of the list
void add(Node** head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;

    // If the list is empty, the new node becomes the head
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    // Otherwise, traverse to the last node
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    
    // Link the last node to the new node
    temp->next = newNode;
}

// 2. INSERT: Inserts a node at a specific 0-indexed position
void insert(Node** head, int data, int position) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = data;

    // Case 1: Insert at the beginning (index 0)
    if (position == 0) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    // Case 2: Traverse to the node just before the insertion point
    Node* temp = *head;
    for (int i = 0; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }

    // If the position is out of bounds
    if (temp == NULL) {
        printf("Position %d is out of bounds.\n", position);
        free(newNode);
        return;
    }

    // Adjust the pointers to insert the node
    newNode->next = temp->next;
    temp->next = newNode;
}

// Helper function to print the list
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Helper function to free memory
void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    Node* head = NULL; // Start with an empty list

    printf("--- Testing Add (Append) ---\n");
    add(&head, 10);
    add(&head, 20);
    add(&head, 30);
    printList(head); // Output: 10 -> 20 -> 30 -> NULL

    printf("\n--- Testing Insert ---\n");
    // Insert 15 at index 1 (between 10 and 20)
    insert(&head, 15, 1);
    printList(head); // Output: 10 -> 15 -> 20 -> 30 -> NULL

    // Insert 5 at index 0 (new head)
    insert(&head, 5, 0);
    printList(head); // Output: 5 -> 10 -> 15 -> 20 -> 30 -> NULL

    // Insert 35 at index 5 (at the very end)
    insert(&head, 35, 5);
    printList(head); // Output: 5 -> 10 -> 15 -> 20 -> 30 -> 35 -> NULL

    // Clean up memory
    freeList(head);
    return 0;
}
