// Behaviour test for 0x004BFE20 NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect, linked with the row's object: the effect of the owner is erased, before that also from what the thing carries (weapons only when the effect says so); in every case the thing goes on the render list and reason 4 is set.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SNode { long Colour; SNode* Parent; SNode* Left; SNode* Right; void* Key; struct SEffect* Effect; long Priority; char EffectsCarriedItems, EffectsWeapons, Pad[2]; };      // 0x20 bytes
struct SEffect { void** Table; long Count; };
struct STree { SNode* Header; unsigned int Count; };
struct SRow { long Type; void* TC; };
struct SThing { char Head[0x20]; unsigned long Bits[5]; char Middle[0x10]; SRow* First; SRow* Last; SRow* End; SRow Row[2]; };      // the bits of the TCs +0x20, their table +0x44
struct SAppearance { void* Table; SThing* ParentThing; long A; STree Effects; char Middle[0x44]; unsigned char Reasons; };          // +0x04, +0x0c, +0x58
struct SThings { SThing** Start; SThing** Finish; SThing** End; };
static int g_carrying, g_carried; static SThing g_thing[6]; static SThing* g_things[6]; static SAppearance g_look[6]; static SNode g_header[6], g_node[6];
static void Set(SThing& t, SAppearance& a, SNode& header, SNode& node, void* key)
{
    memset(&t, 0, sizeof t); memset(&a, 0, sizeof a); memset(&header, 0, sizeof header); memset(&node, 0, sizeof node);
    t.Bits[2] = 1u << (0x5b - 64); t.Row[1].Type = 0x5b; t.Row[1].TC = &a; t.Row[0].Type = 1; t.First = t.Row; t.Last = t.End = t.Row + 2;
    a.ParentThing = &t; a.Effects.Header = &header; a.Effects.Count = 1; a.Reasons = 0x11; header.Parent = header.Left = header.Right = &node; node.Parent = &header; node.Key = key;
}
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall GetAllCarried(void* self, void*, SThings* to) { LOG('G', self, to->Start, to->Finish); if (g_carried) { to->Start = g_things; to->Finish = to->End = g_things + g_carried; } }
#pragma NAME("?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z", "@GetAllCarried@12")
extern "C" void __fastcall Erase(STree* self, void*, SNode* place) { LOG('E', self, place, 0); }
#pragma NAME("?erase@?$_Rb_tree@PAXU?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Select1st@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@U?$_Nonconst_traits@U?$pair@QAXUCMeshEffectPriorityEntry@CTCGraphicAppearance@NGraphicAppearance@@@std@@@2@@2@@Z", "@Erase@12")
extern "C" void __fastcall AddToRenderList(SThing* self) { LOG('A', self, 0, 0); }
#pragma NAME("?AddToRenderList@CThing@@QAEXXZ", "@AddToRenderList@4")
extern "C" void __fastcall ClearMeshEffect(SAppearance* self, void*, void* owner);
#pragma NAME("@ClearMeshEffect@12", "?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z")

int main()
{
    int owner, stranger;
    for (int mode = 0; mode < 48; ++mode) {
        g_case = mode; g_calls = 0; int i, k = 0; bool present = (mode & 1) != 0, items = (mode & 2) != 0, weapons = (mode & 4) != 0, carrier = (mode & 8) != 0; g_carried = mode / 16 * 2;
        SThing me; SAppearance mine; SNode header, node; Set(me, mine, header, node, present ? (void*)&owner : &stranger); node.EffectsCarriedItems = items; node.EffectsWeapons = weapons;
        if (carrier) { me.Bits[2] |= 1 << (0x46 - 64); me.Row[0].Type = 0x46; me.Row[0].TC = &g_carrying; }
        for (i = 0; i < 6; ++i) {                                       // carried things: with and without looks, every second pair a weapon
            Set(g_thing[i], g_look[i], g_header[i], g_node[i], &owner); g_things[i] = g_thing + i;
            if (i % 3 == 2) g_thing[i].Bits[2] &= ~(1u << (0x5b - 64)); if (i % 2) g_thing[i].Bits[2] |= 1 << (0x48 - 64);
        }
        ClearMeshEffect(&mine, 0, &owner);
        if (present && items && carrier) {
            CHECK(IS(k, 'G', &g_carrying, 0, 0)); ++k;
            for (i = 0; i < g_carried; ++i) {
                bool goes = (weapons || i % 2 == 0) && i % 3 != 2;
                if (goes) { CHECK(IS(k, 'E', &g_look[i].Effects, &g_node[i], 0)); ++k; CHECK(IS(k, 'A', g_thing + i, 0, 0)); ++k; }
                CHECK(g_look[i].Reasons == (goes ? 0x15 : 0x11));
            }
            if (g_carried) { CHECK(IS(k, 'F', g_things, 0, 0)); ++k; }
        }
        if (present) { CHECK(IS(k, 'E', &mine.Effects, &node, 0)); ++k; }
        CHECK(IS(k, 'A', &me, 0, 0) && g_calls == k + 1 && mine.Reasons == 0x15);
    }
    puts("004bfe20_TEST PASS");
    return 0;
}
