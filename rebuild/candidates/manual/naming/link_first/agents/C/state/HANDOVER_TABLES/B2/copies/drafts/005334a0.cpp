// NUISystem::CComponent::CComponent(long defIndex) -- builds the UI component: CUIInterface/CObserver/CActionParam(1) bases, empty name, state map, child vectors, deletion and action lists and position-children set, zeroed geometry, colours and timers, null parents, stores the def index, reads the def (GetDataFromDef) and then clears the three transition times
// Leaf: ??0CComponent@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005334A0, 629 bytes (640 with padding), `ret 4`, no EH frame.
// Callees: NUISystem::CObserver::CObserver 0x0052D9E0 (catalog "CFrontEndManager::Initialize" is wrong),
//   CCharString::CCharString() 0x0099E4B0, malloc 0x00BFEA0E (the STLport node allocator: map header 0x38, list nodes
//   0x0C / 0x10, set header 0x14), NUISystem::CComponent::GetDataFromDef 0x005331A0.
// Vtables: CUIInterface 0x01246044, CActionParam 0x0122F83C, then CComponent's own 0x0124608C (+0), 0x01246064 (+4, the
//   CObserver base), 0x0124605C (+0x18, the CActionParam base) -- RTTI base offsets 0 / 4 / 0x18.
// Layout: local model -- NUISystem::CComponent has no engine header (engine/_quarantine/CComponent.h is another class);
//   retail is 0x134 bytes, Ego_r.pdb 0x15c: the STLport map/set/vector are 12 bytes and the lists 4 (PDB 16/16/12), so
//   Name +0x20, States +0x24, Time +0x30, Position..RenderZoom +0x34..+0x80, colours +0x84..+0x94, timers +0x98..+0xac,
//   Children +0xb0, ChildrenToDelete +0xbc, PParent +0xc8, Size +0xcc, Deletion {Method +0xd4, list +0xd8},
//   PParentViewport +0xdc, ActionsIAmParamOf +0xe0, ShapeChildren +0xe4, the relative vectors +0xf0..+0x114,
//   PPositionParent +0x118, PositionChildren +0x11c, PActionsOnDestruction +0x128, Flags/Type/FlagsSetTwo/Layer
//   +0x12c..+0x12f, DefIndex +0x130 (the same offsets as the landed CComponent::Initialise 0x005339B0).
// Shape: members zeroed in the mem-initializer list (Time, Size, Type and Deletion.Method are not); PParent, Deletion.Method
//   and PParentViewport are cleared in the body (stored after DefIndex). CRGBColour's ctor assigns in its BODY in R, G, B, A
//   order (mem-initializers run in B,G,R,A declaration order); the STLport list ctor links a LOCAL node before storing it
//   (retail stores the member after next/prev, no reload), while the _Rb_tree header goes through the member (reloaded).
// Layout: the shared engine/NUISystem_CComponent.h (retail 0x134 bytes; Ego_r.pdb member names and types), with the add-only opt-ins
//   FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES (States: the STLport map), _MEMBERS (Deletion, PositionChildren), _ACTIONSIAMPARAMOF,
//   _GETDATAFROMDEF (Ego_r + FableWin ?GetDataFromDef@CComponent@NUISystem@@QAEXXZ), _CUIINTERFACE_INLINE_DTOR (FABLE_RETAIL_COBSERVER_DESTRUCTOR is not defined: CObserver() is called out of line, so no ??_7CObserver is emitted here)
//   (the TU's emitted ??_7CComponent vftables name every slot by its PDB spelling, as ~CComponent 0x00532D90 does).
// Shape: members zeroed in the mem-initializer list (Time, Size, Type and Deletion.Method are not); Deletion.Method, PParent and
//   PParentViewport are cleared in the body, then GetDataFromDef, then the three transition times. The shared STLport map / set / list
//   constructors give retail's header stores (null store, malloc, self-link) unchanged; CRGBColour(r, g, b, a) assigns R, G, B, A.
// PRIORITY def21 (DEF20): was a row-local model (local STLport map / set / list / vector stand-ins and a CComponent with only its
//   virtual destructor, made-up enumerator spellings ACTION_PARAM_COMPONENT / DELETION_METHOD_NONE); now the shared header.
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
