// Behaviour test for boost::scoped_ptr<LHNetworkLib::LHHttp2>::get @ 0x00564B80: returns the held pointer, null included, and leaves it unchanged.
#include <stdio.h>
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
namespace LHNetworkLib { class LHHttp2; }
int main()
{
    int object = 7;
    void* held[2] = { &object, 0 };
    const boost::scoped_ptr<LHNetworkLib::LHHttp2>* p = reinterpret_cast<const boost::scoped_ptr<LHNetworkLib::LHHttp2>*>(held);
    if (sizeof(*p) != 4 || p[0].get() != reinterpret_cast<LHNetworkLib::LHHttp2*>(&object) || p[1].get() != 0 || held[0] != &object || held[1] != 0) {
        printf("00564b80_TEST FAIL\n");
        return 1;
    }
    printf("00564b80_TEST PASS\n");
    return 0;
}