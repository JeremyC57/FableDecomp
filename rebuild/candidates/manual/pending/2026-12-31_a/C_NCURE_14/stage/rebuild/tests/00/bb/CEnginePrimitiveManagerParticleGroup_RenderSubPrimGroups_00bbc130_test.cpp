// Links the row's object: CEnginePrimitiveManagerParticleGroup::RenderSubPrimGroups(primitive, pass, transform). By the primitive's type: a group (24) goes through its members, groups in groups too; a sprite (7) and a trail (20) go to the sprite and
// trail group's managers (27, 29), for the trail the constant layout 5 is set and the old one set back; a type 30 is only drawn with effects quality 2 or more; every other type goes to its own manager's table entry 5.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Primitive; struct Member { Member *Next, *Prev; unsigned long a; Primitive* Item; };
struct Primitive { unsigned long a[2]; long Type; unsigned long b[15]; Member* Members; };
struct Sub { const void* Table; unsigned long a[2]; Primitive* Item; unsigned long Zero; };
struct Manager { void* const* Table; int Type; };
extern "C" { struct { unsigned long a[4]; Manager* Managers[40]; } *Types = 0; struct { unsigned long a[11]; long Effects; } *Options = 0; struct { unsigned long a[2]; long Layout; } Shaders; }
extern "C" const void* const SubTable[];
static Manager g_managers[40]; static int g_pass = 0, g_live = 0; static char g_log[256], g_want[256]; static Primitive g_items[12];
static void Log(char* to, char c, int a, int b) { char t[32]; std::sprintf(t, "%c%d.%d ", c, a, b); std::strcat(to, t); }
static void Drawn(char c, Manager* self, Sub* sub, int pass) { CHECK(pass == g_pass && sub->Table == SubTable && sub->Zero == 0 && g_live == 1); Log(g_log, c, (int)(sub->Item - g_items), self->Type); }
extern "C" void __fastcall Sprite(Manager* self, int, Sub* sub, int pass) { Drawn('s', self, sub, pass); }
extern "C" void __fastcall Trail(Manager* self, int, Sub* sub, int pass) { Drawn('t', self, sub, pass); Shaders.Layout += 100; }
static void __fastcall Any(Manager* self, int, Sub* sub, int pass) { Drawn('a', self, sub, pass); }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); }
static void* const g_table[6] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Any };
extern "C" void __fastcall Layout(void* self, int, long value) { CHECK(self == &Shaders); Shaders.Layout = value; Log(g_log, 'l', (int)value, 0); }
extern "C" void* __fastcall BaseMake(void* self, int) { ++g_live; return self; }
extern "C" void __fastcall BaseVoid(void*, int) { --g_live; }
extern "C" void __fastcall Row(void* self, int, Primitive* item, int pass, const void* transform);
#pragma comment(linker, "/alternatename:@Row@20=?RenderSubPrimGroups@CEnginePrimitiveManagerParticleGroup@@IAEXAAVCEngineInternalPrimitiveBase@@W4ERenderPassType@@ABVCMatrix3x4@@@Z")
#pragma comment(linker, "/alternatename:_SubTable=??_7CEngineSubPrimitiveBase@@6B@")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Types")
#pragma comment(linker, "/alternatename:?GPVideoOptions@NEngineInternal@@3PBVCEngineVideoOptions@@B=_Options")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_Shaders")
#pragma comment(linker, "/alternatename:?RenderSingleSprite@CEnginePrimitiveManagerParticleSpriteGroup@@QAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z=@Sprite@16")
#pragma comment(linker, "/alternatename:?RenderSingleSpriteTrail@CEnginePrimitiveManagerParticleSpriteTrailGroup@@QAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z=@Trail@16")
#pragma comment(linker, "/alternatename:?SetVertexShaderConstantLayout@CShaderRenderManager@@QAEXJ@Z=@Layout@12")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseVoid@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??3CEngineSubPrimitiveBase@@SIXPAX@Z=_Never")
static void Want(int item, int quality, int layout)
{
    long type = g_items[item].Type; if (type == 7) Log(g_want, 's', item, 27); else if (type == 20) { Log(g_want, 't', item, 29); Log(g_want, 'l', 5, 0); Log(g_want, 'l', layout, 0); } else if (type != 30 || quality >= 2) Log(g_want, 'a', item, (int)type);
}
int main()
{
    static struct { unsigned long a[4]; Manager* Managers[40]; } types; static struct { unsigned long a[11]; long Effects; } options; int i, type, quality; *(void**)&Types = &types;
    for (i = 0; i < 40; ++i) { g_managers[i].Table = g_table; g_managers[i].Type = i; types.Managers[i] = &g_managers[i]; }
    for (type = 0; type < 40; ++type) for (quality = -1; quality < 5; ++quality) {
        options.Effects = quality; *(void**)&Options = quality < 0 ? 0 : &options; g_pass = type + 3; g_log[0] = g_want[0] = 0; g_live = 0; Shaders.Layout = 7;
        // 0 is the asked one; for a group: 0 holds 1 (this type of a list), the group 2 (which holds 3, 4 and the empty group 5) and 6
        static Member heads[12], members[12]; for (i = 0; i < 12; ++i) { static const int inside[8] = { 7, 20, 24, 20, 30, 24, 3, 0 }; g_items[i].Type = i == 0 ? type : inside[(i - 1 + (i == 1 ? quality + 1 : 0)) % 8 == 2 && i != 3 ? 0 : (i - 1 + (i == 1 ? quality + 1 : 0)) % 8]; heads[i].Next = heads[i].Prev = &heads[i]; heads[i].Item = 0; g_items[i].Members = &heads[i]; members[i].Item = &g_items[i]; }
        g_items[2].Type = 24; g_items[3].Type = 20; g_items[4].Type = 30; g_items[5].Type = 24; g_items[6].Type = 11; if (g_items[1].Type == 24) g_items[1].Type = 7;
        static const int in0[3] = { 1, 2, 6 }, in2[3] = { 3, 4, 5 }; Member* at = &heads[0]; for (i = 0; i < 3; ++i) { at->Next = &members[in0[i]]; at = at->Next; } at->Next = &heads[0]; at = &heads[2]; for (i = 0; i < 3; ++i) { at->Next = &members[in2[i]]; at = at->Next; } at->Next = &heads[2];
        int layout = 7; if (type == 24) { Want(1, quality, 107); if (g_items[1].Type == 20) layout = 107; Want(3, quality, layout + 100); Want(4, quality, 0); Want(6, quality, 0); } else Want(0, quality, 107);
        Row(&i, 0, &g_items[0], g_pass, &g_live); CHECK(std::strcmp(g_log, g_want) == 0); CHECK(g_live == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bbc130_TEST PASS\n");
    return 0;
}
