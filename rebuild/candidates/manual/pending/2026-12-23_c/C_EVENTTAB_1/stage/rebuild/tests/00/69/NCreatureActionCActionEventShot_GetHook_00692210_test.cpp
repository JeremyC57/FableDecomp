// Behaviour test for 0x00692210 (NF388 literal audit): links the row object and asserts the string the row hands to
// CCharString::CCharString(char const*, int): "SHOT", length -1, one call, into the hidden return slot.
#include <stdio.h>
#include <string.h>
// NCreatureAction::CActionEventShot::GetHook() -- the animation hook name this creature-action event listens for: "SHOT"
// Leaf: ?GetHook@CActionEventShot@NCreatureAction@@
// Renamed (fistp pass, 2026-10-24) from NTCScriptedControl::CActionDoCreatureAction::GetActionName @ 00/69/CActionDoCreatureAction_GetActionName_00692210.cpp: vtable slot 2 of NCreatureAction::CActionEventShot; Ego_r.pdb lists GetHook as a per-class method of the CActionEvent classes (Alloc/Dispatch/GetHook/SetDataFromString) and the literal "SHOT" is an animation hook tag; method name inferred from that list (not from a slot dump)
// (was: NCreatureAction::CActionEventShot::GetHook - retail 0x00692210)
// Returns a fixed CCharString by value (NRV hidden return pointer).

class CCharString {
public:
    CCharString(const char* s, long n);   // extern ctor -> real call (matches call 0x99ebf0)
    char* m_data;
};

namespace NCreatureAction {
class CActionEventShot {
public:
    virtual CCharString GetHook() const;   // retail slot 2 (P4A_R11B3: the self is ?GetHook@CActionEventShot@NCreatureAction@@UBE?AVCCharString@@XZ)
    int m_dummy;
};
}



static const char* g_text = 0;
static long g_len = 0;
static int g_calls = 0;
static const void* g_slot = 0;
static char g_storage[1024];
CCharString::CCharString(const char* s, long n) { g_text = s; g_len = n; ++g_calls; g_slot = this; }
// The row is thin on RegisterActionEventTypes 0x006932B0: its object names the whole class tables. Everything that GetHook does not call ends the test.
#include <stdlib.h>
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("FAIL unexpected call %s\n", sym); exit(3); }
extern "C" char NF420TrapData[64] = { 0 };
extern "C" void __cdecl NF420Trap0() { NF420TrapHit("??0CBaseClass@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_NF420Trap0")
extern "C" void __cdecl NF420Trap1() { NF420TrapHit("??0CCharString@@QAE@ABV0@@Z"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NF420Trap1")
extern "C" void __cdecl NF420Trap2() { NF420TrapHit("??0CCharString@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_NF420Trap2")
extern "C" void __cdecl NF420Trap3() { NF420TrapHit("??1CBaseClass@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_NF420Trap3")
extern "C" void __cdecl NF420Trap4() { NF420TrapHit("??1CCharString@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NF420Trap4")
#pragma comment(linker, "/alternatename:?DebugEventTrace@CCreatureActionBase@@0_NA=_NF420TrapData")
extern "C" void __cdecl NF420Trap5() { NF420TrapHit("?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap5")
extern "C" void __cdecl NF420Trap6() { NF420TrapHit("?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap6")
extern "C" void __cdecl NF420Trap7() { NF420TrapHit("?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap7")
extern "C" void __cdecl NF420Trap8() { NF420TrapHit("?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap8")
extern "C" void __cdecl NF420Trap9() { NF420TrapHit("?Dispatch@CActionEventShot@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventShot@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap9")
extern "C" void __cdecl NF420Trap10() { NF420TrapHit("?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap10")
extern "C" void __cdecl NF420Trap11() { NF420TrapHit("?Dispatch@CActionEventTriggerParticle@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventTriggerParticle@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap11")
#pragma comment(linker, "/alternatename:?RegisteredActionEvents@CCreatureActionBase@@0V?$map@VCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@4@@std@@A=_NF420TrapData")
extern "C" void __cdecl NF420Trap12() { NF420TrapHit("?SetDataFromString@CActionEventAddObject@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventAddObject@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap12")
extern "C" void __cdecl NF420Trap13() { NF420TrapHit("?SetDataFromString@CActionEventCameraShake@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventCameraShake@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap13")
extern "C" void __cdecl NF420Trap14() { NF420TrapHit("?SetDataFromString@CActionEventExplosion@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventExplosion@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap14")
extern "C" void __cdecl NF420Trap15() { NF420TrapHit("?SetDataFromString@CActionEventRemoveObject@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventRemoveObject@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap15")
extern "C" void __cdecl NF420Trap16() { NF420TrapHit("?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap16")
extern "C" void __cdecl NF420Trap17() { NF420TrapHit("?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap17")
extern "C" void __cdecl NF420Trap18() { NF420TrapHit("?SetDataFromString@CActionEventTriggerParticle@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventTriggerParticle@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap18")
extern "C" void __cdecl NF420Trap19() { NF420TrapHit("?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharSt..."); }
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@2@@Z=_NF420Trap19")

int main(void)
{
    const void* where = 0;
    {
        CCharString r = ((NCreatureAction::CActionEventShot*)g_storage)->NCreatureAction::CActionEventShot::GetHook();
        where = &r;
        if (g_calls != 1 || g_len != -1 || g_text == 0 || strcmp(g_text, "SHOT") != 0 || g_slot != where) {
            printf("FAIL_00692210 calls=%d len=%ld text=%s\n", g_calls, g_len, g_text ? g_text : "(null)");
            return 1;
        }
    }
    printf("00692210_TEST PASS\n");
    return 0;
}
