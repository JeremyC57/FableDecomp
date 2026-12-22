#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CCombatSequenceDef.h"
#include <cstdio>

// The row's object defines EmitCCombatSequenceDefVftable: it copy-constructs an object, whose vftable is the one the row emits, and slot 0 of
// that vftable is the function under test. This file constructs and destroys no CCombatSequenceDef itself, so it emits no copy of its own.
CCombatSequenceDef* EmitCCombatSequenceDefVftable(void* place, const CCombatSequenceDef* p);

static int g_based = 0;
static int g_deleted = 0;
static void* g_base_this = 0;
static void* g_deleted_ptr = 0;
void operator delete(void* p) { g_deleted++; g_deleted_ptr = p; }

// The other functions the vftable names. None is called.
void CCombatSequenceDef::Transfer(CPersistContext&) { }
void CCombatSequenceDef::Copy(const CDefClassBase*) { }
unsigned long CCombatSequenceDef::GetSizeofClass() { return 0; }
CDefClassBase::CDefClassBase(const CDefClassBase& other) : CDefPointeeBase(other) { }
CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& other) : CDefClassBase(other) { }
CParentDefClassBase::~CParentDefClassBase() { g_based++; g_base_this = this; }
// The rest of the def base classes that the two vftables name: stubs, none is called.
static CDefString* g_no_string = 0;
void CIVCountedPointeeBase::Delete() const { }
CResource::~CResource() { }
bool CResource::UnloadResource() { return false; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::IsResourceLoaded() const { return true; }
void CResource::OnResourceLoaded() { }
bool CResource::CanAbortResourceLoad(long) const { return false; }
void CResource::OnResourceLoadAborted() { }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::ResetDebugMemoryInUse() { }
bool CDefClassBase::UnloadResource() { return false; }
void CDefClassBase::PostTransfer() { }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }
CDefString CDefClassBase::GetInstantiationName() const { return *g_no_string; }
void CDefClassBase::SetInstantiationName(CDefString) { }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { return 0; }
CDefString CParentDefClassBase::GetInstantiationName() const { return *g_no_string; }
void CParentDefClassBase::SetInstantiationName(CDefString) { }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return false; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { return 0; }

int main()
{
    static int src[0x40], buf[0x40];
    CCombatSequenceDef* a = EmitCCombatSequenceDefVftable(buf, (CCombatSequenceDef*)src);
    typedef void* (__fastcall *ScalarDeletingDestructor)(void* self, int edx, unsigned int flags);
    ScalarDeletingDestructor f = (*(ScalarDeletingDestructor**)a)[0];

    // flags bit 0 clear: destroyed, not deleted, returns this
    g_based = 0; g_deleted = 0;
    void* r = f(a, 0, 0u);
    int c1 = (r == (void*)a && g_based == 1 && g_base_this == (void*)a && g_deleted == 0);

    // flags bit 0 set: destroyed, then deleted
    a = EmitCCombatSequenceDefVftable(buf, (CCombatSequenceDef*)src);
    g_based = 0; g_deleted = 0;
    r = f(a, 0, 1u);
    int c2 = (r == (void*)a && g_based == 1 && g_deleted == 1 && g_deleted_ptr == (void*)a);

    if (c1 && c2)
        printf("OK_004588c6\n");
    else
        printf("FAIL_004588c6 c1=%d c2=%d\n", c1, c2);
    return 0;
}
