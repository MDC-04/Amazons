#include "graph_ut.h"
#include <stdio.h>
#include "player.h"
#include <gsl/gsl_matrix.h>
#include <math.h>

int fill_line_before_square_donut(int i, int j ,int m, int q)
{   
    int val1 = m*(q - 1) + q;
    int val2 = val1 + q;
    if(i == val1- 1)
    {
        if(j == i - m -1)
            return 8 ;
        else if( j == i - m)
            return 1 ;
        else if( j == i - m + 1)
            return 2 ;
        else if ( j == i -1 )
            return 7 ;
        else if( j == i + 1)
            return 3;
        else if( j == i + m - 1 )
            return 6 ;
        else if ( j == i + m)
            return 5;
        else return 0 ;
    }
    else if( i == val1 )
    {
        if( j == i - m -1)
            return 8 ;
        else if( j == i - m)
            return 1 ;
        else if( j == i - m + 1)
            return 2;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + m - 1)
            return 6 ;
        else return 0 ;
    }
    else if( i < val2 -1 )
    {
        if( j == i - m - 1)
            return 8 ;
        else if( j == i - m)
            return 1 ;
        else if( j == i - m + 1)
            return 2 ;
        else if( j == i - 1)
            return 7;
        else if( j == i + 1)
            return 3 ;
        else return  0 ;
    }
    else if( i == val2 - 1)
    {
        if( j == i - m -1 )
            return 8 ;
        else if( j == i  -  m)
            return 1;
        else if( j == i - m + 1)
            return 2;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + 2*q + 1)
            return 4;
        else return 0 ;
    }
    else if( i == val2 )
    {
        if( j == i - m - 1)
            return 8 ;
        else if(  j == i - m)
            return 1 ;
        else if( j == i - m + 1)
            return 2 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + m)
            return 5 ;
        else if( j == i + m +1)
            return 4;
        else return 0 ;
    }
    else if( i > val2 && i < val2 + q - 1)
    {
        if( j == i - 1)
            return 7 ;
        else if( j == i + 1)
            return 3 ;
        else if( j ==  i - m)
            return 1 ;
        else if(  j == i - m - 1)
            return 8 ;
        else if( j == i - m + 1)
            return 2 ;
        else if(j == i + m - q)
            return 5 ;
        else if( j == i + m - q -1)
            return 6;
        else if( j == i + m - q + 1)
            return 4 ;
        else return 0 ;
    }
    else if( i == val2 + q - 1)
    {
        if( j == i -1 )
            return 7 ;
        else if ( j == i - m)
            return 1 ;  
        else if( j == i - m - 1)
            return 8 ;
        else if( j == i + m - q)
            return 5 ;
        else if( j == i + m - q - 1 )
            return 6 ;
        else return 0 ;
    }
    else return 0;
} 

int fill_line_after_square_donut( int i, int j, int m, int q)
{    
    int val1 = m * (m - q ) - q*q;
    if( i == val1)
    {
        if( j == val1 - (m - q))
            return 1 ;
        else if( j == val1 - (m - q ) +1)
            return 2;
        else if(j == i + 1)
            return 3 ;
        else if( j == i + m )
            return 5 ;
        else if( j == i + m + 1)
            return 4;
        else return 0 ;
    }
    else if( i < val1 + q - 1)
    {
        if( j == i - (m - q))
            return 1 ;
        else if ( j == i - (m - q) - 1)
            return 8 ;
        else if( j == i - (m -q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ;
    }
    else if( i == val1 + q - 1)
    {
        if( j == i - (m - q))
            return 1 ;
        else if ( j == i - (m - q) - 1)
            return 8 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ;   
    }
    else if( i == val1 + q )
    {
        
        if ( j == i - (m - q) - 1)
            return 8 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ; 
    }
    else if( i < val1 + 2*q -1 )
    {
        if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ; 
    }
    else if ( i == val1 + 2*q - 1)
    {
        if(j == i - m + 1)
            return 2;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ; 
    }
    else if( i == val1 + 2*q)
    {
        if( j == i - m)
            return 1 ;
        else if( j == i - m + 1)
            return 2;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7;
        else if(j == i + m )
            return 5 ;
        else if( j == i + m -1 )
            return 6 ;
        else if ( j == i + m + 1)
            return 4;
        else return 0 ; 
    }
    else return 0 ;
    

}

int fill_first_line_square_donut( int i, int j , int m , int q)
{
    if(i == m*q)
    {
        if(j == i + 1)
            return 3;
        else if( j == i - m )
            return 1 ;
        else if( j == i - m + 1)
            return 2;
        else if ( j == i + (m - q))
            return 5 ;
        else if( j == i + m - q + 1 )
            return 4 ;
        else return 0 ;
    }
    else if( i < m*q + q - 1)
    {
        if(j == i - m  )
            return 1 ;
        else if( j == i-m -1)
            return 8 ;
        else if( j == i - m + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;
    }
    else if( i == m*q + q - 1)
    {
        if(j == i - m  )
            return 1 ;
        else if( j == i-m -1)
            return 8 ;
        else if( j == i - m + 1)
            return 2 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else return 0 ;
    }
    else if( i == m*q + q )
    {
        if(j == i - (m - q)  )
            return 1 ;
        else if( j == i-(m-q) -1)
            return 8 ;
        else if( j == i - (m-q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;
    }
    else if( i < m*q + 2 * q - 1)
    {
        if(j == i - (m - q) )
            return 1 ;
        else if( j == i-(m - q)-1)
            return 8 ;
        else if( j == i - (m - q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;

    }
    else if( i == m*q + 2*q - 1)
    {
        if(j == i - (m -q) )
            return 1 ;
        else if( j == i-(m -q) -1)
            return 8 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else return 0 ;
    }
    else return 0 ;
}

int fill_last_line_square_donut( int i , int j , int m, int q)
{
    int val1 = m * (m - q ) - q*q - (m - q);
    if( i == val1)
    {
        if(j == i - (m -q) )
            return 1 ;
        else if( j == i - (m - q ) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + (m - q))
            return 5 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;
    }
    else if( i < val1 + q - 1)
    {
        if(j == i - (m - q)  )
            return 1 ;
        else if( j == i-(m-q) -1)
            return 8 ;
        else if( j == i - (m-q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;
    }
    else if( i == val1 + q - 1)
    {
        if(j == i - (m - q)  )
            return 1 ;
        else if( j == i-(m-q) -1)
            return 8 ;
        else if( j == i - 1)
            return 7 ;
        else if( j == i + (m -q))
            return 5 ;
        else if( j == i + (m - q) - 1)
            return 6 ;
        else if( j == i + (m - q) + 1)
            return 4;
        else return 0 ;
    }
    else if( i == val1 + q )
    {
        if(j == i - (m - q)  )
            return 1 ;
        else if( j == i - (m-q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + m )
            return 5 ;
        else if( j == i + m  - 1)
            return 6 ;
        else if( j == i + m + 1)
            return 4;
        else return 0 ;
        }
    else if( i < val1 + m - q - 1)
    {
        if(j == i - (m - q)  )
            return 1 ;
        else if( j == i - (m-q) + 1)
            return 2 ;
        else if( j == i + 1)
            return 3 ;
        else if( j == i + m )
            return 5 ;
        else if( j == i + m  - 1)
            return 6 ;
        else if( j == i + m + 1)
            return 4;
        else if( j == i- 1)
            return 7 ;
        else if( j == i - (m - q) -1 )
            return 8;
        else return 0 ;
    }
    else if( i == val1 + m - q - 1)
    {
         if(j == i - (m - q)  )
            return 1 ;
        else if( j == i + m )
            return 5 ;
        else if( j == i + m  - 1)
            return 6 ;
        else if( j == i- 1)
            return 7 ;
        else if( j == i - (m - q) -1 )
            return 8;
        else return 0 ;
    }
    else return 0 ;
}

int fill_lines_between_square_donut(int i, int j , int m, int q){
    
    for( int k = 1 ; k<= q-2 ; k++)
    { 
        int a = m*q + 2*k*q ;
        if( i == a)
        {
            if( j == a - (m - q))
                return 1 ;
            else if( j == a - (m - q) + 1)  
                return 2 ;
            else if( j == a + 1 ) 
                return 3 ;
            else if( j == a + (m - q))
                return 5 ;
            else if( j == a + (m-q) + 1)
                return 4 ;
            else return 0 ;
        }
    
        else if( i < a + q - 1)
        {
            if(j == i - (m - q)  )
                return 1 ;
            else if( j == i-(m-q) -1)
                return 8 ;
            else if( j == i - (m-q) + 1)
                return 2 ;
            else if( j == i + 1)
                return 3 ;
            else if( j == i - 1)
                return 7 ;
            else if( j == i + (m -q))
                return 5 ;
            else if( j == i + (m - q) - 1)
                return 6 ;
            else if( j == i + (m - q) + 1)
                return 4;
            else return 0 ;
        }
        else if( i == a + q - 1)
        {
            if(j == i - (m - q)  )
                return 1 ;
            else if( j == i-(m-q) -1)
                return 8 ;
            else if( j == i - 1)
                return 7 ;
            else if( j == i + (m -q))
                return 5 ;
            else if( j == i + (m - q) - 1)
                return 6 ;
            else return 0 ;
        }
        else if( i == a + q )
        {
            if(j == i - (m - q)  )
                return 1 ;
            else if( j == i - (m-q) + 1)
                return 2 ;
            else if( j == i + 1)
                return 3 ;
            else if( j == i + (m - q))
                return 5 ;
            else if( j == i + (m - q) + 1)
                return 4;
            else return 0 ;
            }
        else if( i < a + m - q - 1)
        {
            if(j == i - (m - q)  )
                return 1 ;
            else if( j == i - (m-q) + 1)
                return 2 ;
            else if( j == i + 1)
                return 3 ;
            else if( j == i + (m-q))
                return 5 ;
            else if( j == i + (m - q)  - 1)
                return 6 ;
            else if( j == i + (m -q) + 1)
                return 4;
            else if( j == i- 1)
                return 7 ;
            else if( j == i - (m - q) -1 )
                return 8;
            else return 0 ;
        }
        else if( i == a + m - q - 1)
        {
            if(j == i - (m - q)  )
                return 1 ;
            else if( j == i + m - q)
                return 5 ;
            else if( j == i + m - q  - 1)
                return 6 ;
            else if( j == i- 1)
                return 7 ;
            else if( j == i - (m - q) -1 )
                return 8;
            else return 0 ;
        }
    }
}

/* 
This function returns a donut graph.
*/
struct graph_t donut_graph(int table_width)
{
    struct graph_t graph ;
    int num_vertices = (8*table_width*table_width)/9 ;
    int quotient = table_width/3 ;
    graph.num_vertices = num_vertices ;
    graph.t = gsl_spmatrix_uint_alloc(num_vertices, num_vertices);
    for( int i = 0 ; i < table_width*(quotient - 1) + quotient - 1 ; i++)
    {
        for( int j = i  ; j < num_vertices ; j++){

             add_edges(i, j, graph.t, table_width);
              
        }
    }
    for( int i = table_width*(quotient - 1) + quotient - 1 ; i < table_width*quotient ; i++)
    {
        for( int j = i ; j < num_vertices; j++){
            add_edges_bis(i, j, graph.t, table_width, fill_line_before_square_donut);
            }
    }
    for ( int i = table_width*quotient ; i < table_width*quotient + 2*quotient  ; i++)
    {
        for( int j = i ; j < num_vertices  ; j++)
        {
            add_edges_bis(i, j, graph.t , table_width, fill_first_line_square_donut);
        }
    }
    for( int i = table_width*quotient + 2*quotient ; i < table_width * (table_width - quotient ) - quotient*quotient - (table_width - quotient)  ; i++ )
    {
        for( int j = i ; j < num_vertices ; j++)
            {
                add_edges_bis(i, j, graph.t, table_width, fill_lines_between_square_donut);
            }
    }
    for( int i = table_width * (table_width - quotient ) - quotient*quotient - (table_width - quotient) ; i < table_width*(table_width - quotient) - quotient*quotient ; i++)
    {
        for( int j = i ; j < num_vertices ; j++)
        {
            add_edges_bis( i, j, graph.t , table_width, fill_last_line_square_donut);
        }
    }
    for(int i = table_width*(table_width - quotient) - quotient*quotient ; i <= table_width*(table_width - quotient) - quotient*quotient + 2*quotient; i++)
    {
        for( int j = i ; j < num_vertices ; j++)
            add_edges_bis(i, j, graph.t , table_width, fill_line_after_square_donut);
    }
    for( int i = table_width*(table_width - quotient) - quotient*quotient+ 2*quotient + 1; i< num_vertices ; i++ )
    {
        for(int j = i ; j< num_vertices ; j++)
            add_edges(i, j , graph.t, table_width);
    }
    gsl_spmatrix_uint* csr = gsl_spmatrix_uint_compress(graph.t, GSL_SPMATRIX_CSR);
    gsl_spmatrix_uint_free(graph.t);
    graph.t = csr;
    return graph;
}


