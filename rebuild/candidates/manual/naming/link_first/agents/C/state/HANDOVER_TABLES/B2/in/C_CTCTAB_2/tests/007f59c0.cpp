// Behaviour test for 0x007F59C0 CTCTargetingBase::OnInitialActivate(). It links the row's own object; GetSubDef<CTargetingDef> is a stand-in.
// Expected from Fable.exe: the owner's definition (thing +0x70, thing at +4) is held by a second reference during the call; the call gets the address of the component's
// PTargetingDef (+0x30); behind it the reference is given back, and the definition is deleted when that was the last one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingBase.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_component[0x38], g_thing[0x100]; static int g_calls, g_deletes, g_drop;
struct Def { virtual void First() { } virtual void Delete() { ++g_deletes; } long references; } g_def;       // slot 1 deletes, the count is at +4
template<> bool CDefClassBase::GetSubDef<CTargetingDef>(CDefPointer<const CTargetingDef>* out) const
{
    ++g_calls; CHECK((void*)this == (void*)&g_def && (void*)out == (void*)(g_component + 0x30) && g_def.references == 2);
    if (g_drop) --g_def.references;                                       // the thing gives its reference up meanwhile
    return true;
}
int main()
{
    *(void**)(g_component + 4) = g_thing; *(void**)(g_thing + 0x70) = &g_def; g_def.references = 1;
    ((CTCTargetingBase*)g_component)->CTCTargetingBase::OnInitialActivate();
    CHECK(g_calls == 1 && g_deletes == 0 && g_def.references == 1);
    g_drop = 1;
    ((CTCTargetingBase*)g_component)->CTCTargetingBase::OnInitialActivate();
    CHECK(g_calls == 2 && g_deletes == 1 && g_def.references == 0);
    if (g_fails) return 1;
    printf("007f59c0_TEST PASS\n");
    return 0;
}
