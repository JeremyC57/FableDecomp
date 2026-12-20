// Behaviour test for 0x00C3C5F0 CCodaRefCounter::DecRefCount (GameCODA SDK name, CX1_CODAREF_1): links the row object; the counter is set
//   up through a probe on raw storage (its members are private; the probe mirrors engine/CSalBuffer.h's opt-in layout: CCodaObject's
//   vptr and two links, then the count at +0x0C).
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"
#include <stdio.h>
struct RefProbe { void* vptr; void* prev; void* next; unsigned int count; };

int main()
{
    if (sizeof(RefProbe) != sizeof(CCodaRefCounter)) { printf("00c3c5f0_TEST FAIL size\n"); return 1; }
    static double storage[(sizeof(CCodaRefCounter) + 7) / 8];
    RefProbe* p = reinterpret_cast<RefProbe*>(storage);
    CCodaRefCounter* r = reinterpret_cast<CCodaRefCounter*>(storage);
    p->count = 5; r->DecRefCount();
    if (p->count != 4) { printf("00c3c5f0_TEST FAIL decrement\n"); return 1; }
    p->count = 1; r->DecRefCount();
    if (p->count != 0) { printf("00c3c5f0_TEST FAIL one\n"); return 1; }
    r->DecRefCount();
    if (p->count != 0) { printf("00c3c5f0_TEST FAIL zero guard\n"); return 1; }
    printf("CITEM_SETQUESTPERSISTENTFLAG_OK\n");
    return 0;
}
