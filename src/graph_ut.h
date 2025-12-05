#ifndef graph_ut
#define graph_ut

#include <gsl/gsl_matrix.h>
#include "graph.h"


//Makes the 4 types of graphs :
//Code needs to be optimized abs(DIR1 - DIR1C) = 4 (WHEN WE FILL T[I][J] WE CAN DIRECTLY FILL T[J][I])
char* direction_to_string(int direction);

//Takes in parameter 2 positions, i and j, and returns the direction from the pos i to the pos j.
int direction_from_i_to_j(int i, int j , int table_width);

//Takes in parameter a direction and returns its opposite
int get_opposite_direction(int direction);


void add_edges(int i, int j, gsl_spmatrix_uint *M, int table_width);

void add_edges_bis(int i, int j, gsl_spmatrix_uint *M, int table_width, int (*f)(int , int ,int ,int ));

struct graph_t normal_graph(int table_width) ;


//donut graph
int fill_line_before_square_donut(int i, int j , int m , int q);

int fill_line_after_square_donut( int i, int j , int m, int q) ;

int fill_first_line_square_donut(int i, int j, int m , int q);

int fill_last_line_square_donut( int i, int j, int m, int q);

int fill_lines_between_square_donut(int i , int j, int m, int q);

struct graph_t donut_graph(int table_width);




#endif
