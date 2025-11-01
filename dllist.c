//HW 2 DOubly Linked List 
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>

// Define node struct (matches Lab6 style)
struct node {
    int data;
    struct node *next;
    struct node *prev;
};

struct node *head = NULL; // Global head pointer, just like Lab6

// ---------- Insert at the beginning ----------
void insertAtBeginning(int data) {
    struct node *newNode = malloc(sizeof(struct node));
    if (!newNode) {
        perror("malloc");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = head;
    if (head != NULL) head->prev = newNode;
    head = newNode;
}

// ---------- Insert at the end ----------
void insertAtEnd(int data) {
    if (head == NULL) {
        insertAtBeginning(data);
        return;
    }
    struct node *newNode = malloc(sizeof(struct node));
    newNode->data = data;
    newNode->next = NULL;

    struct node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

// ---------- Insert after a given value ----------
void insertAfter(int data, int previous) {
    struct node *newNode = malloc(sizeof(struct node));
    newNode->data = data;
    struct node *current = head;

    while (current != NULL && current->data != previous)
        current = current->next;

    if (current != NULL) {
        newNode->next = current->next;
        newNode->prev = current;
        if (current->next != NULL)
            current->next->prev = newNode;
        current->next = newNode;
    } else {
        printf("Previous node %d not found.\n", previous);
        free(newNode);
    }
}

// ---------- Delete at head ----------
void deleteAtHead() {
    if (head == NULL) return;
    struct node *temp = head;
    head = head->next;
    if (head != NULL)
        head->prev = NULL;
    free(temp);
}

// ---------- Delete by value ----------
void deleteByValue(int data) {
    if (head == NULL) return;

    struct node *current = head;
    if (current->data == data) {
        deleteAtHead();
        return;
    }

    while (current != NULL && current->data != data)
        current = current->next;

    if (current == NULL) {
        printf("Node %d not found.\n", data);
        return;
    }

    if (current->next != NULL)
        current->next->prev = current->prev;
    if (current->prev != NULL)
        current->prev->next = current->next;

    free(current);
}

// ---------- Print list (forward + reverse) ----------
void printListForward() {
    printf("[forward] ");
    struct node *temp = head;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next) printf(" ");
        temp = temp->next;
    }
    printf("\n");
}

void printListReverse() {
    printf("[reverse] ");
    if (head == NULL) {
        printf("\n");
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->prev) printf(" ");
        temp = temp->prev;
    }
    printf("\n");
}

// ---------- Read integers from a file using open/read ----------
void buildListFromFile(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    char buffer[4096];
    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes < 0) {
        perror("read");
        close(fd);
        exit(1);
    }
    buffer[bytes] = '\0';
    close(fd);

    char *p = buffer;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;
        char *end;
        long val = strtol(p, &end, 10);
        if (p == end) {
            p++;
            continue;
        }
        insertAtEnd((int)val);
        p = end;
    }
}

// ---------- Main ----------
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }

    buildListFromFile(argv[1]);
    printListForward();

    int choice, val, prev;
    while (1) {
        printf("\nWhat else do you want? "
               "To insert a new node press 1, "
               "to insert a new node after a given node press 2, "
               "to delete a node press 3, "
               "to exit press 0.\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) {
            printf("Insert your node number: ");
            scanf("%d", &val);
            insertAtEnd(val);
            printListForward();
        } else if (choice == 2) {
            printf("Insert your new node number: ");
            scanf("%d", &val);
            printf("Insert the previous node number: ");
            scanf("%d", &prev);
            insertAfter(val, prev);
            printListForward();
        } else if (choice == 3) {
            printf("Insert the node number you want to delete: ");
            scanf("%d", &val);
            deleteByValue(val);
            printListForward();
        } else if (choice == 0) {
            printListForward();
            printListReverse();
            break;
        } else {
            printf("Invalid option.\n");
        }
    }

    return 0;
}
