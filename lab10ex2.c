/*Date:
 *   Capacitatea rucsacului: 15 kg
 *   Obiecte disponibile:
 *     - $4,  12 kg
 *     - $2,   2 kg
 *     - $2,   1 kg
 *     - $1,   1 kg
 *     - $10,  4 kg
 */

#include <stdio.h>
#include <stdlib.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int rucsac(int weights[], int values[], int n, int W)
{
    int **dp = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int *)calloc(W + 1, sizeof(int)); // calloc initializeaza cu 0
    }

    for (int i = 1; i <= n; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            if (weights[i - 1] <= w)
            {
                int notTake = dp[i - 1][w];
                int take = dp[i - 1][w - weights[i - 1]] + values[i - 1];
                dp[i][w] = max(notTake, take);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    int result = dp[n][W];

    printf("Obiecte alese (greutate, valoare):\n");
    int w = W;
    for (int i = n; i > 0 && w > 0; i--)
    {
        // daca dp[i][w] != dp[i-1][w] inseamna ca am inclus obiectul i-1
        if (dp[i][w] != dp[i - 1][w])
        {
            printf("  -> obiect %d: %d kg, $%d\n", i, weights[i - 1], values[i - 1]);
            w -= weights[i - 1];
        }
    }

    for (int i = 0; i <= n; i++)
    {
        free(dp[i]);
    }
    free(dp);

    return result;
}

int main()
{
    int weights[] = {12, 2, 1, 1, 4};
    int values[] = {4, 2, 2, 1, 10};
    int n = sizeof(weights) / sizeof(weights[0]);
    int W = 15;

    printf("Capacitate rucsac: %d kg\n", W);
    printf("Obiecte disponibile:\n");
    for (int i = 0; i < n; i++)
    {
        printf("  Obiect %d: %d kg, $%d\n", i + 1, weights[i], values[i]);
    }
    printf("\n");

    int maxValue = rucsac(weights, values, n, W);
    printf("\nValoarea maxima ce incape in rucsac: $%d\n", maxValue);

    return 0;
}
