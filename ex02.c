#include <stdio.h>

int main( int argc, char ** argv )
{
  int x[3] = { 1, 2, 3 };
  int *p1, *p2, *p3;

  p1 = &x[0];
  p2 = &x[1];
  p3 = &x[2];

  printf( "%lu\n", sizeof(int) );
  printf( "%p\n", (void *)x );
  printf( "%d, %d, %d, %p, %p, %p, \n", x[0], x[1], x[2], 
          (void *)p1,
          (void *)p2,
          (void *)p3 );

  printf( "%d, %d, %d\n", *p1, *(p1+1), *(p1+2) );

  return 0;
}

