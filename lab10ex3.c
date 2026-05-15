/*
 * Maparea grilei (1 = obstacol, 0 = liber):
 *   Rand 0: S 1 0 0 0 0
 *   Rand 1: 0 0 0 0 0 0
 *   Rand 2: 0 1 0 1 0 0
 *   Rand 3: 0 1 0 0 1 0
 *   Rand 4: 0 0 0 0 0 E
 *
 * Algoritm A*:
 *   f(n) = g(n) + h(n)
 *     g(n) = costul real de la START la n
 *     h(n) = euristica - estimarea distantei de la n la END
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROWS 5
#define COLS 6

typedef struct
{
    int row, col;
    int g;
    int h;
    int f;
    int parentRow;
    int parentCol;
} Node;

int grid[ROWS][COLS] = {
    {0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 0},
    {0, 1, 0, 0, 1, 0},
    {0, 0, 0, 0, 0, 0}};

// valoare absoluta (pentru Manhattan)
int absVal(int x)
{
    return x < 0 ? -x : x;
}

// euristica - distanta Manhattan intre (r1,c1) si (r2,c2)
int heuristic(int r1, int c1, int r2, int c2)
{
    return absVal(r1 - r2) + absVal(c1 - c2);
}

bool isValid(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS && grid[r][c] == 0;
}

void aStar(int startR, int startC, int endR, int endC)
{
    bool closed[ROWS][COLS] = {false};

    // pentru fiecare celula retinem informatiile de A*
    Node nodes[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            nodes[i][j].row = i;
            nodes[i][j].col = j;
            nodes[i][j].g = INT_MAX;
            nodes[i][j].h = INT_MAX;
            nodes[i][j].f = INT_MAX;
            nodes[i][j].parentRow = -1;
            nodes[i][j].parentCol = -1;
        }
    }

    nodes[startR][startC].g = 0;
    nodes[startR][startC].h = heuristic(startR, startC, endR, endC);
    nodes[startR][startC].f = nodes[startR][startC].h;

    bool open[ROWS][COLS] = {false};
    open[startR][startC] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (true)
    {
        // gasim nodul din open cu cel mai mic f
        int minF = INT_MAX;
        int curR = -1, curC = -1;
        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                if (open[i][j] && nodes[i][j].f < minF)
                {
                    minF = nodes[i][j].f;
                    curR = i;
                    curC = j;
                }
            }
        }

        // daca open list e gol nu exista drum
        if (curR == -1)
        {
            printf("Nu exista drum spre destinatie!\n");
            return;
        }

        open[curR][curC] = false;
        closed[curR][curC] = true;

        if (curR == endR && curC == endC)
        {
            printf("Drum gasit! Cost total: %d\n", nodes[curR][curC].g);
            printf("Drum (de la sfarsit la start):\n");

            int r = endR, c = endC;
            int pathR[ROWS * COLS], pathC[ROWS * COLS];
            int len = 0;
            while (r != -1 && c != -1)
            {
                pathR[len] = r;
                pathC[len] = c;
                len++;
                int pr = nodes[r][c].parentRow;
                int pc = nodes[r][c].parentCol;
                r = pr;
                c = pc;
            }

            printf("Drum:\n");
            for (int i = len - 1; i >= 0; i--)
            {
                printf("(%d,%d)", pathR[i], pathC[i]);
                if (i > 0)
                    printf(" -> ");
            }
            printf("\n\n");

            printf("Grila cu drum (* = drum, # = obstacol, S = start, E = end):\n");
            for (int i = 0; i < ROWS; i++)
            {
                for (int j = 0; j < COLS; j++)
                {
                    bool inPath = false;
                    for (int k = 0; k < len; k++)
                    {
                        if (pathR[k] == i && pathC[k] == j)
                        {
                            inPath = true;
                            break;
                        }
                    }
                    if (i == startR && j == startC)
                        printf(" S ");
                    else if (i == endR && j == endC)
                        printf(" E ");
                    else if (grid[i][j] == 1)
                        printf(" # ");
                    else if (inPath)
                        printf(" * ");
                    else
                        printf(" . ");
                }
                printf("\n");
            }
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            int nr = curR + dr[i];
            int nc = curC + dc[i];

            if (!isValid(nr, nc) || closed[nr][nc])
                continue;

            int newG = nodes[curR][curC].g + 1;
            int newH = heuristic(nr, nc, endR, endC);
            int newF = newG + newH;

            if (newF < nodes[nr][nc].f)
            {
                nodes[nr][nc].g = newG;
                nodes[nr][nc].h = newH;
                nodes[nr][nc].f = newF;
                nodes[nr][nc].parentRow = curR;
                nodes[nr][nc].parentCol = curC;
                open[nr][nc] = true;
            }
        }
    }
}

int main()
{
    printf("Grila initiala (# = obstacol):\n");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (i == 0 && j == 0)
                printf(" S ");
            else if (i == 4 && j == 5)
                printf(" E ");
            else if (grid[i][j] == 1)
                printf(" # ");
            else
                printf(" . ");
        }
        printf("\n");
    }
    printf("\n");

    aStar(0, 0, 4, 5);
    return 0;
}
