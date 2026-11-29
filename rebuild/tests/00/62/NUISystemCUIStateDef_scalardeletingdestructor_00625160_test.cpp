#define FABLE_RETAIL_UISTATE_ALIGNED_HOST_PASS31
#define FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY
// 00625160 NUISystem::CUIStateDef scalar deleting destructor
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ??_GCUIStateDef@NUISystem@@UAEPAXI@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PDCB_TYPED_MEMBERS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"

#include <stdio.h>
#include <stdlib.h>
#include <new>

static int destroyed;
static int scalarDeletes;
static void* watched;

#ifdef _MSC_VER
void operator delete(void* p) {
    if (p == watched) ++scalarDeletes;
    free(p);
}

#endif

static void destroyThroughBase(CResource* state) { delete state; }

static bool checkState(unsigned mask) {
    using NUISystem::CUIStateDef;
    const bool heap = (mask & 1) != 0;
    union Storage { double alignment; unsigned char data[sizeof(CUIStateDef)]; } storage;
    CUIStateDef* state = heap ? new CUIStateDef() : new(storage.data) CUIStateDef();
    watched = state;
    destroyed = scalarDeletes = 0;
    if (state->GraphicIndex || state->StateChangeFlag != 7 || state->LinearChange ||
        state->Position.X || state->Position.Y || state->Zoom.X != 1 || state->Zoom.Y != 1 ||
        state->UpdateTime != -1 || state->Colour.A != 1 || state->Colour.R != 1 ||
        state->Colour.G != 1 || state->Colour.B != 1) return false;
    if (mask & 2) state->ChildrenNotAffected.push_back(17);
    if (mask & 4) {
        std::pair<unsigned long,CDefClassBase::CSubDefInfo> entry;
        entry.first = 15;
        entry.second.DefIndex = 4;
        entry.second.OriginalParentDefIndex = 8;
        state->SubDefInfoMap.push_back(entry);
    }
    if (heap) destroyThroughBase(state);
    else state->~CUIStateDef();
    watched = 0;
#ifdef _MSC_VER
    return destroyed == 1 && scalarDeletes == (heap ? 1 : 0);
#else
    return destroyed == 1;
#endif
}

int main() {
    for (unsigned mask=0; mask<8; ++mask)
        if (!checkState(mask)) return 1;
    puts("00625160_TEST PASS");
    return 0;
}

CResource::CResource() {}
CResource::~CResource() { ++destroyed; }
bool CResource::UnloadResource()  { return 0; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::IsResourceLoaded() const { return 0; }
void CResource::OnResourceLoaded()  {  }
bool CResource::CanAbortResourceLoad(long) const { return 0; }
void CResource::OnResourceLoadAborted()  {  }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::ResetDebugMemoryInUse()  {  }
bool CDefClassBase::UnloadResource()  { return 0; }
CDefString CDefClassBase::GetInstantiationName() const { return CDefString(); }
void CDefClassBase::SetInstantiationName(CDefString)  {  }
void CDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
void CDefClassBase::RemoveSubDef(const CCharString&)  {  }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CDefClassBase::IsParentDef() const { return 0; }
void CDefClassBase::PostTransfer()  {  }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
void CDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const {  }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap()  { return 0; }
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString)  {  }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
void CParentDefClassBase::RemoveSubDef(const CCharString&)  {  }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return 0; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap()  { return 0; }

void NUISystem::CUIStateDef::Transfer(CPersistContext&) {}
void NUISystem::CUIStateDef::Copy(const CDefClassBase*) {}
unsigned long NUISystem::CUIStateDef::GetSizeofClass() { return sizeof(*this); }
void CIVCountedPointeeBase::Delete() const { delete this; }