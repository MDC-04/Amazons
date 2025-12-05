#include <stdio.h>
#include "player.h"
#include "graph.h"
#include "display.h"
#include "player_ut.h"

/* This function displays the normal board
 */
void display_normal_board(struct graph_t *g, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS], unsigned int *arrows, unsigned int num_arrows) {
    unsigned int board_size = g->num_vertices;
    unsigned int width = sqrt(board_size);
    for (unsigned int i = 0; i < board_size; i++) {
        if (is_in_array(queens[0], num_queens, i)) 
            printf(" ♕ ");
        else if (is_in_array(queens[1], num_queens, i)) {
            printf(" ♛ ");
        }
        else if (is_in_array(arrows, num_arrows, i)){
            printf(" ☒ ");
        } else { 
            printf(" ☐ ");
        }
        if (i % width == width - 1)
            printf("\n");
    }
    
}

/*This function display a donut_graph*/
void display_donut_graph(struct graph_t *g, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS] ,unsigned int *arrows, unsigned int num_arrows)
{
    int table_width = sqrt(g->num_vertices*9/8);
    int quotient = table_width/3 ;
    int line_counter = 0;
    int dummy_counter = 0 ;
    for ( int i = 0 ; i < table_width*quotient ; i++ )
    {
        if (is_in_array(queens[0], num_queens, i)) 
            printf(" ♕ ");
        else if (is_in_array(queens[1], num_queens, i)) {
            printf(" ♛ ");
        }
        else if (is_in_array(arrows, num_arrows, i)){
            printf(" ☒ ");
        } else { 
            printf(" ☐ ");
        }
        line_counter ++ ;
        if(i%table_width == table_width - 1)
            printf("\n");
    } 
    int counter = table_width * quotient ;
    line_counter = line_counter - 1 ;
    for( int i = table_width*quotient ; i< table_width*(table_width -  quotient) ; i++)
    {
        
        if( dummy_counter >= quotient && dummy_counter < 2*quotient)
        {
            printf("   ");
            line_counter ++ ;
            dummy_counter ++ ;
        }
        
        else {
            
            if (is_in_array(queens[0], num_queens, counter)) 
            printf(" ♕ ");
        else if (is_in_array(queens[1], num_queens, counter)) {
            printf(" ♛ ");
        }
        else if (is_in_array(arrows, num_arrows, counter)){
            printf(" ☒ ");
        } else { 
            printf(" ☐ ");
        }
            counter ++ ;
            line_counter ++ ;
            dummy_counter ++;
        }
        
        if( line_counter%table_width  == table_width - 1)
        {
            printf("\n");
        }
        if( dummy_counter == table_width )
        {
            dummy_counter = 0 ;
        }
    }
    
    for ( int i = table_width*(table_width - quotient) - quotient*quotient ; i < g->num_vertices ; i++)
    {
        if (is_in_array(queens[0], num_queens, i)) 
            printf(" ♕ ");
        else if (is_in_array(queens[1], num_queens, i)) {
            printf(" ♛ ");
        }
        else if (is_in_array(arrows, num_arrows, i)){
            printf(" ☒ ");
        } else { 
            printf(" ☐ ");
        }
        line_counter++ ;
        if(line_counter%table_width == table_width - 1)
            printf("\n");
    }
    printf("\n");
}

/*
 * This function takes as an argument a char that represents a graph type, then displays the corresponding graph.
 */

void display(struct graph_t *g, unsigned int num_queens, unsigned int *queens[NUM_PLAYERS] , unsigned int *arrows, unsigned int num_arrows, char s){
    
    if( s == 'd')
        display_donut_graph(g, num_queens, queens, arrows, num_arrows);

    else if( s == 'c')
        display_normal_board(g, num_queens, queens, arrows, num_arrows);
}