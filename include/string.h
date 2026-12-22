// string.h -- the C library's string functions the game uses (no library headers are available)

#ifndef STRING_H
#define STRING_H

#ifdef __cplusplus
extern "C" {
#endif

void *memcpy( void *dst, const void *src, unsigned int n );
void *memset( void *s, int c, unsigned int n );
char *strcpy( char *dst, const char *src );
char *strchr( const char *s, int c );
char *strncpy( char *dst, const char *src, unsigned int n );
char *strstr( const char *str, const char *key );
char *strcat( char *dst, const char *src );
char *strupr( char *str );      // MSL's extension
char *strlwr( char *str );      // MSL's extension
int strcmp( const char *s1, const char *s2 );
int strncmp( const char *s1, const char *s2, unsigned int n );
unsigned int strlen( const char *s );

#ifdef __cplusplus
}
#endif

#endif // STRING_H
