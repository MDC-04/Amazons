#ifndef __DISP_H__
#define __DISP_H__

#include "player.h"
void display_normal_board(struct graph_t *, unsigned int , unsigned int **, unsigned int *, unsigned int);

void display_donut_graph(struct graph_t *g, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS] ,  unsigned int *arrows, unsigned int num_arrows);

void display(struct graph_t *g, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS] ,  unsigned int *arrows, unsigned int num_arrows , char s);

#endif