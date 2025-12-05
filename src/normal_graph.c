#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include <gsl/gsl_matrix.h>
#include "graph_ut.h"
#include "dir.h"

/*
 * This function transforms a direction to the corresponding string.
*/
char* direction_to_string(int direction)
{
    if(!direction)
        return "NO_DIR";
    else if( direction == 1)
        return "N";
    else if( direction == 2)
        return "NE";
    else if( direction == 3)
        return "E";
    else if( direction == 4)
        return "SE";
    else if( direction == 5)
        return "S";
    else if( direction == 6)
        return "SW";
    else if( direction == 7)
        return "W" ;
    else if( direction == 8)
        return "NW";
}


          /*----------------------------------------------------------------*/

/*
 * This function returns the direction to go from i to j.
*/

int direction_from_i_to_j(int i , int j, int table_width)
{
    int a = i % table_width ;
    int c = i / table_width ;
    if(a == 0 && c == 0)
    {
        if(j == i+1)
            return 3 ;
        else if(j == i+table_width)
            return 5 ;
        else if(j == i+table_width+1)
            return 4 ;
        else 
            return 0;
    }
    else if(a == 0 && c == table_width - 1)
    {
        if(j == i - table_width)
            return 1 ;
        else if( j == i - table_width + 1)
            return 2;
        else if( j == i + 1)
            return 3 ;
        else return 0;
    }
    else if(a - table_width + 1 == 0 && c == 0)
    {
        if(j == i - 1 )
            return 7 ;
        else if(j == i + table_width - 1)
            return 6 ;
        else if( j == i + table_width)
            return 5 ;
        else return 0 ;
    }
    else if( a - table_width + 1 == 0 && c == table_width -1){
        if(j == i-1)
            return 7 ;
        else if( j == i - table_width)
            return 1;
        else if(j == i - table_width -1)
            return 8;
        else return 0 ;
    }
    else if( a - table_width +1 == 0){
        if(j == i - table_width -1 )
            return 8 ;
        else if( j == i- table_width)
            return 1;
        else if( j == i -1 )
            return 7 ;
        else if( j == i + table_width - 1)
            return  6 ;
        else if ( j == i + table_width)
            return 5 ;
        else return 0;
    }
    else if( a == 0)
    {
       if( j == i - table_width)
            return 1 ;
        else if( j == i - table_width+1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if ( j == i + table_width)
            return 5 ;
        else if( j == i + table_width +1)
            return 4 ;
        else return 0;
      
    }
    else if( c == 0)
    {
        if(j == i -1)
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + table_width - 1)
            return 6 ;
        else if(j == i + table_width )
            return 5 ;
        else if( j == i + table_width + 1)
            return 4;
        else return 0 ;
    }
    else if(c == table_width -1)
    {
        if(j == i - 1)
            return 7 ;
        else if( j == i+1)
            return 3 ;
        else if (j == i - table_width - 1)
            return 8 ;
        else if( j == i - table_width)
            return 1 ;
        else if( j == i - table_width + 1)
            return 2 ;
        else return 0;
    }
    else {
        if(j == i - table_width -1 )
            return 8 ;
        else if( j == i - table_width)
            return 1 ;
        else if( j == i - table_width + 1)
            return 2 ;
        else if( j == i -1 )
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + table_width -1 )
            return 6 ;
        else if( j == i + table_width)
            return 5 ;
        else if( j == i + table_width + 1)
            return 4 ;
        else return 0 ;
    }
    
}


         /*----------------------------------------------------------------*/

/*
 * This function gives the opposite direction of a given direction. 
 * EXAMPLE: get_opposite_direction(NORTH) == SOUTH
*/
int get_opposite_direction(int direction)
{
    if(!direction)
        return direction ;
    else if( direction <= 4)
        return direction + 4 ;
    return direction - 4 ;

}


         /*----------------------------------------------------------------*/
/*
 * This function is used to fill the adjacency matrix with the corresponding direction between two vertices .
 */

void add_edges(int i , int j ,gsl_spmatrix_uint *M, int table_width)
{
    int direction = direction_from_i_to_j( i,  j, table_width);
    if(i != j){
    gsl_spmatrix_uint_set(M, i, j, direction);
    gsl_spmatrix_uint_set(M, j ,i , get_opposite_direction(direction));}
    else{
        gsl_spmatrix_uint_set(M, i , i, 0);
    }
}

/*
* This function is used to fill the adjacency matrix with the corresponding direction between two vertices using a filling function.
* It is used to fill the donut graph .
*/
void add_edges_bis( int i , int j , gsl_spmatrix_uint *M, int table_width , int (*f)(int , int , int ,int))
{
    int quotient = table_width/3 ;
    int direction = f(i, j, table_width, quotient) ;
    if( i != j ){
        gsl_spmatrix_uint_set(M, i, j, direction);
        gsl_spmatrix_uint_set(M, j, i, get_opposite_direction(direction));
    }
    else gsl_spmatrix_uint_set(M, i , i ,0);
}

/*
* This function creates a normal graph.
*/
struct graph_t normal_graph( int table_width)
{
    struct graph_t graph ;
    int num_vertices = table_width*table_width ;
    graph.num_vertices = num_vertices ;
    graph.t = gsl_spmatrix_uint_alloc(num_vertices, num_vertices);
    for( int i = 0 ; i < num_vertices ; i++){
        for(int j = i ; j < num_vertices ; j++)
            add_edges(i,j,graph.t,table_width) ;
    }
    
    gsl_spmatrix_uint* csr = gsl_spmatrix_uint_compress(graph.t, GSL_SPMATRIX_CSR);
    gsl_spmatrix_uint_free(graph.t);
    graph.t = csr;
    return graph ;
}
