// Behaviour test for 0x00829D20 CMiniMapDisplay::IsThingAsPosBeingDrawn: links the row's object. The courtyard maps part at the height 51, the two maps of Headsman's Hill at y 4740; a thing at the edge itself belongs to the lower courtyard and to the south.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??0CEnginePrimitive2DSprite@@QAE@_KABVC2DBoxF@@W4EEngine2DLayer@@KKW4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEKABVC2DVector@@5@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?DrawMarkers@CMiniMapDisplay@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z=_Never")
#pragma comment(linker, "/alternatename:?GFToScreen@NPlayerGui@@YI?AVC2DBoxF@@ABV2@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Never")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=_Never")
#pragma comment(linker, "/alternatename:@Row@12=?IsThingAsPosBeingDrawn@CMiniMapDisplay@@QBE_NABVC3DVector@@@Z")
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
static void* FindNode(const void*, const char*) { Never(); return 0; }
extern "C" bool __fastcall Row(const void* self, int, const float* position);
int main()
{
    static const float heights[5] = { 0.0f, 50.9999f, 51.0f, 51.0001f, 300.0f }, ys[5] = { -5.0f, 4739.99f, 4740.0f, 4740.01f, 9000.0f }; static char self[0x50]; int flags, z, y, k;
    for (flags = 0; flags < 16; ++flags) for (z = 0; z < 5; ++z) for (y = 0; y < 5; ++y) {
        for (k = 0; k < 4; ++k) self[0x40 + k] = (char)(flags >> k & 1); float position[3] = { 51.5f, ys[y], heights[z] }; bool upper = z > 2, north = y > 2;
        WANT(Row(self, 0, position) == !(self[0x40] && upper || self[0x41] && !upper || self[0x42] && !north || self[0x43] && north));
    }
    printf(g_bad ? "00829d20_TEST FAIL\n" : "00829d20_TEST PASS\n");
    return g_bad ? 1 : 0;
}
