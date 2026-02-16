#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char *f_date = NULL;
    double min_dist = -1.0, max_dist = -1.0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-d") == 0) f_date = argv[++i];
        if (strcmp(argv[i], "-D") == 0) sscanf(argv[++i], "%lf:%lf", &min_dist, &max_dist);
    }

    char line[4096];
    while (fgets(line, sizeof(line), stdin)) {
        char temp[4096]; strcpy(temp, line);
        char *cols[9]; int c = 0;
        char *p = strtok(temp, "\t");
        while (p && c < 9) { cols[c++] = p; p = strtok(NULL, "\t"); }

        if (f_date && !strstr(cols[1], f_date)) continue;
        if (min_dist >= 0) {
            double d = atof(cols[2]);
            if (d < min_dist || d > max_dist) continue;
        }
        printf("%s", line);
    }
    return 0;
}