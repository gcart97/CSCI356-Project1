#include <stdio.h>
#include <stdlib.h>
#include <float.h>

int cmp(const void *a, const void *b) { return (*(double*)a > *(double*)b) - (*(double*)a < *(double*)b); }

int main(int argc, char *argv[]) {
    int target = (argc > 1) ? atoi(argv[1]) : 2;
    double sum = 0, min = DBL_MAX, max = -DBL_MAX, buf[5000];
    long count = 0;
    char line[4096];

    while (fgets(line, sizeof(line), stdin)) {
        char *p = line;
        for (int i = 0; i < target; i++) { while (*p && *p != '\t') p++; if (*p) p++; }
        double val = atof(p);
        sum += val;
        if (val < min) min = val;
        if (val > max) max = val;
        if (count < 5000) buf[count] = val;
        count++;
    }

    if (count == 0) return 1;
    qsort(buf, (count < 5000 ? count : 5000), sizeof(double), cmp);
    printf("Stats for Col %d:\n- Count: %ld\n- Min: %f\n- Max: %f\n- Avg: %f\n- Median(est): %f\n",
           target, count, min, max, sum/count, buf[(count < 5000 ? count : 5000)/2]);
    return 0;
}