// Behaviour test for 0x00A372D0 CClass::CClass(CClassFactory&, unsigned long, bool) (linked with the row object): the base ctor runs
// once, the CClass vtable is stored, Type keeps the low byte of the type, and RegisterAllocatedClass gets (*this, type, local).
// The test supplies the out-of-line callees the row object references (base ctor / dtor / Validate, CClass::Save, RegisterAllocatedClass).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS
#include <stdio.h>
#include <string.h>
#include <new>
#include "engine/CClass.h"
#include "engine/CClassFactory.h"
static int g_base = 0; static CClass* g_cls = 0; static long g_type = 0; static int g_local = -1; static CClassFactory* g_fac = 0;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) { ++g_base; }
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) {}
void CClassFactory::RegisterAllocatedClass(CClass& c, long type, bool local) { g_fac = this; g_cls = &c; g_type = type; g_local = local ? 1 : 0; }
int main()
{
    static unsigned char facRaw[sizeof(CClassFactory)]; CClassFactory& fac = *(CClassFactory*)facRaw;
    static unsigned char raw[sizeof(CClass)]; memset(raw, 0xAA, sizeof(raw));
    CClass* c = new (raw) CClass(fac, 0x123, true);
    if (g_base != 1 || g_fac != &fac || g_cls != c || g_type != 0x123 || g_local != 1 || c->GetType() != 0x23 || *(void**)raw == 0
        || offsetof(CClass, Type) != 0x10) { printf("00a372d0_TEST FAIL\n"); return 1; }
    printf("00a372d0_TEST PASS\n"); return 0;
}
