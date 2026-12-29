// Behaviour test for 0x00940770 CIntelligentPointer<CVillageTaskHorn>::CIntelligentPointer(const CIntelligentPointer&), linked with the row object.
// CBaseIntelligentPointer's members are stubs here: the constructor 0x00A01B10, the destructor 0x00A01C10, GetPItem 0x00A01B50 and SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
#include <stdio.h>
#include <string.h>

class CVillageTaskHorn;
typedef CIntelligentPointer<CVillageTaskHorn> CPointer;

static int g_order = 0, g_base = 0, g_get = 0, g_set = 0, g_gone = 0;
static const void* g_basethis = 0; static const void* g_getthis = 0; static const void* g_setthis = 0; static const void* g_item = 0;
static char g_object[4];
CBaseIntelligentPointer::CBaseIntelligentPointer() { g_base = ++g_order; g_basethis = this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_gone; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_get = ++g_order; g_getthis = this; return (CBaseObject*)g_object; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { g_set = ++g_order; g_setthis = this; g_item = item; }

inline void* operator new(unsigned int, void* place, int) { return place; }

struct CRaw { void RowConstructor(const void* other); };
#pragma comment(linker, "/alternatename:?RowConstructor@CRaw@@QAEXPBX@Z=??0?$CIntelligentPointer@VCVillageTaskHorn@@@@QAE@ABV0@@Z")
static void CallConstructor(void* place, const void* other) { ((CRaw*)place)->RowConstructor(other); }

int main()
{
    int bad = 0;
    unsigned long store[3] = { 0x11111111, 0x22222222, 0x33333333 };
    unsigned long plain[2] = { 0, 0 };
    static unsigned long other[2];
    CallConstructor(store, (const CPointer*)other);
    if (g_order != 3 || g_get != 2 || g_getthis != other) bad |= 16;               // the item of the other pointer
    if (g_set != 3 || g_setthis != store || g_item != g_object) bad |= 32;
    if (g_base != 1 || g_basethis != store) bad |= 1;                              // the base first, on this object
    if (store[1] != 0x22222222 || store[2] != 0x33333333) bad |= 2;                // nothing but the table pointer is written here
    new ((void*)plain, 0) CBaseIntelligentPointer;
    if (store[0] == 0x11111111 || store[0] == plain[0]) bad |= 4;                  // the table of the derived class, not the base's
    ((CPointer*)store)->~CPointer();                                               // slot 0 through the table: runs the base destructor, frees nothing
    if (g_gone != 1) bad |= 8;
    if (bad) { printf("00940770_TEST FAIL %d\n", bad); return 1; }
    printf("00940770_TEST PASS\n");
    return 0;
}
