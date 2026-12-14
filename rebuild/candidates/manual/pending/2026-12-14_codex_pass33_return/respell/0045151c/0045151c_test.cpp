#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"

template<> std::_Vector_base<unsigned long,std::allocator<unsigned long> >::~_Vector_base();
typedef std::_Vector_base<unsigned long, std::allocator<unsigned long> > Storage;

int main()
{
    union {
        double alignment;
        unsigned char bytes[sizeof(Storage)];
    } storage;
    const std::allocator<unsigned long> allocator;
    for (unsigned long i = 0; i != 4096; ++i) {
        unsigned long count = i % 128;
        Storage* values = count ? new (storage.bytes) Storage(count, allocator)
                                : new (storage.bytes) Storage(allocator);
        values->~Storage();
    }
    puts("0045151c_TEST PASS 4096 empty and allocated lifetimes");
    return 0;
}
