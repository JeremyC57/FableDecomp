// Behaviour test for 0x00535AC0 NUISystem::CComponent's vector deleting destructor through the table of the base at +0x18, linked with the row's object: the adjustor finds the whole object, the destructor
// runs once on it, bit 0 of the flags frees it, and the whole object comes back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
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
namespace NUISystem {
class CComponent {
public:
    CComponent(long def_index);
    CComponent(const CComponent& other);
    virtual ~CComponent();
    void GetDataFromDef();
    unsigned char Raw[0x130];
};
class CObserver { public: CObserver(); };
}
class CCharString { public: CCharString(); };
static char g_object[0x140];
extern "C" void* g_first[]; extern "C" void* g_observer[]; extern "C" void* g_param[];
#pragma comment(linker, "/alternatename:_g_first=??_7CComponent@NUISystem@@6BCUIInterface@1@@")
#pragma comment(linker, "/alternatename:_g_observer=??_7CComponent@NUISystem@@6BCObserver@1@@")
#pragma comment(linker, "/alternatename:_g_param=??_7CComponent@NUISystem@@6BCActionParam@1@@")
void __cdecl operator delete(void* p) { Word(p == g_object ? "delete; " : "delete? "); }
NUISystem::CObserver::CObserver() { Word((char*)this == g_object + 4 ? "observer; " : "observer? "); }
CCharString::CCharString() { Word((char*)this == g_object + 0x20 ? "name; " : "name? "); }
NUISystem::CComponent::~CComponent() { Word((char*)this == g_object ? "destructor; " : "destructor? "); }
void NUISystem::CComponent::GetDataFromDef() { Word("def? "); }
extern "C" void* __fastcall Thunk(void* base, int, unsigned flags);
#pragma comment(linker, "/alternatename:@Thunk@12=??_ECComponent@NUISystem@@WBI@AEPAXI@Z")
typedef void* (__fastcall* DELETER)(void* base, int, unsigned flags);

int main()
{
    CHECK(Thunk(g_object + 0x18, 0, 0) == g_object && strcmp(g_words, "destructor; ") == 0);
    CHECK(Thunk(g_object + 0x18, 0, 1) == g_object && strcmp(g_words, "destructor; destructor; delete; ") == 0);
    g_words[0] = 0;
    CHECK(((DELETER)g_param[0])(g_object + 0x18, 0, 1) == g_object && strcmp(g_words, "destructor; delete; ") == 0);          // slot 0 of that base's table is this function
    puts("00535ac0_TEST PASS");
    return 0;
}
