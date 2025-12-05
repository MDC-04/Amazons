#include <stdio.h>
#include "player.h"
#include "display.h"
#include "player_ut.h"

#ifndef ARROWS_MAX
#define ARROWS_MAX 300
#endif

char const* get_player_name() {
    return "Mellouli";
}

unsigned int pid2; //The id of the player
struct graph_t* g2; //The graph 
unsigned int nq2; //The number of queens
unsigned int* q2[NUM_PLAYERS]; //An array of arrays that contains the positions of the queens of each player7

// Defining an array to store arrows' positions
unsigned int arrows[ARROWS_MAX];
unsigned int num_arrows = 0;


void initialize(unsigned int player_id, struct graph_t* graph, unsigned int num_queens, unsigned int* queens[NUM_PLAYERS])
{
  pid2 = player_id;
  g2 = graph;
  nq2 = num_queens;
  for (unsigned int i=0; i<NUM_PLAYERS; i++) 
    q2[i] = queens[i];
}







void update2(struct move_t move){
  for(int i = 0 ; i < NUM_PLAYERS ; i++){
    for(int j = 0; j < nq2 ; j++){
      if(q2[i][j] == move.queen_src)
        {
          q2[i][j] = move.queen_dst;
          break;
        }

  }
  }
  arrows[num_arrows] = move.arrow_dst;
  num_arrows++;
}

int queen_free(unsigned int queen)
{
    unsigned int num_vertices = g2->num_vertices ;
    unsigned int table_width = sqrt(num_vertices);
    int dir[8]= {-table_width,-table_width+1,1,table_width+1, table_width, table_width -1, -1, -table_width -1};
   
    for(int i = 0 ; i < nq2 ; i++)
    {
      queen = q2[pid2][i];
      int a = 0 ;
      unsigned int new_pos ;
      for(int j = 1 ; j <=8 ; j++){
        new_pos = queen + dir[j-1];
        if(!is_in_array(q2[0], nq2,new_pos ) && !is_in_array(q2[1], nq2, new_pos) && !is_in_array(arrows, num_arrows, new_pos )&& get_element_in_csr(queen, new_pos, g2)!=0)
        {
          return 1;
          
        }

      }
      

    }
    return 0 ;
}
/*
 * This function returns a random move using the "move_validity" function in the file aux_player.c 
*/
struct move_t search(){

    
    unsigned int queen ;
    unsigned int num_vertices = g2->num_vertices ;
    unsigned int table_width = sqrt(num_vertices);
    for(int i = 0 ; i < nq2 ;i++){
      queen = q2[pid2][i];
      if(queen_free(queen))
      {
        break ;
      }
    }
    unsigned int new_queen =rand()%num_vertices;
    unsigned int arrow_dst = rand()%num_vertices ;
    struct move_t new_move ;
    new_move.arrow_dst = arrow_dst ;
    new_move.queen_dst = new_queen ;
    new_move.queen_src = queen;
    int count =0 ;
    while(!move_validity(new_move, g2, nq2, q2, num_arrows, arrows) && count <=5000) {
      new_move.queen_dst = rand()%num_vertices;
      new_move.arrow_dst = rand()%num_vertices;
      count ++ ;
      
    }

    return new_move;
}



struct move_t play(struct move_t previous_move){
  if (previous_move.arrow_dst == UINT_MAX && previous_move.queen_dst == UINT_MAX && previous_move.queen_src == UINT_MAX){

    struct move_t move = search();
    update2(move);
    return move;
  }
  else{
    update2(previous_move);
    struct move_t m = search();
    if(!move_validity(m ,g2, nq2, q2, num_arrows, arrows))
    {
      unsigned int num_vertices = g2->num_vertices ;
      unsigned int table_width = sqrt(num_vertices);
      int dir[8]= {-table_width,-table_width+1,1,table_width+1, table_width, table_width -1, -1, -table_width -1};
   
      update2(previous_move);
      for(int i = 0 ; i<nq2 ; i++){
      int pos = q2[pid2][i];
      for(int j = 1 ; j <= 8 ; j++)
      {
        int new_pos = pos + dir[j-1]; 
        if(!is_in_array(q2[0], nq2,new_pos ) && !is_in_array(q2[1], nq2, new_pos) && !is_in_array(arrows, num_arrows, new_pos )&& get_element_in_csr(pos, new_pos, g2)!=0)
        {
          struct move_t move = {pos, new_pos, pos};
          update2(move);
          return move;
        }
      }
    }
    }
    
    else{
      update2(m);
      return m;
    
    }
}
  }

 
  
  


void finalize() {
  gsl_spmatrix_uint_free(g2->t);
  for (int i=0; i<NUM_PLAYERS; i++)
    free(q2[i]);
}
  
