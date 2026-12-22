// Behaviour test for 0x004584E8, the scalar deleting destructor of CAttackPatternDef. The row's own source is compiled in; the deleting destructor is taken
// from slot 0 of the vftable it emits, as retail callers do. The definitions below only satisfy the vftables; none of them may run, except the base
// destructor and operator delete, which count.
#include "../src/compiled/00/45/CAttackPatternDef_scalardeletingdestructor_004584e8.cpp"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
#include <stdio.h>
#include <stdlib.h>
#pragma optimize("", on)

static int g_dtor_called = 0;
static int g_delete_called = 0;

void __cdecl operator delete(void* p)
{ (void)p; g_delete_called++; }

static void Trap() { printf("FAIL unexpected call\n"); exit(3); }

CDefClassBase::CDefClassBase(const CDefClassBase&) { }
static unsigned char g_zero[sizeof(CDefClassBase)];
CParentDefClassBase::CParentDefClassBase() : CDefClassBase(*(const CDefClassBase*)g_zero) { }
CParentDefClassBase::~CParentDefClassBase() { g_dtor_called++; }
CResource::CResource() { }
CResource::~CResource() { }
void CIVCountedPointeeBase::Delete() const { Trap(); }
bool CResource::UnloadResource() { Trap(); return false; }
unsigned long CResource::GetUnloadableMemory() const { Trap(); return 0; }
bool CResource::IsResourceLoaded() const { Trap(); return false; }
void CResource::OnResourceLoaded() { Trap(); }
bool CResource::CanAbortResourceLoad(long) const { Trap(); return false; }
void CResource::OnResourceLoadAborted() { Trap(); }
unsigned long CResource::GetDebugMemoryInUse() const { Trap(); return 0; }
void CResource::ResetDebugMemoryInUse() { Trap(); }
bool CDefClassBase::UnloadResource() { Trap(); return false; }
void CDefClassBase::PostTransfer() { Trap(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { Trap(); }
#define SUBDEF_SLOTS(C) \
    CDefString C::GetInstantiationName() const { Trap(); return *(CDefString*)0; } \
    void C::SetInstantiationName(CDefString) { Trap(); } \
    void C::AddSubDef(const CCharString&, long, long) { Trap(); } \
    void C::RemoveSubDef(const CCharString&) { Trap(); } \
    CDefClassBase::CSubDefInfo* C::GetPSubDefInfo(const CCharString&) { Trap(); return 0; } \
    const CDefClassBase::CSubDefInfo* C::GetPSubDefInfo(const CCharString&) const { Trap(); return 0; } \
    bool C::IsParentDef() const { Trap(); return false; } \
    void C::InternalSaveBinary(CDataOutputStream&) { Trap(); } \
    void C::InternalLoadBinary(CDataInputStream&) { Trap(); } \
    CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* C::GetPSubDefInfoMap() { Trap(); return 0; }
SUBDEF_SLOTS(CDefClassBase)
SUBDEF_SLOTS(CParentDefClassBase)
void CAttackPatternDef::Copy(const CDefClassBase*) { Trap(); }
unsigned long CAttackPatternDef::GetSizeofClass() { Trap(); return 0; }
void CAttackPatternDef::Transfer(CPersistContext&) { Trap(); }

typedef void* (FABLE_FASTCALL* DeletingDestructor)(void* thisptr, int edxDummy, fable_u32 flags);

int main()
{
    CAttackPatternDef* obj = new CAttackPatternDef;
    CAttackPatternDef* obj2 = new CAttackPatternDef;
    DeletingDestructor dtor = (*(DeletingDestructor**)obj)[0];
    DeletingDestructor dtor2 = (*(DeletingDestructor**)obj2)[0];

    g_dtor_called = 0; g_delete_called = 0;
    void* r1 = dtor(obj, 0, 0);
    int ok1 = r1 == obj && g_dtor_called == 1 && g_delete_called == 0;

    g_dtor_called = 0; g_delete_called = 0;
    void* r2 = dtor2(obj2, 0, 1);

    if (ok1 && r2 == obj2 && g_dtor_called == 1 && g_delete_called == 1)
        printf("PASS_004584e8_OK\n");
    else
        printf("FAIL\n");
    return 0;
}
