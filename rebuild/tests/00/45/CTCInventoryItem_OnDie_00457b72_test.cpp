// Behaviour test for 0x00457B72, the compiler-generated destructor of CSpecialAbilitiesFireballSpellDef: it frees the storage of the vector StaminaCost (+0x44) and runs the base destructor.
// The row's own source is compiled in; `free` is replaced by a counter. The other definitions only satisfy vftables; none of them may run.
#include <stdio.h>
#include <stdlib.h>
static int g_freed = 0;
static void* g_freed_ptr = 0;
extern "C" void __cdecl CountFree(void* p) { if (p) { g_freed++; g_freed_ptr = p; } }
#define free CountFree
#include "../src/compiled/00/45/CTCInventoryItem_OnDie_00457b72.cpp"
#undef free
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
#pragma optimize("", on)

static int g_dtor_called = 0;
static void* g_dtor_self = 0;
static void Trap() { printf("FAIL unexpected call\n"); exit(3); }
CDefClassBase::CDefClassBase(const CDefClassBase&) { }
static unsigned char g_zero[sizeof(CDefClassBase)];
CParentDefClassBase::CParentDefClassBase() : CDefClassBase(*(const CDefClassBase*)g_zero) { }
CParentDefClassBase::~CParentDefClassBase() { g_dtor_called++; g_dtor_self = this; }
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
void CSpecialAbilitiesFireballSpellDef::Copy(const CDefClassBase*) { Trap(); }
unsigned long CSpecialAbilitiesFireballSpellDef::GetSizeofClass() { Trap(); return 0; }
void CSpecialAbilitiesFireballSpellDef::Transfer(CPersistContext&) { Trap(); }

static bool Run(void* storage)
{
    CSpecialAbilitiesFireballSpellDef* def = new CSpecialAbilitiesFireballSpellDef;
    *(void**)((char*)def + 0x44) = storage;
    g_freed = 0; g_freed_ptr = 0; g_dtor_called = 0; g_dtor_self = 0;
    def->CSpecialAbilitiesFireballSpellDef::~CSpecialAbilitiesFireballSpellDef();
    return g_freed == (storage ? 1 : 0) && g_freed_ptr == storage && g_dtor_called == 1 && g_dtor_self == def;
}

int main()
{
    static int dummy;
    bool ok = Run(&dummy) && Run(0);
    printf(ok ? "CTCInventoryItem_00457b72_TEST PASS\n" : "FAIL\n");
    return ok ? 0 : 1;
}
