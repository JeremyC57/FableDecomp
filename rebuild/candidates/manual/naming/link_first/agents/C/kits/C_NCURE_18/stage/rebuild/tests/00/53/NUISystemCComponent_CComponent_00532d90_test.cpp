// Behaviour test for 0x00532D90 NUISystem::CComponent::~CComponent(), linked with the row's object: the component takes itself out of the actions it is a parameter of, tells the manager, the viewport, its position
// parent and its position children, plays its destruction actions, and gives up the children (and the children to delete) that still name it as parent.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
static void* g_freed[64]; static int g_frees = 0;
extern "C" void __cdecl free(void* p) { if (p && g_frees < 64) g_freed[g_frees++] = p; }      // records only: nothing is given back, nothing freed is read
static int FreedAt(void* p) { int at = 0, n = 0; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) { at = i + 1; ++n; } return n == 1 ? at : n ? -1 : 0; }   // place in the order, 0 never, -1 twice
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ObserveAllEvents@CObserver@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IgnoreAllEvents@CObserver@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IgnoreEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ProcessEvent@CComponent@NUISystem@@UAEXW4EEvent@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RemoveFromHoveredList@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsClickable@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ExecuteActions@CComponent@NUISystem@@UAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnDesctruction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRenderLayer@CComponent@NUISystem@@UBEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PositionParentDying@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?PositionChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPositionParent@CComponent@NUISystem@@UAEPAV12@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetPositionParent@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetRelativeRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@V3@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRelativeRenderPosition@CComponent@NUISystem@@UAEXVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRelativeRenderZoom@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRelativeRenderPosition@CComponent@NUISystem@@UAE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsUsingRelativePosition@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsUsingRelativeZoom@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRelativeParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRelativeParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsPCStyle@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetRenderPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDynamicSize@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CanMove@CComponent@NUISystem@@UAE?AVC2DVector@@ABV3@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnObserverRemove@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?LoadAndReturnDef@CComponent@NUISystem@@UBE?AV?$CDefPointer@$$CBVCUIDef@NUISystem@@@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDefIndex@CComponent@NUISystem@@UBEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsPositionIsCenter@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsDrawFromViewport@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsLayerIndependent@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsZoomIndependent@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsPositionIndependent@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsIndependent@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsBastardChild@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetParentViewport@CComponent@NUISystem@@UAEPAV12@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsAllowedToScroll@CComponent@NUISystem@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindFirstChildOfTypeNonRecursive@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MakeAvailableDynamically@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MakeAvailable@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MakeUnavailableDynamically@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MakeUnavailable@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ClearHandle@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetParentViewport@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?CanScroll@CComponent@NUISystem@@UAEM_NAAVC2DBoxF@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetStateIndex@CComponent@NUISystem@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetCurrentStateIndex@CComponent@NUISystem@@UAEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindComponent@CComponent@NUISystem@@UAEPAV12@PAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetName@CComponent@NUISystem@@UAE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetName@CComponent@NUISystem@@UAEXABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetStates@CComponent@NUISystem@@UAEAAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Die@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnLeftUnclicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnUnhovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnHovered@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedDown@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnDraggedUp@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnDroppedNowhere@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnDropped@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnRightClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnLeftHeld@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnLeftClicked@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnInactive@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddPreAction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnBack@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddActionOnSelected@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddAction@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetType@CComponent@NUISystem@@UBE?AW4EType@2@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?RemoveChild@CComponent@NUISystem@@UAEXK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDeletion@CComponent@NUISystem@@UAEAAVCDeletion@2@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetDeletion@CComponent@NUISystem@@UAEXVCDeletion@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddChildFront@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddChildDynamically@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AddChild@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ProcessChangeState@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetTargetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetUpdateTime@CComponent@NUISystem@@UBEMXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetChildren@CComponent@NUISystem@@UAEAAV?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetParent@CComponent@NUISystem@@UBEPAV12@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetParent@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetCurrentState@CComponent@NUISystem@@UAEPAVCUIState@2@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangedState@CComponent@NUISystem@@UAE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeState@CComponent@NUISystem@@UAEXK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeState@CComponent@NUISystem@@UAEXKM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeState@CComponent@NUISystem@@UAEXAAVCUIState@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasStateInChildren@CComponent@NUISystem@@UAE_NK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasState@CComponent@NUISystem@@UAE_NK@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Initialise@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ForceState@CComponent@NUISystem@@UAEXK_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ResetState@CComponent@NUISystem@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UpdateColour@CComponent@NUISystem@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeColourDelta@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeColour@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UpdateZoom@CComponent@NUISystem@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeZoomDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeZoom@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UpdatePosition@CComponent@NUISystem@@UAEXM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangeTargetPositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangePositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRenderColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRenderZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetRenderPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRenderColour@CComponent@NUISystem@@UBEABVCRGBColour@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRenderZoom@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetRenderPosition@CComponent@NUISystem@@UBEABVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetBoundingBox@CComponent@NUISystem@@UBE?AVC2DBoxF@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetSize@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetParentColour@CComponent@NUISystem@@UAEXAAVCRGBColour@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetParentColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetParentZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetParentZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetParentPosition@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetParentPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPosition@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetPosition@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetColour@CComponent@NUISystem@@UBE?AVCRGBColour@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetColour@CComponent@NUISystem@@UAEXABVCRGBColour@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetZoom@CComponent@NUISystem@@UBE?AVC2DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetZoom@CComponent@NUISystem@@UAEXABVC2DVector@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?HasChild@CComponent@NUISystem@@UBE_NPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindFirstChildOfType@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindChildNonRecursive@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetPAcceptButton@CComponent@NUISystem@@UAEXPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindAllChildrenOfType@CComponent@NUISystem@@UAEXW4EType@2@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindAllChildren@CComponent@NUISystem@@UAEXVCCharString@@AAV?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindChildForward@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Draw@CComponent@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAV12@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Update@CComponent@NUISystem@@UAEXM@Z=_UnusedSlot")
static char g_object[0x134], g_manager[4], g_viewport[4], g_parent[4], g_moved[4], g_child[2][0x134], g_dying[4][0x134], g_action[3][0x10];
static const char* Name(const void* p)
{
    static char b[16];
    if (p == g_object) return "me"; if (p == g_manager) return "manager"; if (p == g_viewport) return "viewport"; if (p == g_parent) return "parent"; if (p == g_moved) return "moved";
    int i; for (i = 0; i < 2; ++i) if (p == g_child[i]) { sprintf(b, "child%d", i); return b; }
    for (i = 0; i < 4; ++i) if (p == g_dying[i]) { sprintf(b, "dying%d", i); return b; }
    for (i = 0; i < 3; ++i) if (p == g_action[i]) { sprintf(b, "action%d", i); return b; }
    return p ? "?" : "0";
}
class CCharString { public: ~CCharString(); };
CCharString::~CCharString() { Word((char*)this == g_object + 0x20 ? "~name; " : "~name?; "); }
namespace NUISystem { class CManager { public: static CManager* __fastcall GetInstance(); }; }
NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance() { return (CManager*)g_manager; }                          // 0x0041E5F2
void __cdecl operator delete(void* p);
static void* g_onDestruction; static bool g_actionsGone = false;
void __cdecl operator delete(void* p) { if (p && p == g_onDestruction) { g_actionsGone = true; Word("delete actions; "); } else Word("delete?; "); }
static void Say(const void* who, const char* what, const void* arg) { Word(Name(who)); Word("."); Word(what); Word("("); Word(Name(arg)); Word("); "); }
static void __fastcall RemoveObserver(void* self, int, void* observer) { Say(self, "RemoveObserver", (char*)observer - 4); }
static void __fastcall Action(void* self, int, void** action) { Say(self, "Action", *action); }
static void __fastcall FakeChildDying(void* self, int, void* child) { Say(self, "FakeChildDying", child); }
static void __fastcall PositionChildDying(void* self, int, void* child) { Say(self, "PositionChildDying", child); }
static void __fastcall PositionParentDying(void* self, int, void* parent) { Say(self, "PositionParentDying", parent); }
static void* __fastcall GetParent(void* self) { return AT(void*, self, 0xc8); }
static void __fastcall SetParent(void* self, int, void* parent) { Say(self, "SetParent", parent); }
static void __fastcall ChangeState(void* self, int, unsigned long state) { Word(Name(self)); Word(".ChangeState("); Number((long)state); Word("); "); }
extern "C" void __fastcall Destroy(void* self);
#pragma comment(linker, "/alternatename:@Destroy@4=??1CComponent@NUISystem@@UAE@XZ")
struct List { List* Next; List* Prev; void* Data; long* Info; };
static void Empty(List& head) { head.Next = head.Prev = &head; }
static void Add(List& head, List& node, void* data, long* info) { node.Data = data; node.Info = info; node.Next = &head; node.Prev = head.Prev; head.Prev->Next = &node; head.Prev = &node; }
struct Node { long Black; Node* Parent; Node* Left; Node* Right; void* Value; };
static void EmptyTree(Node& h) { h.Black = 0; h.Parent = 0; h.Left = h.Right = &h; }
static void* g_table[0x90];
static void Slot(int at, void* f) { g_table[at / 4] = f; }

int main()
{
    int i; for (i = 0; i < 0x90; ++i) g_table[i] = (void*)UnusedSlot;
    Slot(0x14, (void*)RemoveObserver); Slot(0x38, (void*)Action);
    static void* component[0x90]; memcpy(component, g_table, sizeof component); component[0x14 / 4] = component[0x38 / 4] = (void*)UnusedSlot;
    component[0x164 / 4] = (void*)FakeChildDying; component[0x1fc / 4] = (void*)PositionChildDying; component[0x200 / 4] = (void*)PositionParentDying;
    component[0xd0 / 4] = (void*)GetParent; component[0xcc / 4] = (void*)SetParent; component[0xc0 / 4] = (void*)ChangeState;
    Put(g_manager, 0, (void*)g_table);
    void* all[9] = { g_viewport, g_parent, g_moved, g_child[0], g_child[1], g_dying[0], g_dying[1], g_dying[2], g_dying[3] };
    for (i = 0; i < 9; ++i) Put(all[i], 0, (void*)component);
    memset(g_object, 0x5a, sizeof g_object);
    static Node states, events, moved, one; EmptyTree(states); EmptyTree(events); EmptyTree(moved);
    moved.Parent = moved.Left = moved.Right = &one; one.Black = 1; one.Parent = &moved; one.Left = one.Right = 0; one.Value = g_moved;
    Put(g_object, 0x08, &events); Put(g_object, 0x0c, 0L); Put(g_object, 0x24, &states); Put(g_object, 0x28, 0L); Put(g_object, 0x11c, &moved); Put(g_object, 0x120, 1L);
    // action 0: this component is parameter 1 and 3 of four; action 1: it is no parameter
    static List iam, iamNodes[2], params0, p[4], params1, q[1], parents, last, lastNode; static long info[3][3];
    void* me = g_object + 0x18; static char other[4];
    Empty(params0); Add(params0, p[0], other, 0); Add(params0, p[1], me, 0); Add(params0, p[2], other + 1, 0); Add(params0, p[3], me, 0); Empty(params1); Add(params1, q[0], other, 0);
    Put(g_action[0], 4, &params0); Put(g_action[1], 4, &params1); g_action[0][0xc] = g_action[1][0xc] = g_action[2][0xc] = 1; g_action[0][0xd] = 7;
    for (i = 0; i < 3; ++i) info[i][0] = 5;
    Empty(iam); Add(iam, iamNodes[0], g_action[0], info[0]); Add(iam, iamNodes[1], g_action[1], info[1]); Put(g_object, 0xe0, &iam);
    Empty(last); Add(last, lastNode, g_action[2], info[2]); static List* lastList; lastList = &last; g_onDestruction = &lastList; Put(g_object, 0x128, (void*)&lastList);
    Empty(parents); Put(g_object, 0xd8, &parents);
    Put(g_object, 0xdc, (void*)g_viewport); Put(g_object, 0x118, (void*)g_parent);
    static void* children[4]; static void* dying[8]; static long infos[6][3];
    for (i = 0; i < 6; ++i) infos[i][0] = 3;
    children[0] = g_child[0]; children[1] = infos[0]; children[2] = g_child[1]; children[3] = infos[1];
    for (i = 0; i < 4; ++i) { dying[2 * i] = g_dying[i]; dying[2 * i + 1] = infos[2 + i]; }
    Put(g_child[0], 0xc8, (void*)g_object); Put(g_child[1], 0xc8, (void*)g_viewport);                                       // child 1 has another parent already
    Put(g_dying[0], 0xc8, (void*)g_object); Put(g_dying[0], 0xd4, 0L); Put(g_dying[1], 0xc8, (void*)g_object); Put(g_dying[1], 0xd4, 1L);   // Deletion.Method: 0 = not to be deleted
    Put(g_dying[2], 0xc8, (void*)g_viewport); Put(g_dying[2], 0xd4, 0L); Put(g_dying[3], 0xc8, (void*)g_object); Put(g_dying[3], 0xd4, 0L);
    Put(g_object, 0xb0, (void*)children); Put(g_object, 0xb4, (void*)(children + 4)); Put(g_object, 0xb8, (void*)(children + 4));
    Put(g_object, 0xbc, (void*)dying); Put(g_object, 0xc0, (void*)(dying + 8)); Put(g_object, 0xc4, (void*)(dying + 8));
    static unsigned long shapes[2]; Put(g_object, 0xe4, (void*)shapes); Put(g_object, 0xe8, (void*)(shapes + 1)); Put(g_object, 0xec, (void*)(shapes + 2));
    g_frees = 0;
    Destroy(g_object);
    CHECK(strcmp(g_words, "manager.RemoveObserver(me); viewport.FakeChildDying(me); parent.PositionChildDying(me); moved.PositionParentDying(me); manager.Action(action2); delete actions; "
        "child0.SetParent(0); dying0.SetParent(0); dying0.ChangeState(0); dying1.SetParent(0); dying3.SetParent(0); dying3.ChangeState(0); ~name; ") == 0);
    CHECK(params0.Next == &p[0] && p[0].Next == &p[2] && p[2].Next == &params0 && params0.Prev == &p[2] && FreedAt(&p[1]) > 0 && FreedAt(&p[3]) > 0 && !FreedAt(&p[0]) && !FreedAt(&p[2]));
    CHECK(params1.Next == &q[0] && !FreedAt(&q[0]) && g_action[0][0xc] == 0 && g_action[0][0xd] == 7 && g_action[1][0xc] == 0 && g_action[2][0xc] == 1);   // Valid off for both
    CHECK(info[0][0] == 4 && info[1][0] == 4 && info[2][0] == 4 && g_actionsGone);                                           // one reference of each action given up
    for (i = 0; i < 6; ++i) CHECK(infos[i][0] == 2);
    void* gone[] = { &last, &lastNode, &one, &moved, shapes, &iam, &iamNodes[0], &iamNodes[1], &parents, children, dying, &states, &events };
    for (i = 0; i < 13; ++i) CHECK(FreedAt(gone[i]) > 0);
    CHECK(g_frees == 15);
    puts("00532d90_TEST PASS");
    return 0;
}
