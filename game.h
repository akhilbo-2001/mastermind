#ifndef GAME_H
#define GAME_H

#define MAX_SIZE 6

void new_game(int size, int tries, unsigned seed);
void set_digit(int i, int digit);
int  check_guess(void);      /* returns P*10 + C, or -1 if invalid */
int  attempts_used(void);
int  secret_digit(int i);
int  rank_of(int tries);     /* 0 great, 1 good, 2 poor */

#endif
