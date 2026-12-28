// Leaf: ?ConstructRegionDescriptionMapKeys@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@_N@Z
// Flags: /O2 /Oy /W3 /d2inlT39
// CTCInventoryMap::ConstructRegionDescriptionMapKeys(NUISystem::CComponent* parent, CRegion& region, bool pc) -- creates the map-keys container component (PC or console layout) and adds it under the parent
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail 0x005FB7E0, 270 bytes, `ret 0Ch`, esp frame (speed TU); `this` and `region` are unused (the
// retail body keeps only the container part: an unused CWideString local and the UI misc-things def fetch survive).
// Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), CWideString() 0x0099AED0 / ~CWideString
// 0x0099B510, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get
// 0x0044C6B0 (__fastcall), CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long) const
// 0x009AD390 (manifest "COptimisedPrimitive::ActualToUniqueIndex" is propagated), CDefinitionManager::GetDef<T>
// (long, CDefPointer<T>*) 0x0042B312, CManager::CreateComponent(const CCharString&, bool) 0x0041DB1D,
// CCountedPointer<CComponent>::Reset(CComponent*) 0x00429C6F, the parent's virtual slot 59 (+0xEC, AddChild(const
// CCountedPointer<CComponent>&)), operator delete 0x00BFE9BC (the count block).
// Shape: the class name converts implicitly (built first, then re-addressed with `lea`); the container is an if/else
// of two complete Reset(CreateComponent(...)) statements whose implicit CCharString temporaries live in the dead `pc`
// argument slot, tail-merged by VC7.1 after the literal push; the counted pointer's inline destructor releases the
// count block ({refs, __fastcall destroy, object}) and zeroes both words; the def pointer releases through the
// pointee's inline Release() (ecx) with no zero store.
// Inline-budget: /d2inlT39 (smallest; T39 to T58 are right) -- Fable.exe calls Reset 0x00429C6F (at 0x005FB87E, one call for both containers) and expands the destructor and ReleaseData at the end of the function.
// At T38 and below the destructor is called (246 bytes for 270), from T59 on and with the default Reset is expanded (393); /d2inlS4, S10 and S20 change nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION_ALL
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
// Fidelity: scaffolding, not retail. Fable.exe kept the size-compiled copies of these three members of the component pointer; an explicit specialisation takes the optimize state at its place.
namespace NUISystem { class CComponent; }
#if defined(_MSC_VER)
#pragma optimize("s", on)
#endif
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData() // 0x004291DE
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); } // 0x00429C53
template<> inline void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent* data) // 0x00429C6F
{
    ReleaseData();
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::ConstructRegionDescriptionMapKeys(NUISystem::CComponent* parent, CRegion& region, bool pc)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CWideString text;
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscDef;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().CDefinitionManager::GetDef(index, &miscDef);
    CCountedPointer<NUISystem::CComponent> container;
    if (pc)
        container.Reset(manager->CreateComponent("PC_MAP_KEYS_CONTAINER", false));
    else
        container.Reset(manager->CreateComponent("UI_MAP_KEYS_CONTAINER", false));
    parent->AddChild(container);
}
