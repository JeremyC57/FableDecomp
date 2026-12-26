// Calls the row 0x0046FECE on storage filled with a pattern: the three words of the empty array become 0.
// The row's code stands in the unit of CAppearanceModifierDef's constructor 0x004546AF, whose class tables name the functions below; none of them runs here.
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_HERO_HIDDEN_MATERIALS
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CDefString.h"

CCharString::~CCharString() { }
void CIVCountedPointeeBase::Delete() const { }
CResource::CResource() { }
CResource::~CResource() { }
void CResource::ResetDebugMemoryInUse() { }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::OnResourceLoadAborted() { }
bool CResource::CanAbortResourceLoad(long) const { return false; }
void CResource::OnResourceLoaded() { }
bool CResource::IsResourceLoaded() const { return false; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::UnloadResource() { return false; }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { }
CDefString CDefClassBase::GetInstantiationName() const { return *(const CDefString*)this; }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { return 0; }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { return 0; }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::PostTransfer() { }
void CDefClassBase::RemoveSubDef(const CCharString&) { }
void CDefClassBase::SetInstantiationName(CDefString) { }
bool CDefClassBase::UnloadResource() { return false; }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { }
CDefClassBase::CDefClassBase(const CDefClassBase&) { }
CSubDefClassBase::CSubDefClassBase() : CDefClassBase(*this) { }
unsigned long CAppearanceModifierDef::GetSizeofClass() { return 0; }
void CAppearanceModifierDef::Copy(const CDefClassBase*) { }
void CAppearanceModifierDef::Transfer(CPersistContext&) { }

union Storage { void* words[3]; };
int main()
{
    Storage s = { { (void*)0xDEADBEEF, (void*)0xCAFEBABE, (void*)0x12345678 } };
    CAppearanceModifierGraphics* p = new (&s) CAppearanceModifierGraphics;
    bool ok = (void*)p == (void*)&s && s.words[0] == 0 && s.words[1] == 0 && s.words[2] == 0;
    printf(ok ? "OK_0x0046fece\n" : "FAIL\n");
    return ok ? 0 : 1;
}
