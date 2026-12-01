// Linked test for the 0x00739DD0 header-lane draft (~CAnimFilterOf2Groups): the HEAD test calls the old free stand-in Dest_val and
// cannot link against the new object. This one links the row object: it supplies the callee ~CCharString and checks the order
// (Group2 then Group1) and that the vptr was rewritten.
#include <cstdio>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CAnimFilterOf2Groups.h"

static int g_calls = 0;
static CCharString* g_seen[2];
CCharString::~CCharString() { if (g_calls < 2) g_seen[g_calls] = this; ++g_calls; }
void operator delete(void*) { }
extern "C" int __cdecl _purecall() { return 0; }

void DestroyCAnimFilterOf2Groups(CAnimFilterOf2Groups* filter);

int main()
{
    void* raw[5] = { 0, 0, 0, 0, 0 };
    CAnimFilterOf2Groups* f = (CAnimFilterOf2Groups*)raw;
    DestroyCAnimFilterOf2Groups(f);
    bool ok = g_calls == 2 && g_seen[0] == &f->Group2 && g_seen[1] == &f->Group1 && raw[0] != 0;
    printf("calls=%d %s\n", g_calls, ok ? "PASS_DESTVAL_OK" : "FAIL");
    return ok ? 0 : 1;
}
