// Links the row object: NPlayerGui::CDrawQuestInfo::DrawOracleSymbols hands one sprite for each oracle symbol to the engine, from the anchored position on in steps of the offset.
#include <stdio.h>
#include <string.h>
class CPlayerGuiDef; class CEnginePrimitivePrepareInfo; class CPlayerGui;
class C2DVector { public: C2DVector() {} C2DVector(float x, float y) : X(x), Y(y) {} float X, Y; };
enum EEngine2DLayer { L0 }; enum EEnginePrimitiveBlendMode { B0 }; enum EEngineInterpolationSet { I0 };
template<class T> class CCountedPointer { public: T* Object; };
template<class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; public: static void Set(void* p) { PClass.Object = (T*)p; } };
template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
template class CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
class CPlayerGui { public: static const CPlayerGuiDef& __fastcall PeekGuiDef(); };
class CEnginePrimitiveHandle { public: unsigned long words[2]; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { public: void resize(unsigned int n); }; }
struct Sprite { long type, set; unsigned char channels[4]; float box[4]; long layer; unsigned long bank, frame; float start, end; long blend; unsigned char b, g, r, a; unsigned char isPos, pad[3]; unsigned long flags; void* texture; float uv[4]; };
static unsigned long g_draw[24], g_def[0x600 / 4]; static CEnginePrimitiveHandle g_handles[8]; static int g_bad, g_resizes, g_count, g_defs; static Sprite g_sprites[8]; static const void* g_targets[8];
typedef unsigned char Byte;
class CEnginePrimitive2DSprite { public: Sprite s;
    CEnginePrimitive2DSprite(unsigned __int64 id, const C2DVector& pos, EEngine2DLayer layer, unsigned long bank, unsigned long frame, EEnginePrimitiveBlendMode blend, EEngineInterpolationSet set, float start, float end,
        Byte a, Byte r, Byte g, Byte b, unsigned long flags, const C2DVector& uvStart, const C2DVector& uvEnd); };
CEnginePrimitive2DSprite::CEnginePrimitive2DSprite(unsigned __int64 id, const C2DVector& pos, EEngine2DLayer layer, unsigned long bank, unsigned long frame, EEnginePrimitiveBlendMode blend, EEngineInterpolationSet set, float start, float end,
    Byte a, Byte r, Byte g, Byte b, unsigned long flags, const C2DVector& uvStart, const C2DVector& uvEnd)
{
    memset(&s, 0, sizeof s); if (id != 0) ++g_bad; s.type = 0x22; s.set = set; s.box[0] = s.box[2] = pos.X; s.box[1] = s.box[3] = pos.Y; s.layer = layer; s.bank = bank; s.frame = frame; s.start = start; s.end = end; s.blend = blend;
    s.a = a; s.r = r; s.g = g; s.b = b; s.isPos = 1; s.flags = flags; s.uv[0] = uvStart.X; s.uv[1] = uvStart.Y; s.uv[2] = uvEnd.X; s.uv[3] = uvEnd.Y;
}
static float* const g_place = (float*)&g_def[0x594 / 4];
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { ++g_defs; return *(const CPlayerGuiDef*)g_def; }
template<class T, class A> void std::vector<T, A>::resize(unsigned int n) { if ((void*)this != &g_draw[17]) ++g_bad; g_resizes = g_resizes * 10 + n; g_draw[17] = (unsigned long)g_handles; g_draw[18] = (unsigned long)(g_handles + n); }
template class std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >;
namespace NPlayerGui { C2DVector __fastcall GFAnchorToTopRight(const C2DVector& pos) { if ((void*)&pos != g_place) ++g_bad; return C2DVector(pos.X + 1000, pos.Y); }
class CDrawQuestInfo { public: void DrawOracleSymbols(const CEnginePrimitivePrepareInfo& info); }; }
struct Engine {
#define SLOTS(n) virtual void a##n() {} virtual void b##n() {} virtual void c##n() {} virtual void d##n() {}
    SLOTS(0) SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) virtual void a5() {} virtual void b5() {} virtual void c5() {}
    virtual void Set(const void* handle, const Sprite& sprite, unsigned long flags) { if (flags != 0xc0) ++g_bad; g_targets[g_count] = handle; g_sprites[g_count++] = sprite; }
};
#define CHECK(x) if (!(x)) { printf("0064f6dc_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CHECK(sizeof(Sprite) == 0x54)
    unsigned long node[5][3], info[32]; Engine engine; float gui[0x2a4 / 4]; int i;
    for (i = 0; i < 5; ++i) { node[i][0] = (unsigned long)node[(i + 1) % 5]; node[i][1] = (unsigned long)node[(i + 4) % 5]; node[i][2] = 700 + i; }
    unsigned long empty[3]; empty[0] = empty[1] = (unsigned long)empty;
    memset(info, 0, sizeof info); info[0x34 / 4] = (unsigned long)&engine; gui[0x2a0 / 4] = 0.5f; CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Set(gui);
    g_place[0] = -30; g_place[1] = 20; g_place[2] = 4; g_place[3] = 32;
    NPlayerGui::CDrawQuestInfo* self = (NPlayerGui::CDrawQuestInfo*)g_draw; const CEnginePrimitivePrepareInfo& prepare = *(const CEnginePrimitivePrepareInfo*)info;
    unsigned char& drawing = ((unsigned char*)g_draw)[0x18];
    g_draw[16] = (unsigned long)empty; self->DrawOracleSymbols(prepare);        // no symbols
    CHECK(drawing == 0 && g_defs == 0 && g_resizes == 0 && g_count == 0)
    g_draw[16] = (unsigned long)node[0]; self->DrawOracleSymbols(prepare);
    CHECK(drawing == 1 && g_defs == 1 && g_resizes == 4 && g_count == 4)
    for (i = 0; i < 4; ++i) {
        const Sprite& s = g_sprites[i]; float x = 970.0f + 4 * i, y = 20.0f + 32 * i;
        CHECK(g_targets[i] == &g_handles[i])
        CHECK(s.type == 0x22 && s.set == 0 && s.channels[0] == 0 && s.channels[1] == 0 && s.channels[2] == 0 && s.isPos == 1 && s.texture == 0)
        CHECK(s.box[0] == x && s.box[1] == y && s.box[2] == x && s.box[3] == y)
        CHECK(s.layer == 74 && s.bank == (unsigned long)(701 + i) && s.frame == 0 && s.start == 0 && s.end == 0 && s.blend == 2 && s.flags == 2)
        CHECK(s.a == 127 && s.r == 255 && s.g == 255 && s.b == 255 && s.uv[0] == 0 && s.uv[1] == 0 && s.uv[2] == 0 && s.uv[3] == 0)
    }
    node[0][0] = (unsigned long)node[4]; gui[0x2a0 / 4] = 1.0f; g_count = g_resizes = 0; self->DrawOracleSymbols(prepare);
    CHECK(g_count == 1 && g_resizes == 1 && g_sprites[0].a == 255 && g_sprites[0].bank == 704 && g_sprites[0].box[1] == 20 && g_bad == 0)
    printf("0064f6dc_TEST PASS\n");
    return 0;
}
