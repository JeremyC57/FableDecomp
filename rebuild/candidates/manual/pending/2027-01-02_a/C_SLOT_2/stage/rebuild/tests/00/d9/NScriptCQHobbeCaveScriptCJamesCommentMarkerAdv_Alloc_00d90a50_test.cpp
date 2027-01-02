// Behaviour test for 0x00D90A50 NScript::CQ_HobbeCaveScript::CJamesCommentMarkerAdv::Alloc(CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@16=?Alloc@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@copy_thing@12")
#pragma comment(linker, "/alternatename:_own_table=??_7CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@6B@")
#pragma comment(linker, "/alternatename:_base_table=??_7CEntityScriptBase@@6B@")
#pragma comment(linker, "/alternatename:@delete_data@4=?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
// The class table as in Fable.exe (0x012D5A78): each slot leads to the function that the exe has there, slot 2 to the Init of the class itself (0x00D90B00).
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
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ=_slot_3")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_2")
#pragma comment(linker, "/alternatename:?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_slot_1")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_slot_6")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_slot_4")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_slot_5")
static char gLog[16]; static int gN; static unsigned int gSize[4]; static int gNews, gNull;
static unsigned int gMem[4][32]; static void* gCopyThis; static const void* gCopyFrom; static void* gVptrAtCopy; static void* gGameAtCopy;
void* operator new(unsigned int size)
{
    if (gN < 15) gLog[gN++] = 'n';
    int i = gNews++; if (i > 3) std::exit(8);
    gSize[i] = size; std::memset(gMem[i], 0xCD, sizeof gMem[i]);
    return i == gNull ? 0 : gMem[i];
}
void operator delete(void*) { if (gN < 15) gLog[gN++] = 'f'; }
extern "C" void* __fastcall copy_thing(void* self, int, const void* from)
{
    if (gN < 15) gLog[gN++] = 'c';
    gCopyThis = self; gCopyFrom = from; gVptrAtCopy = (void*)gMem[0][0]; gGameAtCopy = (void*)gMem[0][1];
    std::memset(self, 0x77, 12);                                    // CScriptThing is 12 bytes
    return self;
}
extern "C" void* own_table[]; extern "C" void* base_table[];        // the class tables in the row's object
extern "C" void** __fastcall target(void** result, void* parent, void* data, const void* me);
extern "C" void __fastcall delete_data(void* p);
static int gDeletes; static void* gDeleteThis; static unsigned int gDeleteFlags;
static void* __fastcall fake_dtor(void* self, int, unsigned int flags) { ++gDeletes; gDeleteThis = self; gDeleteFlags = flags; return self; }
static int run(int null_at)
{
    static unsigned int parent[0x48 / 4], data[2], me[3]; void* out[4]; int ok = 1;
    for (int i = 0; i < 0x48 / 4; ++i) parent[i] = 0xA0000000u + i;
    out[0] = out[1] = (void*)0x11111111; out[2] = out[3] = (void*)0x22222222;
    std::memset(gLog, 0, sizeof gLog); gN = gNews = 0; gNull = null_at; gCopyThis = 0; gCopyFrom = 0;
    ok &= target(out, parent, data, me) == out && out[2] == (void*)0x22222222 && out[3] == (void*)0x22222222 && gSize[0] == 28;
    if (null_at == 0) return ok && std::strcmp(gLog, "n") == 0 && out[0] == 0 && out[1] == 0;   // no object: both halves are zero
    const unsigned int* o = gMem[0]; const unsigned int* c = gMem[1];
    ok &= std::strcmp(gLog, "ncn") == 0 && gSize[1] == 12 && out[0] == (void*)o;
    ok &= gCopyThis == (void*)(o + 2) && gCopyFrom == me && gVptrAtCopy == base_table && gGameAtCopy == (void*)0xA0000010u;
    ok &= o[0] == (unsigned int)own_table && o[1] == 0xA0000010u && o[2] == 0x77777777u && o[3] == 0x77777777u && o[4] == 0x77777777u;
    ok &= o[5] == (unsigned int)parent && o[6] == (unsigned int)data;
    for (int k = 7; k < 32; ++k) ok &= o[k] == 0xCDCDCDCDu;         // the constructor leaves every other member alone
    if (null_at == 1) return ok && out[1] == 0;                     // no count block: the object is handed over without one
    ok &= out[1] == (void*)c && c[0] == 1 && c[1] == (unsigned int)delete_data && c[2] == (unsigned int)o && c[3] == 0xCDCDCDCDu;
    void* table[1] = { (void*)fake_dtor }; void* thing[1] = { table };
    gDeletes = 0; ((void (__fastcall*)(void*))c[1])(0); ok &= gDeletes == 0;
    ((void (__fastcall*)(void*))c[1])(thing); return ok && gDeletes == 1 && gDeleteThis == thing && gDeleteFlags == 1;
}
int main()
{
    int ok = own_table != base_table;
    ok &= run(-1); ok &= run(1); ok &= run(0);
    ok &= table_ok();
    std::printf(ok ? "00d90a50_TEST PASS\n" : "00d90a50_TEST FAIL\n");
    return ok ? 0 : 1;
}
