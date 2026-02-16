#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_diameter(char* s) {
    double d1 = 0, d2 = 0;
    // Extract numbers from "10 m - 23 m" or "1.1 km - 2.5 km"
    if (strstr(s, "km")) {
        if (sscanf(s, "%lf km - %lf km", &d1, &d2) == 2) printf("%.3f", ((d1 + d2) / 2.0) * 1000.0);
        else printf("0.0");
    } else {
        if (sscanf(s, "%lf m - %lf m", &d1, &d2) == 2) printf("%.3f", (d1 + d2) / 2.0);
        else printf("0.0");
    }
}

int main() {
    char line[4096];
    if (!fgets(line, sizeof(line), stdin)) return 0; // Skip header

    while (fgets(line, sizeof(line), stdin)) {
        int col = 0, i = 0, b = 0;
        int in_q = 0;
        char buf[1024];

        for (i = 0; line[i] != '\0'; i++) {
            if (line[i] == '"') in_q = !in_q;
            else if (line[i] == ',' && !in_q) {
                buf[b] = '\0';
                if (col == 7) parse_diameter(buf);
                else printf("%s", buf);
                printf("\t");
                b = 0; col++;
            } else if (line[i] == '\n' || line[i] == '\r') {
                continue;
            } else {
                if (b < 1023) buf[b++] = line[i];
            }
        }
        buf[b] = '\0';
        printf("%s\n", buf);
    }
    return 0;
}