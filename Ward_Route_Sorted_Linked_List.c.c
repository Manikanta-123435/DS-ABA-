/* Title: Ward Route Management Using Sorted Linked Lists, Merging and Reversal */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int distance;
    struct Node *next;
};

// Create a node
struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newNode->distance = value;
    newNode->next = NULL;

    return newNode;
}

// Insert values in sorted order
void insertSorted(struct Node **head, int value) {
    struct Node *newNode = createNode(value);

    if (*head == NULL || (*head)->distance >= value) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    struct Node *temp = *head;

    while (temp->next != NULL && temp->next->distance < value) {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Merge two sorted lists
struct Node* mergeLists(struct Node *a, struct Node *b) {
    struct Node dummy;
    struct Node *tail = &dummy;

    dummy.next = NULL;

    while (a != NULL && b != NULL) {
        if (a->distance <= b->distance) {
            tail->next = a;
            a = a->next;
        }
        else {
            tail->next = b;
            b = b->next;
        }

        tail = tail->next;
    }

    if (a != NULL)
        tail->next = a;
    else
        tail->next = b;

    return dummy.next;
}

// Reverse the list
struct Node* reverseList(struct Node *head) {
    struct Node *previous = NULL;
    struct Node *current = head;
    struct Node *nextNode = NULL;

    while (current != NULL) {
        nextNode = current->next;
        current->next = previous;
        previous = current;
        current = nextNode;
    }

    return previous;
}

// Display the list
void display(struct Node *head) {
    while (head != NULL) {
        printf("%d", head->distance);

        if (head->next != NULL)
            printf(" -> ");

        head = head->next;
    }

    printf(" -> NULL\n");
}

// Free allocated memory
void freeList(struct Node *head) {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    struct Node *wardA = NULL;
    struct Node *wardB = NULL;
    struct Node *merged = NULL;

    int n, m, value, i;

    printf("Enter number of stops in Ward A: ");
    scanf("%d", &n);

    printf("Enter distances for Ward A:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        insertSorted(&wardA, value);
    }

    printf("Enter number of stops in Ward B: ");
    scanf("%d", &m);

    printf("Enter distances for Ward B:\n");

    for (i = 0; i < m; i++) {
        scanf("%d", &value);
        insertSorted(&wardB, value);
    }

    printf("\nWard A route: ");
    display(wardA);

    printf("Ward B route: ");
    display(wardB);

    merged = mergeLists(wardA, wardB);

    wardA = wardB = NULL;

    printf("\nCombined sorted route: ");
    display(merged);

    merged = reverseList(merged);

    printf("Return trip route: ");
    display(merged);

    freeList(merged);

    return 0;
}
