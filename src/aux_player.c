#include <stdio.h>
#include "player.h"
#include "dir.h"

/* 
 * This function checks whether a given `element` is present in a given 
 * `table` of `length` integers. It returns 1 if `element` is found in 
 * the table, and 0 otherwise.
 */
int is_in_array(unsigned int *table, unsigned int length, unsigned int element) {
  if (!length)
    return 0;
  for (unsigned int i = 0; i < length; i++) {
    if (table[i] == element)
      return 1; 
  }
  return 0;
}
unsigned int get_element_in_csr(unsigned int i, unsigned int j, struct graph_t *g) {
  for (unsigned int k = (unsigned int)g->t->p[i]; k < (unsigned int)g->t->p[i + 1]; k++) {
    if ((unsigned int)g->t->i[k] == j)
      return g->t->data[k]; 
  }
  return 0;
}

/* 
 * This function checks whether the finish postion is reachable from the start position in a given direction.
 * It returns 1 if it is the case , and 1 otherwise.  
 */
int move_validity_in_dir(unsigned int start, unsigned int finish, struct graph_t *graph, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int num_arrows, unsigned int *arrows, int direction){

  unsigned int  num_vertices = graph->num_vertices ;
  int table_width = sqrt(num_vertices);
  int dir[8]= {-table_width,-table_width+1,1,table_width+1, table_width, table_width -1, -1, -table_width -1};
  int add = dir[direction-1];
  unsigned int initial_pos = start ;
  unsigned int next_pos = initial_pos+add ;

  while(next_pos >= 0 && next_pos < num_vertices && get_element_in_csr(initial_pos, next_pos, graph)!= 0 )
    {
         
      if(is_in_array(queens[0], num_queens, next_pos) || is_in_array(queens[1], num_queens, next_pos) || is_in_array(arrows, num_arrows, next_pos))
	{
            
	  return 0 ;}
      if(next_pos == finish)
	{
	  return 1 ;
	}
        
      initial_pos+=add ;
      next_pos+=add;
    }
  return 0;

            
}
/*
 * This function checks if the finish position is reachable from the starting pos 
 * by looping over all directions.
 * When it finds that the link between the two positions can be done it returns 0,
 * and 1 otherwise
 */
int move_validity_bis(unsigned int start, unsigned int finish, struct graph_t *graph, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int num_arrows, unsigned int arrows[50])
{
  for(int i = 1 ; i<=8 ; i++ ){
    if(move_validity_in_dir(start , finish, graph, num_queens, queens, num_arrows, arrows, i ))
      return 1;
  }
  return 0 ;
}

/* 
 * This functions takes as an argument a struct move_t, it verifies whether the movement is possible.
 * It returns 1 if it is the case an 0 otherwise.
 */
int move_validity(struct move_t move,struct graph_t *graph, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int num_arrows, unsigned int arrows[50]){
  if(move_validity_bis(move.queen_src, move.queen_dst,graph, num_queens, queens, num_arrows, arrows ))
    {
    
      int *tab[NUM_PLAYERS];
      tab[0] = malloc(sizeof(int)*num_queens);
      tab[1] = malloc(sizeof(int)*num_queens);
      for(int i = 0 ; i < num_queens;  i++){
	for(int j = 0 ; j < NUM_PLAYERS ; j++){
	  if(queens[j][i] == move.queen_src)
	    {
	      tab[j][i] = move.queen_dst;
	    }
	  else 
	    {
	      tab[j][i] = queens[j][i];
	    }
	}
      }

      if(move_validity_bis(move.queen_dst, move.arrow_dst,graph, num_queens, tab, num_arrows, arrows ))
	{

	  free(tab[0]);
	  free(tab[1]);
	  return 1;
	}
      else 
	{
	  free(tab[0]);
	  free(tab[1]);
	  return 0 ;
	}

    
    }
  else return 0 ;
    
}
