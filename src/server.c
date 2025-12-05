#include <stdio.h>
#include <dlfcn.h>
#include <getopt.h>
#include <time.h>
#include <stdlib.h>
#include "graph.h"
#include "graph_ut.h"
#include "player.h"
#include "display.h"
#include "player_ut.h"
#include "move.h"
#include "stdbool.h"
#include <assert.h>

int next_player(int player_id){
    return 1 - player_id;
}

int isGameOver(unsigned int id, struct graph_t *graph, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int num_arrows, unsigned int *arrows) {
  for (unsigned int i = 0; i < num_queens; i++) {
    for (unsigned int j = 0; j < graph->num_vertices; j++) {
      if (get_element_in_csr(queens[id][i], j, graph) != 0) {
        if (!is_in_array(queens[1 - id], num_queens, j) && !is_in_array(queens[id], num_queens, j) && !is_in_array(arrows, num_arrows, j))
        {
             
            
              return 0;}
      }

    }
  }  
  return 1;
}

void update_server(struct move_t move, struct graph_t *board, int pid, unsigned int num_queens, int *queens[NUM_PLAYERS], unsigned int *num_arrows, int *arrows){
    for(int i = 0; i < num_queens; i++){
        if(queens[pid][i] == move.queen_src){
            queens[pid][i] = move.queen_dst;
            break;
        }
    }
    arrows[*num_arrows] = move.arrow_dst;
    *num_arrows = *num_arrows +1 ;
}

void initiliaze_queens(unsigned int table_width, struct graph_t *g , unsigned int num_queens,  unsigned int  *queens[NUM_PLAYERS], char c )
{
    
      
    //   unsigned int counter = 0;
      unsigned int num = (table_width-num_queens)/2;
      unsigned int i = 1;
      for(unsigned int counter = 0  ; counter  < num_queens ; counter+=1 ){
        queens[0][counter] = i;
        queens[1][counter] =  i + table_width*(table_width-1);

        i ++;
       
      };
    //   i = g->num_vertices -num ;
    //   for(unsigned int counter=0 ; counter < num_queens; counter+=1)
    //   {
    //     queens[1][counter] = i ;
    //     i--;
        
    //   }
    

}
struct graph_t generate_graph(char c, unsigned int table_width)
{
    if(c == 'c')
        return normal_graph(table_width);
    else if(c == 'd')
        return donut_graph(table_width);
}

int main(int argc, char **argv) {
    srand(10);
    int opt;
    unsigned int table_width = 9; // La largeur du plateau.
    char table_shape = 'c';		 // La forme de la grille.
    while ((opt = getopt(argc, argv, "m:t:")) != -1) {
        switch (opt) {
        case 'm':
            table_width = (unsigned int)atoi(optarg);
            break;
        case 't':
            if (optarg[0] == 'c') // Si la grille carrée est choisie.
            {
                table_shape = 'c';
                break;
            }
            if (optarg[0] == 'd') // Si la grille donut est choisie.
            {
                table_shape = 'd';
                break;
            }
            break;
        case '?':
            printf("unknown option: %c\n", opt);
            break;
	    default:
            printf("Argument not used by main, please use -m or -t.\n"); 
            abort();
        }
    }
    
    void *lib1 = dlopen("./install/client1.so", RTLD_LAZY); 
    void *lib2 = dlopen("./install/client2.so", RTLD_LAZY); 

    if (lib1 == NULL || lib2 == NULL ) { 
        printf("bibliothèque vide\n"); 
        exit(EXIT_FAILURE); 
    }


    //Get player name functions
    char const *(*get_name1)() = dlsym(lib1, "get_player_name");
    char const *(*get_name2)() = dlsym(lib2, "get_player_name");

    //Initialize player functions
    void (*initialize_player1)(unsigned int, struct graph_t*, unsigned int, unsigned int*) = dlsym(lib1, "initialize");
    void (*initialize_player2)(unsigned int, struct graph_t*, unsigned int, unsigned int*) = dlsym(lib2, "initialize");

    //Finalize player functions
    void (*finalize_player1)() = dlsym(lib1, "finalize");
    void (*finalize_player2)() = dlsym(lib2, "finalize");

    //Play functions
    struct move_t (*play_move1)(struct move_t) = dlsym(lib1, "play");
    struct move_t (*play_move2)(struct move_t) = dlsym(lib2, "play");

     struct graph_t board_server = generate_graph(table_shape, table_width);

    

    unsigned int num_arrows = 0 ;
    unsigned int arrows[300];
    unsigned int num_queens = 4 * ( (table_width / 10) + 1);
    unsigned int* queens1 = malloc(sizeof(unsigned int) * num_queens);
    unsigned int* queens2 = malloc(sizeof(unsigned int) * num_queens);
    unsigned int *queens[NUM_PLAYERS] = {queens1, queens2};
    initiliaze_queens(table_width, &board_server, num_queens, queens, table_shape );
    



    struct graph_t board_player1 = generate_graph(table_shape, table_width);
    struct graph_t board_player2 = generate_graph(table_shape, table_width);

    unsigned int *queens_player1[NUM_PLAYERS];
    unsigned int *queens_player2[NUM_PLAYERS];
    for (int player=0; player<NUM_PLAYERS; player++)
    {
      queens_player1[player] = malloc(num_queens*sizeof(unsigned int));
      queens_player2[player] = malloc(num_queens*sizeof(unsigned int));
      for (unsigned int i=0; i<num_queens; i++)
        {
          queens_player1[player][i] = queens[player][i];
          queens_player2[player][i] = queens[player][i];
        }
    }
    
    unsigned int player_id = 0;
    initialize_player1(player_id,&board_player1,num_queens,queens_player1);
    player_id = next_player(player_id);
    initialize_player2(player_id,&board_player2,num_queens,queens_player2);
    player_id = next_player(player_id);

    display(&board_server, num_queens, queens , arrows, num_arrows, table_shape);
    
    printf("Name 1: %s\n", get_name1());
    printf("Name 2: %s\n", get_name2());

    struct move_t previous_move = {UINT_MAX, UINT_MAX, UINT_MAX};
   
    int turns_count = 0;
    while(true){

         if (isGameOver(player_id, &board_server, num_queens, queens, num_arrows, arrows)) {
            
            display(&board_server, num_queens, queens, arrows, num_arrows, table_shape);
            printf("%s has won!!\n", player_id ? get_name1(): get_name2());
            break;
        }
        printf("\nRound number: %d\n",turns_count + 1);
        if(player_id == 0)
        {
            previous_move = play_move1(previous_move);
            
            
        }
        else if(player_id == 1)
        {previous_move = play_move2(previous_move);}

        
        
       
        printf("\nIs the move given by %s valid ? %d\n\n\n", 1-player_id? get_name1(): get_name2(), move_validity(previous_move, &board_server, num_queens, queens, num_arrows, arrows));

        if(!move_validity(previous_move, &board_server,  num_queens, queens, num_arrows, arrows )){

            display(&board_server, num_queens, queens, arrows, num_arrows, table_shape);
            
            printf("*************************************** \n");

            printf("THE INVALID MOVE IS {%d, %d, %d}", previous_move.queen_src, previous_move.queen_dst, previous_move.arrow_dst);

            printf("\n\n\n %s is a WINNER\n\n\n", player_id ? get_name1() : get_name2());
            printf("***************************************\n\n\n");
            break;
        }
        update_server(previous_move, &board_server, player_id, num_queens, queens, &num_arrows, arrows);
   



        printf("\n%s's queen at position %d moves to %d and shoots an arrow to %d.\n\n", 1-player_id ? get_name1(): get_name2(), previous_move.queen_src, previous_move.queen_dst, previous_move.arrow_dst);

       
        printf("-----------------------------------\n");

        turns_count ++;
        player_id = (player_id + 1) % NUM_PLAYERS;

    }


    finalize_player1();
    finalize_player2();

    free(queens[0]);
    free(queens[1]);
    gsl_spmatrix_uint_free(board_server.t);
    dlclose(lib1);
    dlclose(lib2);


    return 0;
}