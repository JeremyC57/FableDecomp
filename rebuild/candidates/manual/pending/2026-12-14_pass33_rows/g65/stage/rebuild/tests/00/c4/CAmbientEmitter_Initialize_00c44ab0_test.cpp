// Behaviour test for 00c44ab0: src/00c44ab0.cpp copied verbatim (the function body and its same-TU stand-ins), the remaining
// declared callees stubbed below so calls and arguments are observable. CAmbientEmitter::Initialize()
#include <cstdio>
#include <cstring>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
// ---- source (verbatim) ----
// CAmbientEmitter::Initialize() -- take an input snapshot from the cursor's input source, then hand the pointer turn (GetVolume) and the snapshot's pressed state for 0 to the renderer object at the end of the cursor's owner chain
// Leaf: Initialize
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44AB0, 134 bytes (`ret`).
// Callees: the snapshot's two out-of-line part ctors @ 0x00C203A0 (0x1c bytes) / 0x00C20390 (0x10 bytes) (catalog labels
// "CAtmosProcess" / "CNavigationLayer" are propagated), the definition's CAmbientDef::ApplyTo(out, false, false) @ 0x00C383D0
// (returns `out`, `ret 0Ch`), the snapshot's GetPressed(long) @ 0x00C27BC0, CAmbientEmitter::GetVolume @ 0x00C44A90
// (float), the renderer call (float, long) @ 0x00C0B420.
// Names are descriptive (no PDB layout for this CAmbientEmitter). GetPressed returns a 16-bit mask (`or ax,word ptr [esi+4]`):
// declared `long` the pushed result let `mov ecx,esi` sink below the push.
// Shape: one 0x50-byte frame record with an inline ctor (the two part ctors plus integer zero stores sharing edi and
// two 1.0f immediates; the stores after the second part ctor sink below the next call's pushes); the renderer call's
// arguments evaluate right to left (GetPressed, then GetVolume) and the owner chain is fetched last.
#include "libpk/CPKVoiceParams.h"
struct CSnapshotPartA {                     // 0x1c bytes
    unsigned char _body[0x1c];
    CSnapshotPartA();                       // 0x00C203A0
};
struct CSnapshotPartB {                     // 0x10 bytes
    long          a;
    long          b;
    long          c;
    unsigned char d;
    CSnapshotPartB();                       // 0x00C20390
};
struct SInputSnapshot {                     // 0x50 bytes
    CSnapshotPartA m_partA;                 // +0x00
    long           m_1c;                    // +0x1c
    long           m_20;                    // +0x20
    float          m_scaleX;                // +0x24
    float          m_scaleY;                // +0x28
    long           m_2c;                    // +0x2c
    CSnapshotPartB m_partB;                 // +0x30
    long           m_40;                    // +0x40
    short          m_44;                    // +0x44
    long           m_48;                    // +0x48
    long           m_4c;                    // +0x4c
    SInputSnapshot()
        : m_1c(0), m_20(0), m_scaleX(1.0f), m_scaleY(1.0f), m_2c(0), m_40(0), m_44(0), m_48(0), m_4c(0)
    {
    }
    unsigned short GetPressed(long index);  // 0x00C27BC0 (returns the 16-bit pressed mask in ax)
};

struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0
};
struct CCursorRenderer {
    void Render(float turn, unsigned short pressed);  // 0x00C0B420
};
struct CChain3 { unsigned char _pad[0x34]; CCursorRenderer* m_pRenderer; };   // renderer at +0x34
struct CChain2 { unsigned char _pad[4]; CChain3* m_p; };                       // +0x04
struct CChain1 { CChain2* m_p; };
struct CChain0 { CChain1* m_p; };
struct COwner  { CChain0* m_p; };

struct CAmbientEmitter {
    COwner*       m_pOwner;                 // +0x00
    CAmbientDef*  Definition;               // +0x04
    float GetVolume();                  // 0x00C44A90
    void Initialize();
};

void CAmbientEmitter::Initialize()
{
    SInputSnapshot snapshot;
    Definition->ApplyTo(reinterpret_cast<CPKVoiceParams&>(snapshot), false, false);
    m_pOwner->m_p->m_p->m_p->m_p->m_pRenderer->Render(GetVolume(), snapshot.GetPressed(0));
}

// ---- stubs and driver ----

static int g_partA = 0, g_partB = 0;
CSnapshotPartA::CSnapshotPartA() { ++g_partA; }
CSnapshotPartB::CSnapshotPartB() { ++g_partB; a = b = c = 0; d = 0; }
static SInputSnapshot* g_snap = 0; static long g_sa = -1, g_sb = -1;
CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& params, bool a, bool b) { SInputSnapshot& out = reinterpret_cast<SInputSnapshot&>(params); g_snap = &out; g_sa = a; g_sb = b; out.m_44 = 0x5; return params; }
static long g_pressIndex = -1;
unsigned short SInputSnapshot::GetPressed(long index) { g_pressIndex = index; return (unsigned short)(m_44 | 0x100); }
static int g_turnCalls = 0;
float CAmbientEmitter::GetVolume() { ++g_turnCalls; return 0.75f; }
static float g_turn = 0; static unsigned short g_pressed = 0; static CCursorRenderer* g_renderer = 0;
void CCursorRenderer::Render(float turn, unsigned short pressed) { g_renderer = this; g_turn = turn; g_pressed = pressed; }
int main()
{
    static CCursorRenderer renderer; static CChain3 c3; c3.m_pRenderer = &renderer; static CChain2 c2; c2.m_p = &c3;
    static CChain1 c1; c1.m_p = &c2; static CChain0 c0; c0.m_p = &c1; static COwner owner; owner.m_p = &c0;
    static CAmbientDef input; CAmbientEmitter cursor; cursor.m_pOwner = &owner; cursor.Definition = &input;
    cursor.Initialize();
    CHECK(g_partA == 1 && g_partB == 1); CHECK(g_snap != 0); CHECK(g_sa == 0 && g_sb == 0); CHECK(g_pressIndex == 0);
    CHECK(g_turnCalls == 1); CHECK(g_renderer == &renderer); CHECK(g_turn == 0.75f); CHECK(g_pressed == 0x105);
    if (fails == 0) printf("00c44ab0_TEST PASS\n"); else printf("00c44ab0_TEST FAIL\n");
    return fails;
}