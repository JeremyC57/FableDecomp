#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "stlport/fable_containers.h"

#ifdef FABLE_TEST_LINK_SUBJECT
template<> std::_STLP_alloc_proxy<unsigned long*, unsigned long, std::allocator<unsigned long> >::
    _STLP_alloc_proxy(const std::allocator<unsigned long>&, unsigned long*);
#endif

int main()
{
    typedef std::_STLP_alloc_proxy<unsigned long*, unsigned long, std::allocator<unsigned long> > Proxy;
    std::allocator<unsigned long> alloc;
    unsigned long value = 7;
    Proxy empty(alloc, 0);
    Proxy occupied(alloc, &value);
    if (empty._M_data != 0 || occupied._M_data != &value || value != 7)
        return 1;
    puts("004502eb_TEST PASS");
    return 0;
}
