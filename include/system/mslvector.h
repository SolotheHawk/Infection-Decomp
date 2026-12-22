// mslvector.h -- the part of Metrowerks' MSL std::vector the game's pointer vectors use
//
// Retail links MSL's code from the library: only `at` and `insert` of std::__vector_pod<unsigned,
// std::allocator<unsigned>> exist out of line (retail's symbol names). A vector of pointers keeps its
// elements in that unsigned storage (capacity word, size, data pointer: 0xc bytes); everything else the
// game calls on it (size, begin, end, push_back, the constructor and destructor) is expanded inline.
// The inline parts here are reconstructed from the code retail expands at each use (invented spelling).

#ifndef MSLVECTOR_H
#define MSLVECTOR_H

void *operator new( unsigned int size );
void operator delete( void *p );

namespace std
{

template <class T> class allocator
{
};

template <class T, class A> class __vector_pod
{
public:
    __vector_pod() { capacity_ = 0; size_ = 0; data_ = 0; }
    ~__vector_pod() { if ( data_ ) { operator delete( data_ ); } }
    unsigned int &at( unsigned int n );
    unsigned int *insert( unsigned int *pos, unsigned int n, const unsigned int &x );
    unsigned int *&data() { return data_; }

    int capacity_;                               // 0x00
    unsigned int size_;                          // 0x04
    unsigned int *data_;                         // 0x08
};

// retail's destructor chain has one more level than the storage class
template <class T, class A> class __vector_imp : public __vector_pod<T, A>
{
public:
    ~__vector_imp() { }
};

// A vector of T pointers.
template <class T> class vector : public __vector_imp<unsigned int, allocator<unsigned int> >
{
public:
    ~vector() { }
    unsigned int size() { return size_; }
    T *at( unsigned int n ) { return (T *)__vector_pod<unsigned int, allocator<unsigned int> >::at( n ); }
    T **begin() { return (T **)data(); }
    T **end() { return (T **)( data() + size_ ); }
    T *&operator[]( unsigned int n ) { return (T *&)data()[n]; }
    void push_back( T *const &x )
    {
        insert( data_ + size_, 1, (const unsigned int &)x );
    }
};

}

#endif // MSLVECTOR_H
