// Behaviour test for 0x00C3C5D0 CCodaRefCounter::IncRefCount (GameCODA SDK name, CX1_CODAREF_1): links the row object; the counter is set
//   up through a probe on raw storage (engine/CSalBuffer.h opt-in layout, count at +0x0C); CODA and CCodaContext::SetError are test stubs
//   that record the error code.
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#include "engine/CSalBuffer.h"
#include "engine/CCodaContext.h"
#include <stdio.h>
static int g_err = 0;
void CCodaContext::SetError(int error) { g_err = error; }
CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void CodaFree(void*) {}               // stub for the inline CCodaObjectBase::operator delete
CCodaContext CODA;
struct RefProbe { void* vptr; void* prev; void* next; unsigned int count; };

int main()
{
    if (sizeof(RefProbe) != sizeof(CCodaRefCounter)) { printf("FAIL size\n"); return 1; }
    static double storage[(sizeof(CCodaRefCounter) + 7) / 8];
    RefProbe* p = reinterpret_cast<RefProbe*>(storage);
    CCodaRefCounter* r = reinterpret_cast<CCodaRefCounter*>(storage);
    p->count = 5;
    if (!r->IncRefCount() || p->count != 6 || g_err != 0) { printf("FAIL1\n"); return 1; }
    p->count = 0xFFFFFFFEu;
    if (!r->IncRefCount() || p->count != 0xFFFFFFFFu || g_err != 0) { printf("FAIL2\n"); return 1; }
    if (r->IncRefCount() || p->count != 0xFFFFFFFFu || g_err != -6) { printf("FAIL3\n"); return 1; }
    printf("PARITY_OK\n");
    return 0;
}
