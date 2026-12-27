#include <cstdio>

// NF410: the row spells retail's literal now, so compare the text it passes, not a retail address.
static bool RetailTextEquals(const void* p, const char* want)
{
    const char* s = (const char*)p;
    if (s == 0) return false;
    while (*want != 0) { if (*s != *want) return false; ++s; ++want; }
    return *s == 0;
}

class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);
    ~CCharString();
};
static const char* g_seenText = 0;
static long g_seenLength = 0;
static int g_ctorCount = 0;
CCharString::CCharString(const char* text, long length) { PStringData = this; g_seenText = text; g_seenLength = length; ++g_ctorCount; }
CCharString::~CCharString() {}

namespace NCreatureAction {
class CActionEventAddObject
{
public:
    virtual CCharString GetHook() const;
};
}

#include <stdio.h>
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
#pragma comment(linker, "/alternatename:?DebugEventTrace@CCreatureActionBase@@0_NA=_NF420TrapData")
extern "C" void __cdecl NF420Trap4() { NF420TrapHit("?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventAddObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap4")
extern "C" void __cdecl NF420Trap5() { NF420TrapHit("?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap5")
extern "C" void __cdecl NF420Trap6() { NF420TrapHit("?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap6")
extern "C" void __cdecl NF420Trap7() { NF420TrapHit("?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap7")
extern "C" void __cdecl NF420Trap8() { NF420TrapHit("?Dispatch@CActionEventShot@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventShot@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap8")
extern "C" void __cdecl NF420Trap9() { NF420TrapHit("?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap9")
extern "C" void __cdecl NF420Trap10() { NF420TrapHit("?Dispatch@CActionEventTriggerParticle@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?Dispatch@CActionEventTriggerParticle@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z=_NF420Trap10")
#pragma comment(linker, "/alternatename:?RegisteredActionEvents@CCreatureActionBase@@0V?$map@VCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@4@@std@@A=_NF420TrapData")
extern "C" void __cdecl NF420Trap11() { NF420TrapHit("?SetDataFromString@CActionEventAddObject@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventAddObject@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap11")
extern "C" void __cdecl NF420Trap12() { NF420TrapHit("?SetDataFromString@CActionEventCameraShake@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventCameraShake@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap12")
extern "C" void __cdecl NF420Trap13() { NF420TrapHit("?SetDataFromString@CActionEventExplosion@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventExplosion@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap13")
extern "C" void __cdecl NF420Trap14() { NF420TrapHit("?SetDataFromString@CActionEventRemoveObject@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventRemoveObject@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap14")
extern "C" void __cdecl NF420Trap15() { NF420TrapHit("?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventShot@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap15")
extern "C" void __cdecl NF420Trap16() { NF420TrapHit("?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventSound@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap16")
extern "C" void __cdecl NF420Trap17() { NF420TrapHit("?SetDataFromString@CActionEventTriggerParticle@NCreatureAction@@MAE_NABVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?SetDataFromString@CActionEventTriggerParticle@NCreatureAction@@MAE_NABVCCharString@@@Z=_NF420Trap17")
extern "C" void __cdecl NF420Trap18() { NF420TrapHit("?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharSt..."); }
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@@2@@Z=_NF420Trap18")

int main()
{
    {
        NCreatureAction::CActionEventAddObject* event = 0;   // `this` is never read
        CCharString hook = event->NCreatureAction::CActionEventAddObject::GetHook();
        if (g_ctorCount != 1 || hook.PStringData != &hook) { std::printf("BAD_IDENTITY\n"); return 1; }
        if (g_seenLength != -1) { std::printf("BAD_LEN\n"); return 1; }
        if (!RetailTextEquals(g_seenText, "CARRYTHINGADD")) { std::printf("BAD_TEXT\n"); return 1; }
    }
    std::printf("006922a0_TEST PASS\n");
    return 0;
}
