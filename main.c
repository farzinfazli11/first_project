#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

typedef struct Node Node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->data = value;
    node->next = NULL;
    return node;
}

int list_append(Node **head, Node **tail, int value) {
    Node *node = create_node(value);
    if (node == NULL) {
        return 0;
    }
    if (*head == NULL) {
        *head = node;
        *tail = node;
    } else {
        (*tail)->next = node;
        *tail = node;
    }
    return 1;
}

void free_list(Node *head) {
    Node *next;
    while (head != NULL) {
        next = head->next;
        free(head);
        head = next;
    }
}

void print_list(Node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int build_from_input(Node **head, int n) {
    Node *tail = NULL;
    int i, value;
    printf("Enter %d integers between 1 and 20 (separated by spaces): ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &value) != 1) {
            return 0;
        }
        if (value < 1 || value > 20) {
            return 0;
        }
        if (!list_append(head, &tail, value)) {
            return 0;
        }
    }
    return 1;
}

int build_random_list(Node **head, int n) {
    Node *tail = NULL;
    int i;
    for (i = 0; i < n; i++) {
        if (!list_append(head, &tail, 1 + rand() % 20)) {
            return 0;
        }
    }
    return 1;
}

void count_frequencies(Node *head, int freq[]) {
    int i;
    for (i = 0; i < 21; i++) {
        freq[i] = 0;
    }
    while (head != NULL) {
        freq[head->data]++;
        head = head->next;
    }
}

int remove_by_frequency(Node **head, int freq[], int k) {
    Node **p = head;
    Node *victim;
    int removed = 0;
    while (*p != NULL) {
        if (freq[(*p)->data] == k) {
            victim = *p;
            *p = victim->next;
            free(victim);
            removed++;
        } else {
            p = &(*p)->next;
        }
    }
    return removed;
}

int main(void) {
    int n, k, mode, seed;
    int freq[21];
    int removed;
    Node *head = NULL;

    printf("Select mode (0 = random list, 1 = test mode with manual input): ");
    if (scanf("%d", &mode) != 1 || (mode != 0 && mode != 1)) {
        printf("Error: invalid input\n");
        return 1;
    }

    if (mode == 0) {
        printf("Enter n (list size, 1 to 50): ");
    } else {
        printf("Enter n (list size, 1 to 150): ");
    }
    if (scanf("%d", &n) != 1) {
        printf("Error: invalid input\n");
        return 1;
    }

    printf("Enter k (exact frequency to remove, 1 to n): ");
    if (scanf("%d", &k) != 1) {
        printf("Error: invalid input\n");
        return 1;
    }

    if (mode == 0) {
        if (n < 1 || n > 50 || k < 1 || k > n) {
            printf("Error: invalid input\n");
            return 1;
        }
        printf("Enter SEED (any integer): ");
        if (scanf("%d", &seed) != 1) {
            printf("Error: invalid input\n");
            return 1;
        }
        srand((unsigned int)seed);
        if (!build_random_list(&head, n)) {
            printf("Error: memory allocation failed\n");
            free_list(head);
            return 1;
        }
    } else {
        if (n < 1 || n > 150 || k < 1 || k > n) {
            printf("Error: invalid input\n");
            return 1;
        }
        if (!build_from_input(&head, n)) {
            printf("Error: invalid input\n");
            free_list(head);
            return 1;
        }
    }

    printf("\n");
    print_list(head);

    count_frequencies(head, freq);
    removed = remove_by_frequency(&head, freq, k);

    print_list(head);
    printf("Removed: %d\n", removed);

    free_list(head);
    return 0;
}