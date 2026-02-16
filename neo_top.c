#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { double v; char row[1024]; } Entry;

void heapify(Entry h[], int n, int i) {
    int s = i, l = 2*i+1, r = 2*i+2;
    if (l < n && h[l].v < h[s].v) s = l;
    if (r < n && h[r].v < h[s].v) s = r;
    if (s != i) { Entry t = h[i]; h[i] = h[s]; h[s] = t; heapify(h, n, s); }
}

int main(int argc, char *argv[]) {
    int k = (argc > 1) ? atoi(argv[1]) : 10;
    int col = (argc > 2) ? atoi(argv[2]) : 4;
    Entry *h = malloc(k * sizeof(Entry));
    int size = 0;
    char line[4096];

    while (fgets(line, sizeof(line), stdin)) {
        char temp[4096]; strcpy(temp, line);
        char *p = temp;
        for (int i = 0; i < col; i++) { while (*p && *p != '\t') p++; if (*p) p++; }
        double val = atof(p);

        if (size < k) {
            h[size].v = val; strcpy(h[size].row, line);
            size++;
            if (size == k) for (int i = k/2-1; i >= 0; i--) heapify(h, k, i);
        } else if (val > h[0].v) {
            h[0].v = val; strcpy(h[0].row, line);
            heapify(h, k, 0);
        }
    }
    for (int i = 0; i < size; i++) printf("%s", h[i].row);
    free(h);
    return 0;
}