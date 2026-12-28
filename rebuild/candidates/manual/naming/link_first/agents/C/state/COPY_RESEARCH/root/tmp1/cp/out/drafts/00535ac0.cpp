// NUISystem::CComponent::`vector deleting destructor'(unsigned int) [thunk: this-=0x18] -- adjustor thunk: delete a UI component through its CActionParam base subobject
// Leaf: ??_ECComponent@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00535ac0, 8 bytes: `sub ecx,0x18 ; jmp 0x00535C10` (??_ECComponent@NUISystem@@UAEPAXI@Z).
// Identity (two sources): slot 0 of the CComponent vtable for the CActionParam base at +0x18 (vtable 0x0124605C) is this thunk, and its jump target 0x00535C10 is
//   slot 0 of the primary CComponent vtable 0x0124608C (the deleting destructor); VC7.1 spells the adjustor{24} thunk ??_ECComponent@NUISystem@@WBI@AEPAXI@Z.
//   The catalog's "vfunc_0" was a placeholder.
// TU: the CComponent vtable (and so both adjustor thunks) is emitted wherever the class's ctor or dtor is defined; the body below is
//   the landed NUISystem::CComponent::CComponent(long) 0x005334A0 source (graded there, not here). Only the thunk is this row.
// Layout: the shared engine/NUISystem_CComponent.h with 0x005334A0's opt-ins (PRIORITY def53 / Q52-1, agent DEF55): was a row-local model
//   (local STLport set / map / list / vector, C2DVector, CRGBColour, CObserver, CActionParam, CDeletion and CComponent stand-ins with the
//   made-up enumerator spellings ACTION_PARAM_COMPONENT / DELETION_METHOD_NONE) that strict headers rejected.
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_GETDATAFROMDEF
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER   // CActionParam's deleting destructor as its home 0x0041C88F (size code)
#include "engine/NUISystem_CComponent.h"
// Two members whose homes are size code of other units; retail calls them, so they are declared only and this object holds no copy.
namespace std {
template<> void _Rb_tree<unsigned long, pair<unsigned long const, NUISystem::CUIState>, _Select1st<pair<unsigned long const, NUISystem::CUIState> >, less<unsigned long>, allocator<pair<unsigned long const, NUISystem::CUIState> > >::_M_erase(_Rb_tree_node<pair<unsigned long const, NUISystem::CUIState> >*);   // 0x0042A1B6
template<> _List_base<NUISystem::CComponent*, allocator<NUISystem::CComponent*> >::~_List_base();   // 0x0042ABCA
}
using namespace NUISystem;

CComponent::CComponent(long def_index)
    : CActionParam(UI_ACTION_PARAM_TYPE_COMPONENT),
      Position(0.0f, 0.0f), TargetPosition(0.0f, 0.0f), InitialPosition(0.0f, 0.0f), ParentPosition(0.0f, 0.0f),
      RenderPosition(0.0f, 0.0f), Zoom(0.0f, 0.0f), TargetZoom(0.0f, 0.0f), InitialZoom(0.0f, 0.0f),
      ParentZoom(0.0f, 0.0f), RenderZoom(0.0f, 0.0f),
      Colour(0, 0, 0, 0), TargetColour(0, 0, 0, 0), InitialColour(0, 0, 0, 0), ParentColour(0, 0, 0, 0),
      RenderColour(0, 0, 0, 0),
      PositionTimeElapsed(0.0f), PositionTime(0.0f), ZoomTimeElapsed(0.0f), ZoomTime(0.0f),
      ColourTimeElapsed(0.0f), ColourTime(0.0f),
      RenderPositionSave(0.0f, 0.0f), RelativeRenderPosition(0.0f, 0.0f), RelativeParentPosition(0.0f, 0.0f),
      RelativeRenderZoom(0.0f, 0.0f), RelativeParentZoom(0.0f, 0.0f),
      PPositionParent(0), PActionsOnDestruction(0), Flags(0), FlagsSetTwo(0), Layer(0), DefIndex(def_index)
{
    Deletion.Method = CDeletion::UI_DO_NOT_DELETE;
    PParent = 0;
    PParentViewport = 0;
    GetDataFromDef();
    PositionTime = 0.0f;
    ZoomTime = 0.0f;
    ColourTime = 0.0f;
}
