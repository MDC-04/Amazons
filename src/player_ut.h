#ifndef __PLAYER_UT_H__
#define __PLAYER_UT_H__

#include <limits.h>
#include "dir.h"
#include "graph.h"
#include "player.h"

int is_in_array(unsigned int *table, unsigned int length, unsigned int element);

unsigned int get_element_in_csr(unsigned int i, unsigned int j, struct graph_t *g);

int are_joined_squares(struct graph_t *graph, unsigned int src, unsigned int dst, enum dir_t dir, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int num_arrows, unsigned int *arrows);

int move_is_valid(struct move_t move, struct graph_t *graph, unsigned int id, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], 
                  unsigned int num_arrows, unsigned int *arrows);

int movement_is_valid(struct graph_t *graph, unsigned int src, unsigned int dst, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], 
                      unsigned int num_arrows, unsigned int *arrows);

int is_in_array2(unsigned int *table, unsigned int length, unsigned int element);

int are_joined_squares2(struct graph_t *graph, unsigned int src, unsigned int dst, enum dir_t dir);

int move_is_valid2(struct move_t move, struct graph_t *graph, unsigned int id, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], 
                  unsigned int num_arrows, unsigned int *arrows);

unsigned int get_neighbor(unsigned int idx, enum dir_t d, unsigned int width);


#endif 