// Behaviour test for 0x0075AEC0 CTCPhysicsRigidBody::Move(): links the row's object. Its callees are defined here and check their arguments: the simulated time is
// 1 / ConstantFPS, the facing set is (row Z, row Y) of the orientation, the new position is the mass centre less the turned body-space offset.
#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?GetPositionMatrixFromRHSet@C3DMeshObject@@SI?AVCMatrix3x4@@ABVCRightHandedSet@@@Z=@GetMatrix@8")
#pragma comment(linker, "/alternatename:?Simulate@CTCPhysicsRigidBody@@AAEXM@Z=@Simulate@12")
#pragma comment(linker, "/alternatename:@MoveRow@4=?Move@CTCPhysicsRigidBody@@UAEXXZ")

struct V { float X, Y, Z; };
struct Set { V Up, Forward; };
struct Body { void** vft; char pad04[0xD8 - 4]; V cmBody; char padE4[0xF0 - 0xE4]; V cmPos; float m[12]; char rest[0x40]; };
extern "C" void __fastcall MoveRow(Body* self);
extern "C" long g_fps = 25;
static int g_bad, g_step; static float g_time; static Set g_set; static V g_pos; static Body g_body; static void* g_vt[96];
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
extern "C" {
void __fastcall Simulate(Body* self, int, float time) { WANT(self == &g_body && g_step++ == 0); g_time = time; g_body.m[3] += 1.0f; }   // changes row Y: Move must read it afterwards
float* __fastcall GetMatrix(float* out, const Set* set)
{ WANT(g_step++ == 2 && memcmp(set, &g_set, sizeof g_set) == 0); for (int i = 0; i < 12; ++i) out[i] = (float)(i + 1); return out; }
}
static void __fastcall SetRHSet(Body* self, int, const Set* set) { WANT(self == &g_body && g_step++ == 1); g_set = *set; }
static void __fastcall SetPosition(Body* self, int, const V* pos) { WANT(self == &g_body && g_step++ == 3); g_pos = *pos; }
static void __fastcall NotASlot(void*) { ++g_bad; }
int main()
{
    for (int fps = 25; fps <= 60; fps += 35) {
        for (int i = 0; i < 96; ++i) g_vt[i] = (void*)NotASlot;
        g_vt[30] = (void*)SetPosition; g_vt[75] = (void*)SetRHSet;
        memset(&g_body, 0, sizeof g_body); g_body.vft = g_vt; g_fps = fps; g_step = 0;
        V b = { 1, 2, 3 }, p = { 100, 200, 300 }; g_body.cmBody = b; g_body.cmPos = p;
        for (int k = 0; k < 12; ++k) g_body.m[k] = 10.0f + k;
        MoveRow(&g_body);
        WANT(g_step == 4 && Near(g_time, fps == 25 ? 0.04f : 0.0166667f));
        WANT(g_set.Up.X == 16 && g_set.Up.Y == 17 && g_set.Up.Z == 18 && g_set.Forward.X == 14 && g_set.Forward.Y == 14 && g_set.Forward.Z == 15);
        WANT(Near(g_pos.X, 100 - 30.0f) && Near(g_pos.Y, 200 - 36.0f) && Near(g_pos.Z, 300 - 42.0f));     // (1,2,3) by rows (1,2,3) (4,5,6) (7,8,9)
        WANT(g_body.cmBody.X == 1 && g_body.cmBody.Y == 2 && g_body.cmBody.Z == 3);
    }
    printf(g_bad ? "0075aec0_TEST FAIL\n" : "0075aec0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
