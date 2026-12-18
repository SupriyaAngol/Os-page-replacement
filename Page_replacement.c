#include <stdio.h>

#define MAX 50
#define MAXF 10

int main(void) {
    int pages[MAX], frame[MAXF], last[MAXF];
    int n, f, i, j, pos, hit, fault, found;

    printf("Enter number of pages (1-50): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of pages.\n");
        return 1;
    }

    printf("Enter reference string: ");
    for (i = 0; i < n; i++) {
        if (scanf("%d", &pages[i]) != 1 || pages[i] < 0) {
            printf("Invalid page number.\n");
            return 1;
        }
    }

    printf("Enter number of frames (1-10): ");
    if (scanf("%d", &f) != 1 || f < 1 || f > MAXF) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    /* FIFO page replacement */
    hit = fault = pos = 0;

    for (i = 0; i < f; i++)
        frame[i] = -1;

    printf("\n--- FIFO ---\n");

    for (i = 0; i < n; i++) {
        found = 0;

        for (j = 0; j < f; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        if (found) {
            hit++;
            printf("%d : Hit\n", pages[i]);
        }
        else {
            fault++;
            frame[pos] = pages[i];
            pos = (pos + 1) % f;
            printf("%d : Fault\n", pages[i]);
        }
    }

    printf("FIFO Hits = %d\n", hit);
    printf("FIFO Faults = %d\n", fault);

    /* LRU page replacement */
    hit = fault = 0;

    for (i = 0; i < f; i++) {
        frame[i] = -1;
        last[i] = -1;
    }

    printf("\n--- LRU ---\n");

    for (i = 0; i < n; i++) {
        found = 0;

        for (j = 0; j < f; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                last[j] = i;
                break;
            }
        }

        if (found) {
            hit++;
            printf("%d : Hit\n", pages[i]);
        }
        else {
            fault++;
            pos = -1;

            for (j = 0; j < f; j++) {
                if (frame[j] == -1) {
                    pos = j;
                    break;
                }

                if (pos == -1 || last[j] < last[pos])
                    pos = j;
            }

            frame[pos] = pages[i];
            last[pos] = i;

            printf("%d : Fault\n", pages[i]);
        }
    }

    printf("LRU Hits = %d\n", hit);
    printf("LRU Faults = %d\n", fault);

    return 0;
}
