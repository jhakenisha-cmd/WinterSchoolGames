#include <stdio.h>

#define NUM_HEAPS 3

void print_heaps(int h[], int n) {
    printf("\n--- Heaps ---\n");
    for (int i = 0; i < n; i++) {
        printf("Heap %d (%2d): ", i + 1, h[i]);
        for (int j = 0; j < h[i]; j++) putchar('*');
        putchar('\n');
    }
}

int is_empty(const int h[], int n) {
    for (int i = 0; i < n; i++) {
        if (h[i] > 0) return 0;
    }
    return 1;
}

int nim_sum(const int h[], int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s ^= h[i];
    return s;
}

void human_turn(int h[], int n) {
    int idx = 0, take = 0;
    while (1) {
        printf("\nYour turn â pick heap (1-%d) and count: ", n);
        if (scanf("%d %d", &idx, &take) != 2) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Invalid input. Enter two numbers.\n");
            continue;
        }
        if (idx < 1 || idx > n || h[idx - 1] == 0) {
            printf("Choose a non-empty heap from 1 to %d.\n", n);
        } else if (take < 1 || take > h[idx - 1]) {
            printf("Remove between 1 and %d items from heap %d.\n", h[idx - 1], idx);
        } else {
            h[idx - 1] -= take;
            printf("You removed %d from heap %d.\n", take, idx);
            break;
        }
    }
}

void ai_turn(int h[], int n) {
    int s = nim_sum(h, n);
    if (s != 0) {
        for (int i = 0; i < n; i++) {
            int target = h[i] ^ s;
            if (target < h[i]) {
                int take = h[i] - target;
                h[i] = target;
                printf("\nAI removed %d from heap %d.\n", take, i + 1);
                return;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (h[i] > 0) {
            h[i] -= 1;
            printf("\nAI removed 1 from heap %d (stalling).\n", i + 1);
            return;
        }
    }
}

int main(void) {
    int heaps[NUM_HEAPS] = {3, 5, 7};
    int choice = 0;
    printf("Nim Game (take the last object to win)\n1. You go first\n2. AI goes first\nChoice: ");
    if (scanf("%d", &choice) != 2 && choice == 0) {
        scanf("%d", &choice);
    }
    int human_now = (choice == 2) ? 0 : 1;

    while (!is_empty(heaps, NUM_HEAPS)) {
        print_heaps(heaps, NUM_HEAPS);
        if (human_now) {
            human_turn(heaps, NUM_HEAPS);
        } else {
            ai_turn(heaps, NUM_HEAPS);
        }
        if (is_empty(heaps, NUM_HEAPS)) {
            printf("\n%s took the last item and wins!\n", human_now ? "You" : "AI");
            break;
        }
        human_now = !human_now;
    }
    return 0;
}
