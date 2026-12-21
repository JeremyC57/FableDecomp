// Behaviour test for boost::scoped_ptr<CWorld>::get @ 0x00418F47: returns the held pointer, null included, and leaves it unchanged.
#include <stdio.h>
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
class CWorld;
int main()
{
    int object = 7;
    void* held[2] = { &object, 0 };
    const boost::scoped_ptr<CWorld>* p = reinterpret_cast<const boost::scoped_ptr<CWorld>*>(held);
    if (sizeof(*p) != 4 || p[0].get() != reinterpret_cast<CWorld*>(&object) || p[1].get() != 0 || held[0] != &object || held[1] != 0) {
        printf("00418f47_TEST FAIL\n");
        return 1;
    }
    printf("00418f47_TEST PASS\n");
    return 0;
}