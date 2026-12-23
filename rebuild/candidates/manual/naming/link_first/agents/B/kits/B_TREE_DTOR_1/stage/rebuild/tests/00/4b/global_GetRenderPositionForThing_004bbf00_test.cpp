// 0x004BBF00 GetRenderPositionForThing: the row's function on the real CThing / CTCPhysicsBase layouts; slot 79 (GetRenderZOffset) is a recording member
#include "../src/compiled/00/4b/global_GetRenderPositionForThing_004bbf00.cpp"
#include <stdio.h>
static int g_calls;
struct SOffset { float Get(float t) const { ++g_calls; return 8.0f * t; } };
static bool Is(const C3DVector& v, float x, float y, float z) { return v.X == x && v.Y == y && v.Z == z; }
int main()
{
    void* table[128] = { 0 }; float body[0x400 / 4] = { 0 }; unsigned char thing[0x200] = { 0 };
    float (SOffset::*get)(float) const = &SOffset::Get; table[79] = *(void**)&get;
    *(void***)body = table;
    body[0x0C / 4] = 10.0f; body[0x10 / 4] = 20.0f; body[0x14 / 4] = 30.0f;       // Position
    body[0x18 / 4] = 0.0f; body[0x1C / 4] = 4.0f; body[0x20 / 4] = 6.0f;          // OldPosition
    *(void**)(thing + 0x60) = body; thing[0x10] = 1;
    const CThing& t = *(const CThing*)thing;
    bool ok = Is(CallGetRenderPositionForThing(t, 1.0f), 10.0f, 20.0f, 30.0f) && Is(CallGetRenderPositionForThing(t, 0.5f), 5.0f, 12.0f, 18.0f) && g_calls == 0;
    thing[0x10] = 2;                                                              // a creature
    ok = ok && Is(CallGetRenderPositionForThing(t, 0.5f), 5.0f, 12.0f, 22.0f) && g_calls == 1;
    printf(ok ? "004bbf00_TEST PASS\n" : "004bbf00_TEST FAIL\n");
    return ok ? 0 : 1;
}
