// Behaviour test for 0x00533720 NUISystem::CComponent::CComponent(const CComponent&), linked with the row's object: only the definition index is taken from the other component; the rest starts empty and the
// definition is read again.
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

static bool Is(int from, int to, int byte) { for (int i = from; i < to; ++i) if (g_object[i] != byte) return false; return true; }
static char g_seen[0x140];                                                                                          // the object when GetDataFromDef is called
void NUISystem::CComponent::GetDataFromDef()                                                                         // sets the three times, as the real one does
{
    Word((char*)this == g_object ? "def; " : "def? "); memcpy(g_seen, g_object, sizeof g_seen);
    Put(g_object, 0x9c, 7.0f); Put(g_object, 0xa4, 8.0f); Put(g_object, 0xac, 9.0f);
}
inline void* __cdecl operator new(size_t, void* at) { return at; }
static bool Tree(int at) { long* h = AT(long*, g_object, at); return h && !*(char*)h && h[1] == 0 && h[2] == (long)h && h[3] == (long)h && AT(long, g_object, at + 4) == 0; }   // an empty tree: red header on itself, count 0

int main()
{
    memset(g_object, 0x5a, sizeof g_object);
    static char other[0x134]; memset(other, 0x11, sizeof other); Put(other, 0x130, 4711L);
    new (g_object) NUISystem::CComponent(*(const NUISystem::CComponent*)other);
    CHECK(strcmp(g_words, "observer; name; def; ") == 0);
    CHECK(AT(long, g_seen, 0x130) == 4711 && AT(long, g_object, 0x130) == 4711);                                    // the index is there when the definition is read
    CHECK(AT(void*, g_object, 0) == g_first && AT(void*, g_object, 4) == g_observer && AT(void*, g_object, 0x18) == g_param && AT(long, g_object, 0x1c) == 1);   // a component parameter
    CHECK(Is(0x34, 0xb0, 0) && AT(long, g_seen, 0x9c) == 0);                                                                  // positions, zooms, colours and times; the three times also after the definition
    CHECK(Is(0xb0, 0xcc, 0));                                                                                               // Children, ChildrenToDelete, PParent
    CHECK(AT(long, g_object, 0xd4) == 0 && AT(long, g_object, 0xdc) == 0 && AT(long, g_seen, 0xd4) == 0 && AT(long, g_seen, 0xdc) == 0);   // Deletion.Method: not deleted; PParentViewport
    CHECK(Is(0xe4, 0x11c, 0));                                                                                              // ShapeChildren, the saved and relative positions, PPositionParent
    CHECK(AT(long, g_object, 0x128) == 0 && Is(0x12c, 0x12d, 0) && Is(0x12e, 0x130, 0));                                                            // PActionsOnDestruction, both flag words, Layer
    CHECK(Tree(0x24) && Tree(0x11c));                                                                                        // States, PositionChildren
    long* list = AT(long*, g_object, 0xe0); CHECK(list && list[0] == (long)list && list[1] == (long)list);                  // ActionsIAmParamOf
    list = AT(long*, g_object, 0xd8); CHECK(list && list[0] == (long)list && list[1] == (long)list);                        // Deletion.AssociatedParents
    CHECK(Is(0x134, 0x140, 0x5a));                                                                                          // nothing behind the object
    puts("00533720_TEST PASS");
    return 0;
}
