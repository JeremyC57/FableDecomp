// Behaviour test for 0x00593ED0: STLport map<long, NUISystem::CComponent*>::map() (shared stlport/fable_map.h). A new map is empty: an
// allocated header node, red (0), parentless, its left / right pointing to itself, size 0 and begin() == end(); two maps get two headers.
// Pass: 00593ed0_TEST PASS
#include <cstdio>
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
int main()
{
    std::map<long, NUISystem::CComponent*>* m = new std::map<long, NUISystem::CComponent*>;
    std::map<long, NUISystem::CComponent*>* n = new std::map<long, NUISystem::CComponent*>;
    unsigned char* header = *(unsigned char**)m;
    void** links = (void**)header;
    bool ok = header && header[0] == 0 && links[1] == 0 && links[2] == header && links[3] == header && m->size() == 0
        && m->begin() == m->end() && *(unsigned char**)n != header;
    std::printf(ok ? "00593ed0_TEST PASS\n" : "00593ed0_TEST FAIL\n");
    return ok ? 0 : 1;
}
