//T CAIStateGroup_GoToPub::GetObjectWithScriptName: one random object (type flags 0x807, all four bits) of the things with the script name, or none. Runs the row's object with its copy of the search.
//L
static char g_self[0x40]; static unsigned long g_seed; struct Str { const char* Text; }; static int g_strings;
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Ror13(unsigned long v) { return v >> 13 | v << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Ror13@4")
extern "C" Str* __fastcall CopyStr(Str* self, void*, const Str* x) { ++g_strings; self->Text = x->Text; return self; }
extern "C" void __fastcall FreeStr(Str* self) { --g_strings; self->Text = 0; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyStr@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeStr@4")
extern "C" bool __fastcall HasName(const Str* f, void*, const Thing* t) { CHECK(f->Text && !strcmp(f->Text, "pub") && g_strings == 1); CHECK(IsScanned(t) && (At<unsigned long>(t, 0x6C) & 0x807) == 0x807); return t->Pass; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
extern "C" Thing* __fastcall Function(void* self, void*, const Str* name);
#pragma comment(linker, "/alternatename:@Function@12=?GetObjectWithScriptName@CAIStateGroup_GoToPub@@IAEPAVCThingObject@@ABVCCharString@@@Z")
static void Run()
{
    Str name = { "pub" }; Thing* found[24]; int n = Wanted(0x807, found); unsigned long old = g_seed, next = Ror13(old * 0x24A1 + 0x24DF);
    FreshHeap(); Thing* r = Function(g_self, 0, &name); HeapIsEmpty(); CHECK(g_mallocs == n + 1 && g_strings == 0); CHECK(r == (n ? found[next % n] : 0)); CHECK(g_seed == (n ? next : old));
}
int main()
{
    int n; for (n = 0; n < 6000; ++n) { RandomList(Random(20)); g_seed = g_random; Run(); }
    for (n = 0; n < 3; ++n) { MakeThing(&g_things[0], 7); MakeThing(&g_things[1], n == 1 ? 0x807 : 0x806); MakeThing(&g_things[2], 0x800); MakeThing(&g_things[3], n ? 0xFFF : 0x87); g_count = 4; Chain(); Run(); }      // a game object (7) that is no object is never the answer
//E
