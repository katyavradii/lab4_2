/*
 * Лабораторна робота №4 (частина 2)
 * Виконала: Врадій Катерина, група РБ-61
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 5
#define M 6
#define K 3
#define L 3
#define PIXEL_MAX 255

int read_int(const char *msg, int lo, int hi) {
    int v;
    do {
        printf("%s [%d..%d]: ", msg, lo, hi);
        scanf("%d", &v);
    } while (v < lo || v > hi);
    return v;
}

void fill_matrix(int y[N][M]) {
    int i, j, lo = 0, hi = PIXEL_MAX;
    int mode = read_int("Матриця (1 — випадкова, 2 — з клавіатури)", 1, 2);
    if (mode == 1) {
        lo = read_int("Нижня межа", 0, PIXEL_MAX);
        hi = read_int("Верхня межа", lo, PIXEL_MAX);
    }
    for (i = 0; i < N; i++)
        for (j = 0; j < M; j++)
            if (mode == 1) y[i][j] = lo + rand() % (hi - lo + 1);
            else { printf("Y[%d][%d]", i, j); y[i][j] = read_int("", 0, PIXEL_MAX); }
}

void print_matrix(int m[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) printf("%4d", m[i][j]);
        printf("\n");
    }
}

void fill_mask(int mask[K][L]) {
    int i, j, lo = 1, hi = 5;
    int mode = read_int("Маска (1 — випадкова, 2 — одиниці, 3 — з клавіатури)", 1, 3);
    if (mode == 1) {
        lo = read_int("Нижня межа", 1, 5);
        hi = read_int("Верхня межа", lo, 5);
    }
    for (i = 0; i < K; i++)
        for (j = 0; j < L; j++)
            if (mode == 1) mask[i][j] = lo + rand() % (hi - lo + 1);
            else if (mode == 2) mask[i][j] = 1;
            else { printf("A[%d][%d]", i, j); mask[i][j] = read_int("", 1, 3); }
}

void print_mask(int mask[K][L]) {
    int i, j;
    for (i = 0; i < K; i++) {
        for (j = 0; j < L; j++) printf("%4d", mask[i][j]);
        printf("\n");
    }
}

void weighted_filter(int y[N][M], int x[N][M], int mask[K][L]) {
    int i, j, k, l, r, c;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            int sum = 0, w = 0;
            for (k = 0; k < K; k++) {
                r = i + k - K / 2;
                if (r < 0 || r >= N) continue;
                for (l = 0; l < L; l++) {
                    c = j + l - L / 2;
                    if (c < 0 || c >= M) continue;
                    sum += y[r][c] * mask[k][l];
                    w += mask[k][l];
                }
            }
            x[i][j] = (sum + w / 2) / w;
        }
    }
}

void add_noise(int y[N][M], int pct, int mode) {
    int used[N][M] = {{0}}, k, r, c, count = (N * M * pct + 50) / 100;
    for (k = 0; k < count; k++) {
        do { r = rand() % N; c = rand() % M; } while (used[r][c]);
        used[r][c] = 1;
        if (mode == 1) y[r][c] = 0;
        else if (mode == 2) y[r][c] = PIXEL_MAX;
        else y[r][c] = rand() % (PIXEL_MAX + 1);
    }
}

void median_filter(int y[N][M]) {
    int res[N][M], i, j, r, c, a, b, tmp;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            int win[K * L], cnt = 0;
            for (r = i - K / 2; r <= i + K / 2; r++)
                for (c = j - L / 2; c <= j + L / 2; c++)
                    if (r >= 0 && r < N && c >= 0 && c < M) win[cnt++] = y[r][c];
            for (a = 0; a < cnt - 1; a++)
                for (b = 0; b < cnt - 1 - a; b++)
                    if (win[b] > win[b + 1]) { tmp = win[b]; win[b] = win[b + 1]; win[b + 1] = tmp; }
            res[i][j] = (win[(cnt - 1) / 2] + win[cnt / 2] + 1) / 2;
        }
    }
    for (i = 0; i < N; i++)
        for (j = 0; j < M; j++) y[i][j] = res[i][j];
}

int main(void) {
    int y[N][M], choice;
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned)time(NULL));
    fill_matrix(y);
    printf("Початкова матриця Y:\n");
    print_matrix(y);

    choice = read_int("Фільтр (1 — зважений, 2 — медіанний)", 1, 2);
    if (choice == 1) {
        int mask[K][L], x[N][M];
        fill_mask(mask);
        printf("Маска:\n");
        print_mask(mask);
        weighted_filter(y, x, mask);
        printf("Результат зваженої фільтрації X:\n");
        print_matrix(x);
    } else {
        int pct = read_int("Відсоток спотворених елементів", 0, 100);
        int mode = read_int("Завада (1 — нулі, 2 — 255, 3 — випадкові значення)", 1, 3);
        add_noise(y, pct, mode);
        printf("Матриця Y після внесення завади:\n");
        print_matrix(y);
        median_filter(y);
        printf("Результат медіанної фільтрації Y:\n");
        print_matrix(y);
    }
    return 0;
}
