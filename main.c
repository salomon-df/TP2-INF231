#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct DNode {
    int data;
    struct DNode* next;
    struct DNode* prev;
} DNode;

// Fonction pour afficher une liste simplement chainée
void printList(Node* head) {
    Node* temp = head;
    if (head != NULL) {
        do {
            printf("%d -> ", temp->data);
            temp = temp->next;
        } while (temp != head);
    }
    printf("(circular)\n");
}

// Fonction pour afficher une liste doublement chainée
void printListD(DNode* head) {
    DNode* temp = head;
    if (head != NULL) {
        do {
            printf("%d <-> ", temp->data);
            temp = temp->next;
        } while (temp != head);
    }
    printf("(circular)\n");
}

// Suppression de toutes les occurrences d'un élément
void deleteOccurrences(Node** head, int value) {
    Node* temp = *head;
    Node* prev = NULL;

    if (*head == NULL) return;

    do {
        if (temp->data == value) {
            if (prev == NULL) {
                Node* toDelete = *head;
                while (toDelete->next != *head) toDelete = toDelete->next;
                *head = temp->next;
                toDelete->next = *head;
                free(temp);
                temp = *head;
            } else {
                prev->next = temp->next;
                free(temp);
                temp = prev->next;
            }
        } else {
            prev = temp;
            temp = temp->next;
        }
    } while (temp != *head);
}

// Insertion d'un élément dans une liste simplement chainée triée
void insertSorted(Node** head, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;

    if (*head == NULL || (*head)->data >= value) {
        if (*head == NULL) {
            newNode->next = newNode; // Circular
        } else {
            Node* tail = *head;
            while (tail->next != *head) tail = tail->next;
            tail->next = newNode;
        }
        newNode->next = *head;
        *head = newNode;
        return;
    }

    Node* current = *head;
    while (current->next != *head && current->next->data < value) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

// Insertion d'un élément dans une liste doublement chainée triée
void insertSortedD(DNode** head, int value) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (*head == NULL || (*head)->data >= value) {
        if (*head == NULL) {
            newNode->next = newNode;
            newNode->prev = newNode; // Circular
        } else {
            DNode* tail = (*head)->prev;
            newNode->next = *head;
            newNode->prev = tail;
            tail->next = newNode;
            (*head)->prev = newNode;
        }
        *head = newNode;
        return;
    }

    DNode* current = *head;
    while (current->next != *head && current->next->data < value) {
        current = current->next;
    }
    newNode->next = current->next;
    newNode->prev = current;
    current->next = newNode;
    if (newNode->next != *head) {
        newNode->next->prev = newNode;
    }
}

// Insertion en tête dans une liste simplement chainée circulaire
void insertHead(Node** head, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = *head; // Circular link
    } else {
        Node* temp = *head;
        while (temp->next != *head) {
            temp = temp->next;
        }
        newNode->next = *head;
        temp->next = newNode;
        *head = newNode;
    }
}

// Insertion en queue dans une liste simplement chainée circulaire
void insertTail(Node** head, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = *head; // Circular link
    } else {
        Node* temp = *head;
        while (temp->next != *head) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = *head;
    }
}

// Insertion en tête dans une liste doublement chainée circulaire
void insertHeadD(DNode** head, int value) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    newNode->data = value;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode; // Circular link
    } else {
        DNode* tail = (*head)->prev;
        newNode->next = *head;
        newNode->prev = tail;
        tail->next = newNode;
        (*head)->prev = newNode;
        *head = newNode;
    }
}

// Insertion en queue dans une liste doublement chainée circulaire
void insertTailD(DNode** head, int value) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    newNode->data = value;

    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode; // Circular link
    } else {
        DNode* tail = (*head)->prev;
        newNode->next = *head;
        newNode->prev = tail;
        tail->next = newNode;
        (*head)->prev = newNode;
    }
}

int main() {
    Node* head = NULL;
    DNode* headD = NULL;

    // Exemple d'utilisation
    insertTail(&head, 3);
    insertTail(&head, 1);
    insertTail(&head, 4);
    insertHead(&head, 2);
    insertTail(&head, 7);
    printf("Liste simplement chainée : ");
    printList(head);

    deleteOccurrences(&head, 1);
    deleteOccurrences(&head, 7);
    deleteOccurrences(&head, 4);
    printf("Après suppression des occurrences de 1 : ");
    printList(head);

    insertSorted(&head, 0);
    printf("Après insertion triée (0) : ");
    printList(head);

    insertSortedD(&headD, 3);
    insertSortedD(&headD, 1);
    insertSortedD(&headD, 4);
    insertSortedD(&headD, 2);
    insertTail(&head, 7);
    printf("Liste doublement chainée triée : ");
    printListD(headD);

    insertHeadD(&headD, 0);
    printf("Après insertion en tête (0) : ");
    printListD(headD);

    insertTailD(&headD, 5);
    printf("Après insertion en queue (5) : ");
    printListD(headD);

    return 0;
}
 