// stdlib.h -- the C library's allocation functions the game uses (no library headers are available)

#ifndef STDLIB_H
#define STDLIB_H

#ifdef __cplusplus
extern "C" {
#endif

void *malloc( unsigned int size );
int abs( int x );
int rand( void );
void srand( unsigned int seed );

#ifdef __cplusplus
}
#endif

#endif // STDLIB_H
