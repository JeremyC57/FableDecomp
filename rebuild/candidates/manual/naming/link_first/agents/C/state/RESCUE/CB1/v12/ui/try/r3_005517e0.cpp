// NUISystem::CTable::CTable(long owner) -- CChangingStateComponent(owner), the three CTable vtables, an empty Sprites map and no separation vectors, then GetDataFromDef()
// Leaf: ??0CTable@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005517E0, length 119 bytes, `ret 4`.
// Label correction: the catalog's "CViewport::CViewport" is propagated: the vtables 0x0124A224 / 0x0124A1FC / 0x0124A1F4 are
// NUISystem::CTable (rtti-vtables.tsv).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50 (manifest "CDraggableInto"),
// malloc @ 0x00BFEA0E (the map's 0x1c-byte header node), NUISystem::CTable::GetDataFromDef @ 0x00551340.
// Layout (retail = Ego_r.pdb CTable minus 0x30, as the landed CZoomingComponent 0x00546B00): Sprites
// map<ETableSprites, CCountedPointer<CComponent> > +0x15c (header, count +0x160, compare +0x164), PHorizontalSeparations
// +0x168, PVerticalSeparations +0x16c. Shape: the STLport _Rb_tree base/derived ctor pair of the landed 0x00E1A800 model.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTABLE_OVERRIDES
#include "engine/NUISystem_CTable.h"
// Scaffolding: the shared texts of ~CCountedPointer and ReleaseData, specialized only to give their copies in this object the size shape they have in Fable.exe
// (0x00429C53, 0x004291DE). The state at the end of a file holds for all template members alike, and the others here are in the speed state.
#pragma optimize("s", on)
template <> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData()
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
template <> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer()
{
    ReleaseData();
}
#pragma optimize("", on)
namespace NUISystem {
CTable::CTable(long def)
    : CChangingStateComponent(def)
    , PHorizontalSeparations(0)
    , PVerticalSeparations(0)
{
    GetDataFromDef();
}
}
