#include <stdio.h> 
#include "graph.h"
#include "dir.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include "graph_ut.h"
#include "player.h"
#include "heur.h"
#include "display.h"


struct couple{ char* dir ; int d;};
void test_donut_graph()
{
    //First we will do a test for table_width equal to 9
    struct graph_t test_graph = donut_graph(9);
    int compteur = 0;
    
    //directions from 22
    struct couple t_22[5] = {{"NW", 12},{"N",13},{"NE",14},{"W",21},{"E",23}} ;
     for( int j = 0 ;  j< test_graph.num_vertices ; j++)
    {
        int retour = gsl_spmatrix_uint_get(test_graph.t, 22 , j);
        if(retour != 0 )
        {
            char *dir = direction_to_string(retour);
            assert(!strcmp(dir, t_22[compteur].dir) && (j == t_22[compteur].d));
            compteur ++;
        }
    } 
    compteur =0 ;
    //directions from 35 
    struct couple t_35[5] = {{"NW", 28},{"N",29},{"W",34},{"SW",40},{"S",41}};
     for( int j = 0 ;  j< test_graph.num_vertices ; j++)
    {
        
        int retour = gsl_spmatrix_uint_get(test_graph.t, 35, j);
        if(retour != 0 )
        {
            char *dir = direction_to_string(retour);
            assert(!strcmp(dir, t_35[compteur].dir) && (j == t_35[compteur].d));
            compteur ++;
        }
    } 
    compteur = 0;
    //directions from 36 
    struct couple t_36[5] = {{"N", 30}, {"NE", 31}, {"E", 37}, {"S", 42}, {"SE", 43}};
     for( int j = 0 ;  j< test_graph.num_vertices ; j++)
    {
        
        int retour = gsl_spmatrix_uint_get(test_graph.t, 36 , j);
        if(retour != 0 )
        {
            char *dir = direction_to_string(retour);
            assert(!strcmp(dir, t_36[compteur].dir) && (j == t_36[compteur].d));
            compteur ++;
        }
    } 
    compteur = 0;
    //directions from 51
    struct couple t_51[7] = {{"N",42}, {"NE", 43}, {"W", 50}, {"E", 52}, {"SW", 59}, {"S", 60}, {"SE",61}};
     for( int j = 0 ;  j< test_graph.num_vertices ; j++)
    {
        int retour = gsl_spmatrix_uint_get(test_graph.t, 51 , j);


        
        if(retour != 0 )
        {
            char *dir = direction_to_string(retour);
            assert(!strcmp(dir, t_51[compteur].dir) && (j == t_51[compteur].d));
            compteur ++;
        }
    } 
   
    gsl_spmatrix_uint_free(test_graph.t);
    printf("TEST FOR GRAPH DONUT EXECUTED SUCCESSFULLY\n");
}


void test_direction_exist()
{
    struct graph_t g = normal_graph(9);
    // gsl_spmatrix_uint *m = gsl_spmatrix_uint_compress(g.t, GSL_SPMATRIX_CSR);
    //direction from 0 to 1  : EAST 
    assert(3 == get_element_in_csr1(0,1,g.t));
    //direction from 11 to 20 : SOUTH ;
    assert(5 ==get_element_in_csr1(11, 20, g.t));
    //direction from 6 to 5 : WEST 
    assert(7 == get_element_in_csr1(6,5 , g.t));
    //direction from 19 to  10 : NORTH 
    assert(1 == get_element_in_csr1(19, 10, g.t));
    assert(direction_exist(0,1, g.t));
    assert(direction_exist(11,20,g.t));
    assert(direction_exist(6,5,g.t));
    assert(direction_exist(19, 10,g.t));
    gsl_spmatrix_uint_free(g.t);
    printf("TEST PASSED FOR FUNCTION : direction_exist");
    printf("\n");
}

void test_fill_arr_number(){
    int tab[98] ;
    tab[0] = 5 ;
    fill_arr_number(tab, -1, 0);
    assert(tab[0] == 5);
    fill_arr_number(tab, -1, 5);
    for(int i = 0 ; i < 5; i++){
        assert(-1 == tab[i]);
    }
    printf("TEST PASSED FOR FUNCTION : fill_arr_number");
    printf("\n");
    
    
}
void test_in_tab(){
    int tab[10];
    for (unsigned int i = 0; i < 10; i++) {
        tab[i] = 0;
    }
    tab[0] = 10;
    tab[5] = 9 ;
    // assert(!in_tab(9, tab, 0));
    assert(in_tab(9, tab, 10));
    printf("TEST PASSED FOR FUNCTION : in_tab");
    printf("\n");

}
void test_in_queens(){
    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    for(int i = 0 ; i<4 ; i++){
        p[i] = 5;
        q[i] = 10;
    }
    tab[0] = p ;
    tab[1] = q ;
    assert(in_queens(5, 4, tab));
    assert(!in_queens(25, 4, tab));
    free(p);
    free(q);
    printf("TEST PASSED FOR FUNCTION : in_queens");
    printf("\n");
    
}
void test_player_to_attack(){
    assert(1 == player_to_attack(0));
    assert(0 == player_to_attack(1));
    printf("TEST PASSED FOR FUNCTION : player_to_attack");
    printf("\n");
}
void test_mobility(){

    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    q[0] = 2;
    q[1] = 4;
    q[2] = 6;
    q[3] = 8;
    p[0] = 70;
    p[1] = 72;
    p[2] = 74;
    p[3] = 78;
    tab[0] = p ;
    tab[1] = q ;
    int arrow_tab[10];
    arrow_tab[0] =0 ;
    struct graph_t g = normal_graph(9);

    assert(77 == mobility(6, arrow_tab, 4, tab, &g, 5));
    assert(0 == mobility(80, arrow_tab, 4, tab, &g, 5));
    free(p);
    free(q);
    gsl_spmatrix_uint_free(g.t);
    printf("TEST PASSED FOR FUNCTION : mobility/mobility_score");
    printf("\n");
}
void test_get_valid_pos_direction_amplitude(){
    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    q[0] = 2;
    q[1] = 4;
    q[2] = 6;
    q[3] = 8;
    p[0] = 70;
    p[1] = 72;
    p[2] = 74;
    p[3] = 78;
    tab[0] = p ;
    tab[1] = q ;
    int arrow_tab[10];
    arrow_tab[0] =0 ;
    struct graph_t g = normal_graph(9);

    assert(76 == get_valid_pos_direction_amplitude(4, 4, arrow_tab, tab, &g, 8, 5));
    assert (45 == get_valid_pos_direction_amplitude(0, 4, arrow_tab, tab, &g, 5, 5));
    assert( -1 == get_valid_pos_direction_amplitude(10, 4, arrow_tab, tab, &g, 8, 5));
    free(q);
    free(p);
    gsl_spmatrix_uint_free(g.t);
    printf("TEST PASSED FOR FUNCTION : get_valid_pos_direcrtion_amplitude");    
    printf("\n");

}

void test_positions_available_amplitude(){
    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    q[0] = 2;
    q[1] = 4;
    q[2] = 6;
    q[3] = 8;
    p[0] = 70;
    p[1] = 72;
    p[2] = 74;
    p[3] = 78;    
    tab[0] = p ;
    tab[1] = q ;
    int arrow_tab[10];
    arrow_tab[0] =0 ;
    struct graph_t g = normal_graph(9);
    int *t = positions_available_amplitude(40, 4, arrow_tab, tab, &g, 2, false);
    assert( 58 == t[0]);
    assert(60 == t[1]);
    assert(56 == t[2]);
    assert(42 == t[3]);
    free(t);
    free(p);
    free(q);
    gsl_spmatrix_uint_free(g.t);
    printf("TEST PASSED FOR FUNCTION : positions_available_amplitude");
    printf("\n");
    
}

void test_move()
{
    printf("\nDEBUGGING MOVE FUNCTION\n");
    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    q[0] = 2;
    q[1] = 4;
    q[2] = 6;
    q[3] = 8;
    p[0] = 70;
    p[1] = 72;
    p[2] = 74;
    p[3] = 78;
    tab[0] = p ;
    tab[1] = q ;
    int arrow_tab[10];
    arrow_tab[0] =0 ;
    struct graph_t g = normal_graph(9);

    struct move_t move = attack_aux(2, 4, arrow_tab, 1, tab, &g, false);
    printf("Move given by move : {%d,%d,%d} \n", move.queen_src, move.queen_dst, move.arrow_dst);
 
    struct move_t move_bis = attack_aux_bis(4, arrow_tab, 1, tab, &g, false);
    printf("Move given by move_bis : {%d,%d,%d} \n", move_bis.queen_src, move_bis.queen_dst, move_bis.arrow_dst);

    free(p);
    free(q);
    gsl_spmatrix_uint_free(g.t);

    printf("FINISHED TEST FOR MOVE FUNTION\n\n");
}

void test_update(){
    unsigned int *tab[NUM_PLAYERS] ;
    unsigned int *p = malloc(sizeof(int)*4);
    unsigned int *q = malloc(sizeof(int)*4);
    for(int i = 0 ; i<4 ; i++){
        p[i] = 1;
        q[i] = 3;
    }
    tab[0] = p ;
    tab[1] = q ;
    int arrow_tab[10];
    arrow_tab[0] =0 ;
    struct move_t move = {1, 10, 24};
    update(move, 0, 4, tab, arrow_tab);
    assert(arrow_tab[0] == 1);
    assert(arrow_tab[1]== 24);
    assert(tab[0][1] = 10);
    free(p);
    free(q);
    printf("TEST PASSED FOR FUNCTION : update \n\n");
}

int main()
{
    test_donut_graph();
    test_direction_exist();
    test_fill_arr_number();
    test_in_tab();
    test_in_queens();
    test_player_to_attack();
    test_mobility();
    test_get_valid_pos_direction_amplitude();
    test_positions_available_amplitude();
    test_move();
    test_update();
    return 0 ;
}
