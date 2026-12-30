// NUISystem::CComponent::CComponent(const CComponent& other) -- copy constructor: builds a fresh UI component exactly as CComponent(long) does (CUIInterface/CObserver/CActionParam(1) bases, empty name, state map, child vectors, deletion and action lists, position-children set, zeroed geometry, colours and timers, null parents), takes only the def index from the other component, reads the def (GetDataFromDef) and then clears the three transition times
// Leaf: ??0CComponent@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00533720, 641 bytes (656 with padding), `ret 4`, no EH frame. Caller: the
//   CDraggableInto copy-style constructor 0x0052CCA0 (Ego_r.pdb names `??0CComponent@NUISystem@@QAE@ABV01@@Z`).
// Callees: NUISystem::CObserver::CObserver 0x0052D9E0, CCharString::CCharString() 0x0099E4B0, malloc 0x00BFEA0E (the
//   STLport node allocator: map header 0x38, list nodes 0x0C / 0x10, set header 0x14), CComponent::GetDataFromDef 0x005331A0.
// Vtables: CUIInterface 0x01246044, CActionParam 0x0122F83C, then CComponent's own 0x0124608C (+0), 0x01246064 (+4),
//   0x0124605C (+0x18).
// Layout: the shared engine/NUISystem_CComponent.h (retail 0x134 bytes; Ego_r.pdb member names and types), with the add-only opt-ins
//   FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES (States: the STLport map), _MEMBERS (Deletion, PositionChildren), _ACTIONSIAMPARAMOF,
//   _GETDATAFROMDEF (Ego_r + FableWin ?GetDataFromDef@CComponent@NUISystem@@QAEXXZ), _CUIINTERFACE_INLINE_DTOR (FABLE_RETAIL_COBSERVER_DESTRUCTOR is not defined: CObserver() is called out of line, so no ??_7CObserver is emitted here)
//   (the TU's emitted ??_7CComponent vftables name every slot by its PDB spelling, as ~CComponent 0x00532D90 does).
// Shape: members zeroed in the mem-initializer list (Time, Size, Type and Deletion.Method are not); Deletion.Method, PParent and
//   PParentViewport are cleared in the body, then GetDataFromDef, then the three transition times. The shared STLport map / set / list
//   constructors give retail's header stores (null store, malloc, self-link) unchanged; CRGBColour(r, g, b, a) assigns R, G, B, A.
//   The copy constructor zeroes DefIndex in the mem-initializer list (retail keeps that dead store) and assigns other.DefIndex in the body.
// PRIORITY def21 (DEF20): was a row-local model (local STLport map / set / list / vector stand-ins and a CComponent with only its
//   virtual destructor, made-up enumerator spellings ACTION_PARAM_COMPONENT / DELETION_METHOD_NONE); now the shared header.
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_GETDATAFROMDEF
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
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
// The members of map<unsigned long, CUIState>, list<CComponent*>, CDeletion and the two counted pointers have size code at their homes; this unit is speed code and
// expands them, so the switches and headers below give their copies the bytes of the homes.
#define FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CDELETION_SIZE_BODIES
#include "stlport/fable_component_list_size.h"
#include "stlport/fable_cuistate_map_size.h"
#include "engine/NUISystem_CountedPointerSizeBodies.h"
#include "engine/NUISystem_CComponent.h"
using namespace NUISystem;

CComponent::CComponent(const CComponent& other)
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
      PPositionParent(0), PActionsOnDestruction(0), Flags(0), FlagsSetTwo(0), Layer(0), DefIndex(0)
{
    Deletion.Method = CDeletion::UI_DO_NOT_DELETE;
    PParent = 0;
    PParentViewport = 0;
    DefIndex = other.DefIndex;
    GetDataFromDef();
    PositionTime = 0.0f;
    ZoomTime = 0.0f;
    ColourTime = 0.0f;
}
