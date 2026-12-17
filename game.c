/* Core Mastermind logic, shared by the terminal and web versions.
   No library calls, so it compiles directly to WebAssembly. */
#include "game.h"

static int secret[MAX_SIZE], guess[MAX_SIZE];
static int size, max_tries, attempts, solved;
static unsigned state;

static int random_digit(void)     /* xorshift generator */
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return (int)(state % 8) + 1;
}

void new_game(int n, int tries, unsigned seed)
{
    size = (n >= 1 && n <= MAX_SIZE) ? n : 5;
    max_tries = tries;
    attempts = solved = 0;
    state = seed ? seed : 1;
    for (int i = 0; i < MAX_SIZE; i++) {
        guess[i] = 0;
        secret[i] = i < size ? random_digit() : 0;
    }
}

void set_digit(int i, int digit)
{
    if (i >= 0 && i < size)
        guess[i] = digit;
}

int check_guess(void)
{
    int used_secret[MAX_SIZE] = {0}, used_guess[MAX_SIZE] = {0};
    int p = 0, c = 0;

    if (solved || attempts >= max_tries)
        return -1;
    for (int i = 0; i < size; i++)
        if (guess[i] < 1 || guess[i] > 8)
            return -1;

    for (int i = 0; i < size; i++)
        if (secret[i] == guess[i]) {
            p++;
            used_secret[i] = used_guess[i] = 1;
        }

    for (int i = 0; i < size; i++) {
        if (used_guess[i])
            continue;
        for (int j = 0; j < size; j++)
            if (!used_secret[j] && secret[j] == guess[i]) {
                c++;
                used_secret[j] = 1;
                break;
            }
    }
    attempts++;
    solved = (p == size);
    return p * 10 + c;
}

int attempts_used(void) { return attempts; }
int secret_digit(int i) { return (i >= 0 && i < size) ? secret[i] : 0; }
int rank_of(int tries)  { return tries <= 5 ? 0 : tries <= 12 ? 1 : 2; }
