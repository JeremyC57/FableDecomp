// NUISystem::CComponent::GetDataFromDef() -- read the component's UI def: queue its destruction action, copy the type/flag bits and layer, insert every def state into the state map (keyed by index), create and attach every child component, and copy the shape-children list
// Grade: RELOCATION_MATCH -- the body of the map's insert_unique is visible (stlport/fable_map.h, _INSERT_UNIQUE_HINT_BODY): VC7.1
//   then sees that the value reference does not escape, so the pair stores need not precede the hint's arg-slot copy.
// Leaf: ?GetDataFromDef@CComponent@NUISystem@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) NUISystem::CComponent::GetDataFromDef @ 0x005331A0, 756 bytes, plain ret.
// Callees: vtable 0x0124608C slots 108 LoadAndReturnDef 0x00530EC0, 130 AddActionOnDesctruction (the PDBs' spelling) 0x00532D00, 59 AddChild 0x00533B50;
//   CAction() 0x0042BE50, CCountedPointer<CAction>(CAction*) 0x0042AA29, CUIState(const CUIStateDef&) 0x0052F440,
//   map<unsigned long,CUIState> _Rb_tree::insert_unique(iterator, const value_type&) 0x0042D2C6, NUISystem::CManager::GetInstance 0x0041E5F2,
//   CreateComponent 0x0041D21B, CCountedPointer<CComponent>::DeleteData 0x00428B10, vector<unsigned long>::operator= 0x0045BC09.
// Layout: engine/NUISystem_CComponent.h (States +0x24, ShapeChildren +0xe4, Flags..Layer +0x12c..+0x12f);
//   engine/NUISystem_CUIDef.h (Children +0x70, Layer +0xb4, ActionOnDestruction +0xd4,
//   DrawFromViewport +0x188, LayerIndependant +0x1dc, BastardChild +0x1f8, UseRelativeZoom/Position +0x208/+0x209, ShapeChildren +0x214).
// Shape: map::insert inline over an out-of-line insert_unique (hint built in a register, copied into the arg slot); STLport
//   vector operator[] as *(begin() + n) gives retail's ecx reuse in the child loop; a named CUIState local (a temporary copies through eax).
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_GETDATAFROMDEF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CManager.h"

template <> CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction* data);   // 0x0042AA29
template <> void __fastcall CCountedPointer<NUISystem::CComponent>::DeleteData(void* data);   // 0x00428B10

namespace NUISystem {
void CComponent::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    if (def->ActionOnDestruction) {
        CCountedPointer<CAction> action(new CAction);
        action->ActionType = def->ActionOnDestruction;
        AddActionOnDesctruction(action);
    }
    Flags = (unsigned char)def->Type & 0x1f;
    Type = (unsigned char)def->Type;
    if (def->BastardChild)
        Flags |= 0x80;
    if (def->Independant)
        Flags |= 0x40;
    if (def->LayerIndependant)
        Flags |= 0x20;
    if (def->DrawFromViewport)
        FlagsSetTwo |= 0x01;
    if (def->PositionIsCenter)
        FlagsSetTwo |= 0x02;
    if (def->UseRelativeZoom)
        FlagsSetTwo |= 0x40;
    if (def->UseRelativePosition)
        FlagsSetTwo |= 0x80;
    Layer = (char)def->Layer;
    for (unsigned long i = 0; i < def->States.size(); ++i) {
        CUIState state(def->States[i]);
        States.insert(States.begin(), std::pair<const unsigned long, CUIState>(i, state));
    }
    for (unsigned long j = 0; j < def->Children.size(); ++j) {
        CCountedPointer<CComponent> child(CManager::GetInstance()->CreateComponent(def->Children[j]));
        AddChild(child);
    }
    ShapeChildren = def->ShapeChildren;
}

}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
