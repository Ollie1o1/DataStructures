#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAMES  32

struct node 
{
  char *name[2];        // name[0] = first, name[1] = last
  struct node *next[2];
};

struct array_of_lists {
  int array_no;
  struct node **array;
};

char *names[NAMES] = {
  "Cassian Andor",
  "Luthen Rael",
  "Syril Karn",
  "Mon Mothma",
  "Maarva Andor",
  "Dedra Meero",
  "Vel Sartha",
  "Karis Nemik",
  "Arvel Skeen",
  "Taramyn Barcona",
  "Cinta Kaz",
  "Kleya Marki",
  "Bix Caleen",
  "Brasso Andor",
  "Eedy Karn",
  "Linus Mosk",
  "Glup Shitto",
  "Perrin Fertha",
  "Leida Mothma",
  "Lio Partagaz",
  "Renlo Gorn",
  "Ruescott Melshi",
  "Lonni Jung",
  "Ulaf Hedstrom",
  "Ham Larti",
  "Kino Loy",
  "Davo Rhasiv",
  "Verlo Brasso",
  "Corv Taynor",
  "Xanwan Edsel",
  "Kimzi Ferbin",
  "Anto Kreegyr"
};

int cmp( const void *v0, const void *v1 )
{
  char *s0, *s1;

  s0 = (char *)v0;
  s1 = (char *)v1;

  return strcmp( s0, s1 );
}



void init_node( struct node *nd, const char *full ) 
{
  char *sp = strchr( full, ' ' );	// find space
  int flen = sp - full;			// firstname length
  nd->name[0] = strndup( full, flen );	// copy firstname; malloc hiding here
  if ( !nd->name[0] ) 
  { 
    perror( "strndup(first)" ); 
    exit( EXIT_FAILURE );
  }
  nd->name[1] = strdup( sp + 1 );	// copy lastname; malloc hiding here
  if ( !nd->name[1] ) 
  { 
    perror( "strdup(last)" ); 
    exit( EXIT_FAILURE );
  }

  nd->next[0] = NULL;
  nd->next[1] = NULL;
}

void print_node( struct node *nd )
{
  printf( "%p: %s %s\n", (void *)nd, nd->name[0], nd->name[1] );
  printf( "  +next[0] -> %p\n", (void *)(nd->next[0]) );
  printf( "  +next[1] -> %p\n", (void *)(nd->next[1]) );
  printf( "\n" );
}

/* Stable in-place merge of two sorted lists using next[thread].
 * Both *a and *b are consumed (set to NULL).
 * The merged head is written to *out.
 */
void merge_two_sorted_lists( 
                                    int thread,
                                    struct node **a,
                                    struct node **b,
                                    struct node **out ) {

  struct node **tail = out;	// where to attach next node

  while ( *a && *b ) 	  	// data in both lists
  {
    if ( cmp( (*a)->name[thread], (*b)->name[thread] ) <= 0 ) 
    // a is next
    {
      *tail = *a;
      *a = (*a)->next[thread];
    } 
    else 
    // b is next
    {
      *tail = *b;
      *b = (*b)->next[thread];
    }
    tail = &((*tail)->next[thread]);
  }

  *tail = *a ? *a : *b;	// figure out whether there are still nodes in a or b
			// attach remaining list to tail
  *a = NULL;
  *b = NULL;
}

void print_thread( struct node *nd, int thread )
{
  if (!nd)
    return;

  print_node( nd );
  print_thread( nd->next[thread], thread );
}

struct node *new_array_of_nodes( void )
{
  struct node *array;

  array = malloc( NAMES * sizeof( struct node ) );
  for ( int i = 0; i < NAMES; i++ ) 
  {
    init_node( &(array[i]), names[i] );	// attach one node to each list
  }
  return array;
}

void print_array_of_nodes( struct node *arr )
{
  for ( int i=0; i<NAMES; i++ )
  {
    print_node( &(arr[i]) );
  }
}

void free_array_of_nodes( struct node *array )
{
  for ( int i=0; i<NAMES; i++ )
  {
    free( array[i].name[0] );
    free( array[i].name[1] );
  }
  free( array );
}

struct array_of_lists *new_array_of_lists( int n )
{
  struct array_of_lists *aol = malloc( sizeof( struct array_of_lists ) );
  if ( !aol ) 
  { 
    perror( "malloc(array_of_lists)" ); 
    exit( EXIT_FAILURE ); 
  }

  aol->array_no = n;

  aol->array = malloc( n * sizeof( struct node * ) ); 
                   // allocate array of pointers
		   //
  if ( !aol->array ) 
  { 
    perror( "malloc(array_of_lists.array)" ); 
    exit( EXIT_FAILURE ); 
  }

  for (int i=0;i<n;i++)
  {
    aol->array[i] = NULL;	// make pointers point to nodes
  }

  return aol;
}

void add_nodes( struct array_of_lists *aol, struct node *nodes ) 
{
  for ( int i=0; i < NAMES; i++ )
  {
    aol->array[i] = &(nodes[i]);  // make list pointer i point to node i
  }
}


/* Merge N sorted lists (N power of two) into N/2 lists by pairwise 
 * in-place merge.
 * Returns a new array_of_lists and shallow-frees the input container.
 */
struct array_of_lists *merge( int thread, struct array_of_lists *in ) 
{
  int out_n = in->array_no / 2;	// new array of lists has half as many lists
				//
  struct array_of_lists *out = new_array_of_lists( out_n );

  for ( int i = 0, j = 0; j < out_n; i += 2, j++ ) {
    struct node *merged = NULL;
    merge_two_sorted_lists( thread,
	                    &in->array[i], 
			    &in->array[i + 1], 
			    &merged );
    out->array[j] = merged;
  }

  /* Nodes now belong to 'out'; drop the old container. */
  void free_array_of_lists( struct array_of_lists *aol ); // ugly
  free_array_of_lists( in );
  return out;
}


struct array_of_lists *merge_sort( int thread, struct array_of_lists *in )
{
  while ( in->array_no > 1 )
  {
    in = merge( thread, in );
  }

  return in;
}

struct node *list_head( struct array_of_lists *aol )
{
  return aol->array[0];
}

void free_array_of_lists( struct array_of_lists *aol ) {
  free( aol->array );
  free( aol );
}

int main( int argc, char **argv )
{
  struct node *nodes;
  struct node *by_first_name;
  struct node *by_last_name;

  struct array_of_lists *aol;

  nodes = new_array_of_nodes();

  aol = new_array_of_lists( NAMES );
  add_nodes( aol, nodes );
  aol = merge_sort( 0, aol );
  by_first_name = list_head( aol );
  free_array_of_lists( aol );

  aol = new_array_of_lists( NAMES );
  add_nodes( aol, nodes );
  aol = merge_sort( 1, aol );
  by_last_name = list_head( aol );
  free_array_of_lists( aol );

  printf( "Head of first names:  %p\n", (void *)by_first_name );
  printf( "Head of last names:  %p\n", (void *)by_last_name );
  printf( "\n" );

  print_array_of_nodes( nodes );

  printf( " ********************* \n" );
  printf( " By first name:\n" );
  print_thread( by_first_name, 0 );

  printf( " ********************* \n" );
  printf( " By last name:\n" );
  print_thread( by_last_name, 1 );


  free_array_of_nodes( nodes );
}
