#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the node structure for a singly linked list
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Function to create a new node
Node* createNode(int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) { // Always check malloc
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Insert a node at the end of the list
void insertEnd(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

// Bubble sort on linked list (swapping values only)
void bubbleSort(Node* head) {
    if (head == NULL) return;
    int swapped;
    Node* ptr;
    Node* last = NULL;

    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                // Swap values
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr; // After each pass, the largest element is at the end
    } while (swapped);
}

// Print the list in rows of 5 numbers
void printList(Node* head) {
    int count = 0;
    while (head != NULL) {
        printf("%4d ", head->data);
        head = head->next;
        count++;
        if (count % 5 == 0) printf("\n"); // 5 numbers per row
    }
}

int main() {
    Node* head = NULL;
    srand(time(NULL));

    // Insert 100 random numbers between 0–999
    for (int i = 0; i < 100; i++) {
        insertEnd(&head, rand() % 1000);
    }

    printf("List before sorting:\n");
    printList(head);

    // Sort the linked list using bubble sort
    bubbleSort(head);

    printf("\n\nList after sorting:\n");
    printList(head);

    return 0;
}
