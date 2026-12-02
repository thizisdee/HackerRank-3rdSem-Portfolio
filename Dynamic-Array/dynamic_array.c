#include <stdio.h>
#include <stdlib.h>

int* dynamicArray(int n, int queries_rows, int queries_columns,
                  int** queries, int* result_count) {
    int **seq = malloc(n * sizeof(int *));
    int *size = calloc(n, sizeof(int));
    int *capacity = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        capacity[i] = 2;
        seq[i] = malloc(capacity[i] * sizeof(int));
    }

    int lastAnswer = 0;
    int *result = malloc(queries_rows * sizeof(int));
    *result_count = 0;

    for (int i = 0; i < queries_rows; i++) {
        int type = queries[i][0];
        int x = queries[i][1];
        int y = queries[i][2];
        int idx = (x ^ lastAnswer) % n;

        if (type == 1) {
            if (size[idx] == capacity[idx]) {
                capacity[idx] *= 2;
                seq[idx] = realloc(seq[idx],
                                   capacity[idx] * sizeof(int));
            }
            seq[idx][size[idx]++] = y;
        } else {
            lastAnswer = seq[idx][y % size[idx]];
            result[(*result_count)++] = lastAnswer;
        }
    }

    for (int i = 0; i < n; i++)
        free(seq[i]);

    free(seq);
    free(size);
    free(capacity);

    return result;
}
