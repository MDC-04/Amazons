#include <stdio.h>
#include "player.h"
#include "move.h"
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include "graph_ut.h"
#include "heur.h"
#include <gsl/gsl_matrix.h>


char const* get_player_name(){
    return "ikghamdgh";
}

unsigned int pid ;
struct graph_t * g ;
unsigned int num_queens ;
unsigned int * q[NUM_PLAYERS] ;
unsigned int arrow_tab[300];

void initialize(unsigned int player_id, struct graph_t* graph, unsigned int nq, unsigned int* queens[NUM_PLAYERS])
{
  pid = player_id;
  g = graph;
  num_queens = nq;
  for (int i=0; i<NUM_PLAYERS; i++) 
    q[i] = queens[i];
}





void finalize()
{
  gsl_spmatrix_uint_free(g->t);
  for (int i=0; i<NUM_PLAYERS; i++)
    free(q[i]);
}

/*
 * This function returns the element at indexes (i,j) in the adjacency matrix using it compressed version.
*/
unsigned int get_element_in_csr1(unsigned int i, unsigned int j , gsl_spmatrix_uint  *t){
    for(unsigned int k = t->p[i]; k< t->p[i+1] ;k++){
        if(t->i[k] == j)
            return t->data[k];
    }
    return 0 ;
}
int direction_exist(int i, int j, gsl_spmatrix_uint *t){
    
    if(get_element_in_csr1(i,j,t) != 0)
        return 1 ;
    return 0 ;
}
void fill_arr_number(int *t, int a , int length){
    for(int i = 0 ; i < length ; i++){
        t[i] = a ;
    }
}
int in_tab(int index, int tab[], int length){
    
    for(int i = 1 ; i <= length ; i++)
    {
        if(tab[i] == index)
            return 1;
        
    }
    return 0;
}
/*
 * This function verifies if a queen is at a certain index.
*/
int in_queens(unsigned int  index, unsigned int num_queens ,  unsigned int *queens[NUM_PLAYERS]){

      for( unsigned int j =0 ; j < num_queens ; j++){
        if ( index == queens[0][j]){
          return 1 ;}
      }
      for( unsigned int j = 0 ; j < num_queens ; j++){
        if(index == queens[1][j])
          return 1;
      }
   
    return 0;
}
int player_to_attack(int player){
    if(!player)
        return 1;
    return 0;
}

/*
 * This function returns a score according to how many squares can a queen reach following the direction d/
*/
int mobility(int queen , int arrow_tab[], int num_queens, unsigned int *queens[NUM_PLAYERS] ,struct graph_t *g, int d){
    
    int num_vertices = g->num_vertices;
    int table_width = sqrt(num_vertices);
    int dir[8]= {-table_width,-table_width+1,1,table_width+1, table_width, table_width -1, -1, -table_width -1};
    int coeff = 5 ;
    int dummy_pos_ant = queen ;
    int dummy_pos = queen + dir[d-1] ;
   
    int score = 0;
    while(dummy_pos >= 0 && dummy_pos < num_vertices) 
    {
        
        if(in_tab(dummy_pos, arrow_tab, arrow_tab[0]) || !direction_exist(dummy_pos_ant, dummy_pos, g->t) || in_queens(dummy_pos, num_queens,  queens))
            return score ;
        else{
            dummy_pos_ant = dummy_pos ;
            dummy_pos = dummy_pos + dir[d - 1];
            score += coeff ;
            coeff += 2 ;
        }
    }
    return score ;
}

/*
 This function returns a score according to how many squares can a queen following all 8 directions.
*/
int mobility_score(int queen, int arrow_tab[], int num_queens, unsigned int *queens[NUM_PLAYERS], struct graph_t *g){

   int score = 0 ;
   for(int i = 1 ; i <= 8 ; i++){
      int a = mobility(queen, arrow_tab,num_queens, queens, g, i);

      score = score + a ;
   }
   return score ;
}



/*
 This function returns, if it exists, the position that can be reached following a certain direction given a certain amplitude(amplitude means how many squares it can move).
 Otherwise it returns -1 . 
 */
int get_valid_pos_direction_amplitude(int queen, int num_queens, int arrow_tab[], unsigned int *queens[NUM_PLAYERS],struct graph_t *g, int amplitude, int direction){
  
  int num_vertices = g->num_vertices ;
  int table_width = sqrt(num_vertices);
  int t[8]= {-table_width,-table_width+1,1,table_width+1, table_width, table_width -1, -1, -table_width -1};
  int add = t[direction-1];
  int pos = queen;
  int new_pos = queen + add;
  if(in_tab(new_pos, arrow_tab, arrow_tab[0])||in_queens(new_pos, num_queens, queens))
  {
    return -1;
  }
  int counter = 1;
  while(new_pos >=0 && new_pos < num_vertices && direction_exist(pos,new_pos,g->t) ){
    
    if(counter == amplitude)
        return new_pos ;
    pos += add ;
    new_pos += add ;
    if(in_tab(new_pos, arrow_tab, arrow_tab[0])||in_queens(new_pos, num_queens, queens)){
        return -1 ;
    }
    counter ++ ;
  }
  return -1 ;

}

/*
 This function returns the accessible position from a given queen following a certain amplitude.
*/
int * positions_available_amplitude(int queen, int num_queens, int arrow_tab[], unsigned int *queens[NUM_PLAYERS],struct graph_t *g, int amplitude, bool up)
{
  int num_vertices = g->num_vertices ;
  int table_width = sqrt(num_vertices);
  int *t  = malloc(sizeof(int)*table_width);
  fill_arr_number(t, -1, table_width);
  if(up){
    int counter = 0;
     int dir_up[8]={1,2,8,7,5,4,6,3} ;
     for(int i = 0 ; i < 8 ; i++){

    int a = get_valid_pos_direction_amplitude(queen, num_queens, arrow_tab, queens, g, amplitude, dir_up[i]);
   
    if(a != -1)
    {
    t[counter] = a ;
    counter++;
    }
  }
  
  return t;
  }
  else{
    int dir_down[8]={5,4,6,3,1,2,8,7};
    int counter = 0;
    for(int i=0 ; i < 8 ; i ++){
        int a = get_valid_pos_direction_amplitude(queen, num_queens, arrow_tab, queens, g, amplitude, dir_down[i]);
       
    if(a != -1)
    {
    t[counter] = a ;
    counter++;
    }
    }
    return t;
  }
}


/*
* This function takes into consideration the amplitude between two opposite pieces to generate a valid queen_dest by following an (amplitude/2) movement, and does the same thing 
* to generate an arrow_dest starting from the queen_dest this time.
*/
struct move_t attack_aux(int amplitude, int num_queens, int arrow_tab[], int queen, unsigned int *queens[NUM_PLAYERS], struct graph_t *g, bool up){

   int table_width = sqrt(g->num_vertices);
   int movement_amplitude =abs(amplitude/2) ;
    int *t ;
    int *k;
    for(int i = movement_amplitude ; i >=1; i--){
      t = positions_available_amplitude(queen, num_queens, arrow_tab, queens, g, i, up);
      if(t[0]!= -1){
        break ;

      }
      free(t);
    }
    int new_pos ;
    int arrow_pos ;
    int loop_break = 0;
    
     for(int i = 0 ; i < 8 && t[i]!=-1 ; i++) {
         for(int j =movement_amplitude ; j >=1 ; j--){
          k = positions_available_amplitude(t[i], num_queens, arrow_tab, queens, g ,j, up );
         if(k[0]!= -1)
      {
        new_pos = t[i];
        arrow_pos = k[0];
        loop_break = 1;

        break;
      }
      free(k);
      }
      if(loop_break )
        break;
    }
    free(k);
    free(t);
    
    struct move_t optimal_move = {queen, new_pos, arrow_pos};
    return optimal_move ;
}

/*
* This function takes into consideration the amplitude between two opposite pieces , to enable the current queen's player to escape from 
* the opposite player then throws an arrow in the previous queen position.
*/
struct move_t attack_aux_bis(int num_queens, int arrow_tab[], int queen, unsigned int *queens[NUM_PLAYERS], struct graph_t *g, bool up){

  int new_pos ;
  int arrow_pos;
  int table_width = sqrt(g->num_vertices);
  int *t;
   for(int i = table_width/2 ; i>=1 ; i--){
       t = positions_available_amplitude(queen, num_queens, arrow_tab, queens, g ,i,up);
       if(t[0]!=-1)
       {
        new_pos = t[0];
        break;
       }
       free(t);
      }

    arrow_pos = queen ;
    
    free(t);
    struct move_t optimal_move = {queen, new_pos, arrow_pos};
    return optimal_move ;
}


   

/*
* This function generates a move using the two previous functions.
*/
struct move_t attack_player(int player , int num_queens, unsigned int *queens[NUM_PLAYERS], int arrow_tab[], struct graph_t *g){
  int num_vertices = g->num_vertices ;
  int table_width = sqrt(num_vertices);
  int bestscore = -UINT_MAX;
  int queen ;
  for(int i= 0 ; i<num_queens ; i++){
    int score = mobility_score(queens[player][i], arrow_tab, num_queens, queens, g);
    if(score >= bestscore){
      bestscore = score ;
      queen = queens[player][i];
      
    }
  }
  if(bestscore <= 10){
    int new_pos =0 ;
    for(int i = 1 ; i <= 8 ; i++)
    {
      int a = get_valid_pos_direction_amplitude(queen, num_queens, arrow_tab, queens, g, 1, i);
      if(a!=-1)
      {
        new_pos = a ;
        break;
      }
    }
    struct move_t move = {queen, new_pos ,queen};

     return move ;
  }
    
  
  int pta = player_to_attack(player);
  int queenta;
  bestscore = UINT_MAX;
  for(int i = 0 ; i < num_queens ; i++){
    int score = mobility_score(queens[pta][i], arrow_tab, num_queens, queens, g);
    if(score <= bestscore && score != 0)
      bestscore = score ;
      queenta = queens[pta][i];

  }
  if(bestscore == UINT_MAX){
    queenta = queens[pta][rand()%num_queens];
  }
  //Movement part ;
  int c1 = queen/table_width ;
  int c2 = queenta/table_width;
  int amplitude = c1-c2 ;

  if(amplitude>1){
     return attack_aux(amplitude, num_queens, arrow_tab, queen, queens, g, true);

  }
  else if(amplitude < -1){
    
    return attack_aux(amplitude, num_queens, arrow_tab, queen, queens, g, false);

  }
  else {
    if(queenta <= num_vertices/2)
      return attack_aux_bis(num_queens, arrow_tab, queen, queens, g, false);

    else 
      return attack_aux_bis(num_queens, arrow_tab, queen, queens, g, true );
  }
  
}

void update (struct move_t move ,int player,  int num_queens, unsigned int *queens[NUM_PLAYERS], int arrow_tab[]){
   for(int i= 0 ; i < num_queens; i++){
    if(queens[player][i] == move.queen_src){
      queens[player][i] = move.queen_dst ;
    }
   }
   arrow_tab[arrow_tab[0] + 1] = move.arrow_dst ;
   arrow_tab[0]+=1 ;

}

struct move_t play(struct move_t move){
 
  if(move.arrow_dst == UINT_MAX && move.queen_dst == UINT_MAX && move.queen_src == UINT_MAX){
    arrow_tab[0] = 0 ;
    int table_width = sqrt(g->num_vertices);
    int c1 = q[pid][0]/table_width ;
    int c2 = q[player_to_attack(pid)][0]/table_width;
    int amplitude = c1 - c2 ;
    if((amplitude)> 1)
    {
       struct move_t move_1 = attack_aux(amplitude, num_queens, arrow_tab, q[pid][rand()%num_queens], q, g, true);
       update(move_1, pid, num_queens, q, arrow_tab);
       return move_1 ;
    }
    else if( amplitude < -1){
      struct move_t move_1  = attack_aux(amplitude, num_queens, arrow_tab, q[pid][rand()%num_queens], q, g, false);
      update(move_1, pid, num_queens, q, arrow_tab);
      return move_1;
    }
    
  }
  update(move , player_to_attack(pid), num_queens, q, arrow_tab  ) ;
  struct move_t move_1 = attack_player(pid, num_queens, q, arrow_tab, g) ;
  update(move_1, pid, num_queens, q, arrow_tab);
  return move_1;
}