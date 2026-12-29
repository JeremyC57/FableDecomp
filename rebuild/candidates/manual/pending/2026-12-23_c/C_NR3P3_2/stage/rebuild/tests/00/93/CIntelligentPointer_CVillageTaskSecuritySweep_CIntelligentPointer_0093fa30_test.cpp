// Behaviour test for 0x0093FA30 CIntelligentPointer<CVillageTaskSecuritySweep>::CIntelligentPointer(T* item), linked with the row object.
// CBaseIntelligentPointer's members are stubs here: the constructor 0x00A01B10, the destructor 0x00A01C10, GetPItem 0x00A01B50 and SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include <stdio.h>
#include <string.h>

class CVillageTaskSecuritySweep;
typedef CIntelligentPointer<CVillageTaskSecuritySweep> CPointer;

static int g_order = 0, g_base = 0, g_get = 0, g_set = 0, g_gone = 0;
static const void* g_basethis = 0; static const void* g_getthis = 0; static const void* g_setthis = 0; static const void* g_item = 0;
static char g_object[4];
CBaseIntelligentPointer::CBaseIntelligentPointer() { g_base = ++g_order; g_basethis = this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_gone; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_get = ++g_order; g_getthis = this; return (CBaseObject*)g_object; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { g_set = ++g_order; g_setthis = this; g_item = item; }

inline void* operator new(unsigned int, void* place, int) { return place; }

struct CRaw { void RowConstructor(void* item); };
#pragma comment(linker, "/alternatename:?RowConstructor@CRaw@@QAEXPAX@Z=??0?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@QAE@PAVCVillageTaskSecuritySweep@@@Z")
static void CallConstructor(void* place, void* item) { ((CRaw*)place)->RowConstructor(item); }

int main()
{
    int bad = 0;
    unsigned long store[3] = { 0x11111111, 0x22222222, 0x33333333 };
    unsigned long plain[2] = { 0, 0 };
    CallConstructor(store, (CVillageTaskSecuritySweep*)g_object);
    if (g_order != 2 || g_set != 2 || g_setthis != store || g_item != g_object) bad |= 16;   // then the item, once
    if (g_base != 1 || g_basethis != store) bad |= 1;                              // the base first, on this object
    if (store[1] != 0x22222222 || store[2] != 0x33333333) bad |= 2;                // nothing but the table pointer is written here
    new ((void*)plain, 0) CBaseIntelligentPointer;
    if (store[0] == 0x11111111 || store[0] == plain[0]) bad |= 4;                  // the table of the derived class, not the base's
    ((CPointer*)store)->~CPointer();                                               // slot 0 through the table: runs the base destructor, frees nothing
    if (g_gone != 1) bad |= 8;
    if (bad) { printf("0093fa30_TEST FAIL %d\n", bad); return 1; }
    printf("0093fa30_TEST PASS\n");
    return 0;
}
