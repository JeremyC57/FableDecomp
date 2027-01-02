// Behaviour test for 0x00D90B10 NScript::CQ_HobbeCaveScript::CJamesCommentMarkerAdv::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=@base_dtor@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
// The class table as in Fable.exe (0x012D5A78): each slot leads to the function that the exe has there, slot 2 to the Init of the class itself (0x00D90B00).
#pragma comment(linker, "/alternatename:_own_table=??_7CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@6B@")
#pragma comment(linker, "/alternatename:_slot_0=??_GCJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z")
extern "C" void* own_table[];                                       // the class table in the row's object
extern "C" void slot_0();                                            // the deleting destructor in the object
extern "C" void slot_1() { not_called(); }
extern "C" void slot_2() { not_called(); }
extern "C" void slot_3() { not_called(); }
extern "C" void slot_4() { not_called(); }
extern "C" void slot_5() { not_called(); }
extern "C" void slot_6() { not_called(); }
static int table_ok()
{
    return own_table[0] == (void*)slot_0
        && own_table[1] == (void*)slot_1
        && own_table[2] == (void*)slot_2
        && own_table[3] == (void*)slot_3
        && own_table[4] == (void*)slot_4
        && own_table[5] == (void*)slot_5
        && own_table[6] == (void*)slot_6;
}
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ=_slot_3")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_2")
#pragma comment(linker, "/alternatename:?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_1")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_slot_6")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_slot_4")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_slot_5")
void* operator new(unsigned int) { not_called(); return 0; }
static char gLog[16]; static int gN; static void* gDtorThis; static void* gFreed;
extern "C" void __fastcall base_dtor(void* self) { if (gN < 15) gLog[gN++] = 'd'; gDtorThis = self; }
void operator delete(void* p) { if (gN < 15) gLog[gN++] = 'f'; gFreed = p; }
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // bit 0 alone decides about the free; the base destructor runs first, once, on the same object
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    int ok = 1;
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[28 + 16], was[28 + 16];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gLog, 0, sizeof gLog); gN = 0; gDtorThis = gFreed = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && gDtorThis == obj && std::memcmp(obj, was, sizeof obj) == 0;
        ok &= kFlags[i] & 1 ? std::strcmp(gLog, "df") == 0 && gFreed == obj : std::strcmp(gLog, "d") == 0 && gFreed == 0;
    }
    ok &= table_ok();
    std::printf(ok ? "CLandscapeBackgroundPatch_00d90b10_TEST PASS\n" : "00d90b10_TEST FAIL\n");
    return ok ? 0 : 1;
}
