// Behaviour test for 0x0082BE60 CMiniMapDisplay::DrawMap: links the row's object. Nothing without a living hero or a graphic. The courtyard map changes with the hero's height 51 and takes the other graphic, the map of Headsman's Hill changes with his y 4740; then one sprite and the markers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Make@16")
#pragma comment(linker, "/alternatename:??0CEnginePrimitive2DSprite@@QAE@_KABVC2DBoxF@@W4EEngine2DLayer@@KKW4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEKABVC2DVector@@5@Z=@Sprite@76")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:?DrawMarkers@CMiniMapDisplay@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z=@Markers@24")
#pragma comment(linker, "/alternatename:?GFToScreen@NPlayerGui@@YI?AVC2DBoxF@@ABV2@@Z=@Screen@8")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@Player@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Hero@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Place@4")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_main")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@GuiDef@0")
#pragma comment(linker, "/alternatename:@Row@24=?DrawMap@CMiniMapDisplay@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static void* FindNode(const void* map, const char* name);
class CCharString { public: const char* Text; };
namespace std {
template <class A, class B> struct pair { A first; B second; }; template <class T> struct _Rb_tree_node; template <class T> struct _Select1st; template <class T> struct less; template <class T> class allocator;
template <class K, class V, class S, class C, class A> class _Rb_tree { template <class K2> _Rb_tree_node<V>* _M_find(const K2&) const; };
typedef pair<const CCharString, long> TEntry; typedef _Rb_tree<CCharString, TEntry, _Select1st<TEntry>, less<CCharString>, allocator<TEntry> > TTree;
template <> template <> _Rb_tree_node<TEntry>* TTree::_M_find<CCharString>(const CCharString& name) const { return (_Rb_tree_node<TEntry>*)FindNode(this, name.Text); }
}
extern "C" { void* g_main; }
static char g_game[0x40], g_players[4], g_player[4], g_hero[0x100], g_definition[0x980], g_self[0x60], g_info[0x40], g_handle[8], g_box[16]; static void* g_heroNow; static float g_place[3]; static int g_strings, g_sprites, g_sets, g_markers; static const void* g_sprite; static long g_layer, g_graphic, g_front;
static struct { long Links[5]; long Graphic; } g_nodes[2]; static const char* g_asked;
static void* FindNode(const void* map, const char* name) { WANT(map == g_definition + 0x94C && g_strings == 1); g_asked = name; return g_nodes + (strcmp(name, "MINIMAP_PRISONCOURTYARD2") == 0); }
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Player(void* players) { WANT(players == g_players); return g_player; }
extern "C" void* __fastcall Hero(void* player) { WANT(player == g_player); return g_heroNow; }
extern "C" void* __fastcall Place(void* hero) { WANT(hero == g_hero); return g_place; }
extern "C" void* __fastcall GuiDef() { return g_definition; }
extern "C" void* __fastcall Screen(float* out, const void* box) { WANT(box == g_box); for (int i = 0; i < 4; ++i) out[i] = 10.0f + i; return out; }
extern "C" void* __fastcall Sprite(void* self, int, unsigned __int64 id, const float* box, long layer, unsigned long graphic, unsigned long frame, long blend, long interpolation, float a, float b, unsigned long alpha, unsigned long red, unsigned long green, unsigned long blue, unsigned long flags, const float* uv0, const float* uv1)
{
    ++g_sprites; g_sprite = self; g_layer = layer; g_graphic = graphic; WANT(id == 0 && box[0] == 10.0f && box[3] == 13.0f && frame == 0 && blend == 2 && interpolation == 0 && a == 0 && b == 0 && (alpha & 0xff) == 0x66 && (red & 0xff) == 0x80 && (green & 0xff) == 0x80 && (blue & 0xff) == 0x80 && flags == 2);
    WANT(uv0[0] == 0 && uv0[1] == 0 && uv1[0] == 0 && uv1[1] == 0); return self;
}
static void __fastcall Set(void*, int, void* handle, const void* sprite, unsigned long flags) { ++g_sets; WANT(handle == g_handle && sprite == g_sprite && flags == 0xC0 && g_sprites == 1); }
extern "C" void __fastcall Markers(void* self, int, const void* info, const void* box, unsigned long alpha, unsigned long front) { ++g_markers; WANT(self == g_self && info == g_info && box == g_box && (alpha & 0xff) == 0x66 && (front & 0xff) == (unsigned long)g_front && g_sets == 1); }
extern "C" void __fastcall Row(void* self, int, const void* info, const void* box, unsigned long alpha, unsigned long front);
int main()
{
    static void* table[24]; static void* engine = table; int i, hero, graphic, flags, z, y, front; for (i = 0; i < 24; ++i) table[i] = (void*)Never; table[23] = (void*)Set; g_nodes[0].Graphic = 11; g_nodes[1].Graphic = 22;
    static const float heights[4] = { 7.0f, 51.0f, 51.01f, 90.0f }, ys[4] = { 51.5f, 4740.0f, 4740.01f, 6000.0f }; g_main = g_game; At<void*>(g_game, 0x1C) = g_players; At<void*>(g_info, 0x34) = &engine;
    for (hero = 0; hero < 3; ++hero) for (graphic = -1; graphic < 2; ++graphic) for (flags = 0; flags < 16; ++flags) for (z = 0; z < 4; ++z) for (y = 0; y < 4; ++y) for (front = 0; front < 2; ++front) {
        memset(g_self, 0, sizeof g_self); At<void*>(g_self, 4) = g_handle; At<long>(g_self, 0x1C) = graphic * 5; for (i = 0; i < 4; ++i) g_self[0x40 + i] = (char)(flags >> i & 1); g_heroNow = hero ? g_hero : 0; g_hero[0x91] = (char)(hero == 2 ? 0xFF : 0xFE); g_place[0] = 1; g_place[1] = ys[y]; g_place[2] = heights[z];
        g_asked = ""; g_strings = g_sprites = g_sets = g_markers = 0; g_front = front; Row(g_self, 0, g_info, g_box, 0xAAAAAA66, 0xAAAAAA00 | front); bool runs = hero == 1 && graphic == 1, up = z > 1, north = y > 1; int now = flags; long want = 5; const char* asked = "";
        if (runs) { if (flags & 1 && up) { now = now & ~1 | 2; want = 22; asked = "MINIMAP_PRISONCOURTYARD2"; } else if (flags & 2 && !up) { now = now & ~2 | 1; want = 11; asked = "MINIMAP_PRISONCOURTYARD1"; } else if (flags & 4 && !north) now = now & ~4 | 8; else if (flags & 8 && north) now = now & ~8 | 4; }
        WANT(g_sprites == runs && g_sets == runs && g_markers == runs && g_strings == 0 && strcmp(g_asked, asked) == 0); for (i = 0; i < 4; ++i) WANT(g_self[0x40 + i] == (now >> i & 1)); if (runs) WANT(g_graphic == want && At<long>(g_self, 0x1C) == want && g_layer == (front ? 0x44 : 0x47)); else WANT(At<long>(g_self, 0x1C) == graphic * 5);
    }
    printf(g_bad ? "0082be60_TEST FAIL\n" : "0082be60_TEST PASS\n");
    return g_bad ? 1 : 0;
}
