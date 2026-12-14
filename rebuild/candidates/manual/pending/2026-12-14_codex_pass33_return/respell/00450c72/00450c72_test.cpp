#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <new>
#include <string.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"

#ifdef FABLE_TEST_LINK_SUBJECT
template<> std::vector<unsigned long>::vector(const std::allocator<unsigned long>&);
#endif

int main()
{
    typedef std::vector<unsigned long> KillList;
    const std::allocator<unsigned long> allocator;
    union {
        unsigned long align;
        unsigned char bytes[sizeof(KillList)];
    } storage;
    memset(storage.bytes, 0xA5, sizeof(storage.bytes));
    KillList* killed = new (storage.bytes) KillList(allocator);
    bool empty = killed->begin() == 0 && killed->end() == 0 &&
                 killed->size() == 0 && killed->capacity() == 0;
    killed->~KillList();
    if (!empty)
        return 1;
    puts("00450c72_TEST PASS");
    return 0;
}
