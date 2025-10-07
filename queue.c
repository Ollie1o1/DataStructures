#include <stdio.h>
#include <stdlib.h>

struct node 
{
  char *name;
  struct node *next;
};

struct queue
{
  struct node *head;
  struct node **last;
};

struct node *new_node( char *name )
{
  struct node *node;

  node = malloc( sizeof( struct node ) );
  if (!node)
  {
    perror( "malloc failed.\n" );
    exit( -1 );
  }

  node->name = name;
  node->next = NULL;

  return node;
}

void free_node( struct node *node )
{
  free( node );
}

struct queue *new_queue( void )
{
  struct queue *q;

  q = malloc( sizeof( struct queue ) );
  if (!q)
  {
    perror( "malloc failed.\n" );
    exit( -1 ); 
  }

  q->head = NULL;
  q->last = &(q->head);

  return q;
}

void free_queue( struct queue *q )
{
  if (q->head)
  {
    perror( "queue had nodes.\n" );
    exit( -2 );
  }

  free( q );
}

void enqueue( struct queue *q, char *name )
{
  *(q->last) = new_node( name );
  q->last = &((*(q->last))->next);
}

struct node *dequeue( struct queue *q )
{
  struct node *node;

  if (!q->head) // empty queue
    return NULL;

  node = q->head;
  q->head = node->next;

  if (!q->head)
    q->last = &(q->head);

  node->next = NULL; // to be safe
  return node;
}

void print_queue( struct queue *q )
{

  for (struct node *ptr = q->head;ptr;ptr=ptr->next)
  {
    printf( "%s\n", ptr->name );
  }
}



int main( int argc, char **argv )
{
  char *name[18] =
  {
    "Eren",
    "Reiner",
    "Mikasa",
    "Levi",
    "Armin",
    "Hange",
    "Ymir",
    "Zeke",
    "Bertolt",
    "Annie",
    "Erwin",
    "Sasha",
    "Connie",
    "Historia",
    "Jean",
    "Marco",
    "Pieck",
    "Dot" 
  };

  struct queue *q;
  int name_idx = 0;

  q = new_queue();

  for (int t=0;(name_idx<18)||(q->head);t++)
  {
    int r; // random number
	   
    printf( "Time: %d\n", t );

    printf( "The queue:\n" );
    print_queue( q );
    printf( "==========\n" );

    r = rand()%18; // generate random number between 0 and 17
		   
    if (name_idx<=r) // chance of enqueue is high at beginning 
		     // and lower later
    {
      enqueue( q, name[name_idx] );
      printf( "%s had joined the queue.\n", name[name_idx] );
      name_idx++;
    }

    r = rand()%18; // generate another random number between 0 and 17
		   
    if (name_idx>=r) // chance of dequeue is low at beginning
    {
      if (!q->head)
      {
        printf( "\n" );
	continue;
      }
      struct node *node = dequeue( q );
      printf( "%s has made it out of the queue.\n", node->name );
      free_node( node );
    }
    printf( "\n" );
  }

  
  printf( "The queue:\n" );
  print_queue( q );
  printf( "==========\n" );

  free_queue( q );

}
