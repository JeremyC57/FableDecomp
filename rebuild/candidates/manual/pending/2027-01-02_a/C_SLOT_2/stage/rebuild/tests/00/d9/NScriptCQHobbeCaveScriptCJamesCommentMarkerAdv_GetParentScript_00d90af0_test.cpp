// Behaviour test for 0x00D90AF0 NScript::CQ_HobbeCaveScript::CJamesCommentMarkerAdv::GetParentScript() const. It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?GetParentScript@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
// The class table as in Fable.exe (0x012D5A78): each slot leads to the function that the exe has there, slot 2 to the Init of the class itself (0x00D90B00).
#pragma comment(linker, "/alternatename:_own_table=??_7CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@6B@")
#pragma comment(linker, "/alternatename:_slot_0=??_GCJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z")
extern "C" void* own_table[];                                       // the class table in the row's object
extern "C" void slot_0();                                            // the deleting destructor in the object
extern "C" void slot_1() { not_called(); }
extern "C" void slot_2() { not_called(); }
extern "C" void slot_4() { not_called(); }
extern "C" void slot_5() { not_called(); }
extern "C" void slot_6() { not_called(); }
static int table_ok()
{
    return own_table[0] == (void*)slot_0
        && own_table[1] == (void*)slot_1
        && own_table[2] == (void*)slot_2
        && own_table[4] == (void*)slot_4
        && own_table[5] == (void*)slot_5
        && own_table[6] == (void*)slot_6;
}
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_2")
#pragma comment(linker, "/alternatename:?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_1")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_slot_6")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_slot_4")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_slot_5")
void* operator new(unsigned int) { not_called(); return 0; }
void operator delete(void*) { not_called(); }
extern "C" void* __fastcall target(const void* self);
int main()
{
    int ok = 1; unsigned int obj[7], was[7];
    for (int i = 0; i < 7; ++i) was[i] = obj[i] = 0xB0000000u + i;
    ok &= target(obj) == (void*)0xB0000005u;                        // ParentClass at +0x14
    obj[5] = was[5] = 0; ok &= target(obj) == 0 && std::memcmp(obj, was, sizeof obj) == 0;
    ok &= table_ok();
    std::printf(ok ? "PASS_00d90af0\n" : "00d90af0_TEST FAIL\n");
    return ok ? 0 : 1;
}
