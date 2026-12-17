/* Terminal version with statistics saved to stats.txt */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "game.h"

typedef struct { int played, won, best; } Stats;

static void load_stats(Stats s[3])
{
    FILE *f = fopen("stats.txt", "r");
    memset(s, 0, 3 * sizeof *s);
    if (!f)
        return;                      /* first run */
    for (int i = 0; i < 3; i++)
        if (fscanf(f, "%d %d %d", &s[i].played, &s[i].won, &s[i].best) != 3) {
            memset(s, 0, 3 * sizeof *s);
            break;
        }
    fclose(f);
}

static void save_stats(const Stats s[3])
{
    FILE *f = fopen("stats.txt", "w");
    if (!f) {
        perror("stats.txt");
        return;
    }
    for (int i = 0; i < 3; i++)
        fprintf(f, "%d %d %d\n", s[i].played, s[i].won, s[i].best);
    fclose(f);
}

int main(void)
{
    const int sizes[] = {4, 5, 6}, tries[] = {15, 15, 12};
    const char *rank[] = {"Congratulations!", "Correct!", "Disappointing!"};
    Stats stats[3];
    int level, won = 0;
    char input[100];

    printf("Level (1 easy, 2 normal, 3 hard): ");
    if (scanf("%d", &level) != 1 || level < 1 || level > 3)
        level = 2;
    level--;

    int size = sizes[level], max = tries[level];
    new_game(size, max, (unsigned)time(NULL));

    while (!won && attempts_used() < max) {
        printf("Enter %d digits (1-8): ", size);
        if (scanf("%99s", input) != 1)
            return 0;                /* end of input */
        int ok = (int)strlen(input) == size;
        for (int i = 0; ok && i < size; i++)
            set_digit(i, input[i] - '0');
        int result = ok ? check_guess() : -1;
        if (result < 0) {
            printf("Incorrect input!\n");
            continue;
        }
        printf("Result: %dP%dC\n\n", result / 10, result % 10);
        won = result / 10 == size;
    }

    load_stats(stats);
    stats[level].played++;
    if (won) {
        int n = attempts_used();
        stats[level].won++;
        if (!stats[level].best || n < stats[level].best)
            stats[level].best = n;
        printf("Solved in %d tries. %s\n", n, rank[rank_of(n)]);
    } else {
        printf("Out of tries. The code was ");
        for (int i = 0; i < size; i++)
            printf("%d", secret_digit(i));
        printf("\n");
    }
    save_stats(stats);
    printf("Played %d, won %d, best %d\n",
           stats[level].played, stats[level].won, stats[level].best);
    return 0;
}
