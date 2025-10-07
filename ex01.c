#include <stdio.h>

int main( int argc, char ** argv )
{
  int x;
  int *p;

  x = 42;
  p = &x;

  printf( "%d, %p\n", x, (void *)p );
  return 0;
}

