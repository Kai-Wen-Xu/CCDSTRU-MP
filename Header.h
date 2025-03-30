#include <stdio.h>
#include <stdbool.h>

#define MAX_POSITIONS 16 // Max area from (A x A) where A = {1,2,3,4}

void initialize_system(int Uno[][2], int Dos[][2], int Tres[][2], bool* turn, bool* go);

int calculate_size(int Set[][2]);

int uno_union_tres(int Uno[][2], int Tres[][2], int Union[][2], int uno_size, int tres_size);

int UpdateF(int P[][2], int Uno[][2], int Tres[][2], int F[][2]);

int is_in_W(int Set[][2], int W[][4][2]);

int element_of_F(int pos[], int F[][2]);

int element_of_uno_union_tres(int Uno[][2], int Tres[][2], int pos[]);

void add_to_set(int Set[][2], int pos[]);

void subtract_from_set(int Set[][2], int pos[]);

void check_if_over(bool* over, int Uno[][2], int Tres[][2], int W[][4][2], int F_size);

void board(int Uno[][2], int Tres[][2]);