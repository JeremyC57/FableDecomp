// Leaf: ?SetListenerSpatialData@CSoundEventManager@@UAEXABVCVector@LHA@@00@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10FE0 is slot 12 (+48) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetListenerSpatialData(const LHA::CVector&, const LHA::CVector&, const LHA::CVector&)` at vftable offset 48; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CPhysicalPrimitiveMesh_00c10fe0::SetFrame(const C3DVector*, const C3DVector*, const C3DVector*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the three vector arguments are copied to frame locals (three-float constructors: x as a dword, y and z through the x87 stack) and passed by reference to the out-of-line update (@ 0x00C10E50)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C10FE0, oracle length 178 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,2Ch ; push esi ; mov esi,ecx ; push offset g_lock ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov eax,[a] ; fld dword ptr [eax+8] ; mov dword ptr [esp+38h],0 ; fld dword ptr [eax+4] ; mov eax,[eax] ; fstp dword ptr [esp+28h] ; mov [esp+24h],eax ; mov eax,[b] ; mov ecx,[eax] ; fstp dword ptr [esp+2Ch] ; fld dword ptr [eax+8] ; mov [esp+18h],ecx ; fld dword ptr [eax+4] ; mov eax,[c] ; mov edx,[eax] ; fstp dword ptr [esp+1Ch] ; lea ecx,[esp+18h] ; fstp dword ptr [esp+20h] ; mov [esp+0Ch],edx ; fld dword ptr [eax+8] ; lea edx,[esp+24h] ; fld dword ptr [eax+4] ; lea eax,[esp+0Ch] ; push eax ; fstp dword ptr [esp+14h] ; push ecx ; push edx ; fstp dword ptr [esp+20h] ; mov ecx,esi ; call Update ; ...
// The three-argument sibling of the position setter landed at 0x00C110A0. The manifest label
// is propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14


struct C3DVector_00c10fe0 {
    float x, y, z;
    C3DVector_00c10fe0(float X, float Y, float Z) : x(X), y(Y), z(Z) { }
};

struct CPhysicalPrimitiveMesh_00c10fe0 {
    void Update(const C3DVector_00c10fe0& a, const C3DVector_00c10fe0& b, const C3DVector_00c10fe0& c);   // 0x00C10E50
};

void CSoundEventManager::SetListenerSpatialData(const LHA::CVector& a, const LHA::CVector& b, const LHA::CVector& c)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    C3DVector_00c10fe0 first(a.X, a.Y, a.Z);
    C3DVector_00c10fe0 second(b.X, b.Y, b.Z);
    C3DVector_00c10fe0 third(c.X, c.Y, c.Z);
    reinterpret_cast<CPhysicalPrimitiveMesh_00c10fe0*>(this)->Update(first, second, third);
}
