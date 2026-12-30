// Behaviour test for 0x008651B0 CTCCreatureHitNotification::SetHitNotification, linked with the row's object: one more flash at the end of the flashes, made at the present frame: two edges at the side of the creature that faces the attacker, each from the ground to the height of the mesh, a radius to the left and a radius to the right.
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
#include <math.h>
struct SPhysics { char Pad[0x34]; float Radius; }; struct SDef { char Pad[0x5c]; float MeshHeight; };
struct SThing { char Pad[0x60]; SPhysics* Physics; char Pad2[0xc]; SDef* Def; float Position[3]; };
struct SNode { SNode* Next; SNode* Prev; float Top[3], Bottom[3], Time; }; struct SFlash { SNode* List; long Frame; };
struct SComponent { long Table; SThing* Thing; long Pad; SFlash* Start; SFlash* Finish; SFlash* End; };
static long g_frame; static int g_world; extern "C" { long FramesPerSecond; }
static bool Near(float a, float b) { return fabs(a - b) < 0.0001; }
extern "C" void* __fastcall GetPosition(SThing* self) { return self->Position; }
extern "C" void* __fastcall World(void*) { return &g_world; }
extern "C" long __fastcall Frame() { return g_frame; }
extern "C" float* __fastcall Normalise(float* v) { LOG('N', *(long*)&v[2], 0, 0); float n = (float)sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); if (n) { v[0] /= n; v[1] /= n; v[2] /= n; } return v; }
#pragma NAME("?ConstantFPS@CMainGameComponent@@1JA", "_FramesPerSecond")
#pragma NAME("?GetPos@CThing@@QBEABVC3DVector@@XZ", "@GetPosition@4")
#pragma NAME("?GetWorld@CTCBase@@IBEAAVCWorld@@XZ", "@World@4")
#pragma NAME("?GetFrame@CWorld@@SIJXZ", "@Frame@0")
#pragma NAME("?AccurateNormalise@C3DVector@@QAEAAV1@XZ", "@Normalise@4")
extern "C" void __fastcall Notify(SComponent* self, void*, const SThing* attacker);
#pragma NAME("@Notify@12", "?SetHitNotification@CTCCreatureHitNotification@@QAEXABVCThing@@@Z")

int main()
{
    for (int i = 0; i < 120; ++i) {
        SComponent c; memset(&c, 0, sizeof c); SThing me, attacker; SDef def; SPhysics physics; c.Thing = &me; me.Def = &def; me.Physics = &physics; attacker.Def = 0; attacker.Physics = 0;
        for (int j = 0; j < 5; ++j) {
            g_case = i * 10 + j; g_calls = 0; float dx = (float)((i + j) % 5 - 2), dy = (float)((i / 5 + j) % 5 - 2), n = (float)sqrt(dx * dx + dy * dy); int k;
            me.Position[0] = (float)(i % 9 - 4); me.Position[1] = (float)(j - 2); me.Position[2] = (float)(i % 7); attacker.Position[0] = me.Position[0] + dx; attacker.Position[1] = me.Position[1] + dy; attacker.Position[2] = me.Position[2] + 77;
            physics.Radius = (float)(i % 4); def.MeshHeight = (float)(i % 8 + 1); FramesPerSecond = 20 + i % 17; g_frame = i * 5 + j;
            Notify(&c, 0, &attacker);
            CHECK(c.Finish - c.Start == j + 1 && c.Finish <= c.End && g_calls == 1 && IS(0, 'N', 0, 0, 0));      // the way to the attacker is made level before it is normalised
            for (k = 0; k <= j; ++k) CHECK(c.Start[k].Frame == i * 5 + k);
            if (n) { dx /= n; dy /= n; } SNode* head = c.Start[j].List; SNode* node = head->Next; SNode* prev = head;
            for (int side = 1; side >= -1; side -= 2) {
                CHECK(node != head && node->Prev == prev); float x = me.Position[0] + physics.Radius * (dx + side * dy), y = me.Position[1] + physics.Radius * (dy - side * dx);
                CHECK(Near(node->Bottom[0], x) && Near(node->Bottom[1], y) && Near(node->Bottom[2], me.Position[2]) && Near(node->Top[0], x) && Near(node->Top[1], y) && Near(node->Top[2], me.Position[2] + def.MeshHeight) && Near(node->Time, (float)g_frame / FramesPerSecond)); prev = node; node = node->Next;
            }
            CHECK(node == head && head->Prev == prev);
        }
    }
    puts("008651b0_TEST PASS");
    return 0;
}
