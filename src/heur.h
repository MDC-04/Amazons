#ifndef gauss_h
#define gauss_h

#include <stdbool.h>
#include "player.h"


extern 

int direction_exist(int i, int j, gsl_spmatrix_uint *t);
unsigned int get_element_in_csr1(unsigned int i, unsigned int j , gsl_spmatrix_uint  *t);
int in_tab(int index, int tab[], int length);
int in_queens(unsigned int index, unsigned int num_queens ,  unsigned int *queens[NUM_PLAYERS]);
void fill_arr_number(int *t, int a, int length);
int mobility(int queen , int arrow_tab[], int num_queens, unsigned int *queens[NUM_PLAYERS] ,struct graph_t *g, int d);
int mobility_score(int queen, int arrow_tab[], int num_queens, unsigned int *queens[NUM_PLAYERS], struct graph_t *g);
int get_valid_pos_direction_amplitude(int queen, int num_queens, int arrow_tab[], unsigned int *queens[NUM_PLAYERS],struct graph_t *g, int amplitude, int direction);
int * positions_available_amplitude(int queen, int num_queens, int arrow_tab[], unsigned int *queens[NUM_PLAYERS],struct graph_t *g, int amplitude, bool up);
struct move_t attack_aux(int amplitude, int num_queens, int arrow_tab[], int queen, unsigned int *queens[NUM_PLAYERS], struct graph_t *g, bool up);
struct move_t attack_aux_bis(int num_queens, int arrow_tab[], int queen, unsigned int *queens[NUM_PLAYERS], struct graph_t *g, bool up);
struct move_t attack_player(int player , int num_queens, unsigned int *queens[NUM_PLAYERS], int arrow_tab[], struct graph_t *g);
void update (struct move_t move ,int player_to_attack,  int num_queens, unsigned int *queens[NUM_PLAYERS], int arrow_tab[]);






#endif 