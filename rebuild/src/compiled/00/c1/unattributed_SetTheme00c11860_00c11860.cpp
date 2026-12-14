// Leaf: ?SetReverbParameters@CSoundEventManager@@UAE_NABVCReverbParameters@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11860 is slot 35 (+140) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `bool SetReverbParameters(const LHA::CReverbParameters&)` at vftable offset 140; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CEditControlCentre_00c11860::SetTheme(const STheme*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, the 84-byte theme record at +0x82c is copied from the argument (`rep movsd`), the dirty byte at +0x828 set, the member at +0x7d8 updated out of line (@ 0x00C25EA0); returns true
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11860, oracle length 125 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push ebx ; push esi ; push edi ; mov ebx,ecx ; push offset g_lock ; lea ecx,[esp+10h] ; call PKCProtectionInstance::PKCProtectionInstance ; mov esi,[theme] ; lea edi,[ebx+82Ch] ; mov ecx,15h ; rep movsd ; lea ecx,[ebx+7D8h] ; mov dword ptr [esp+1Ch],0 ; mov byte ptr [ebx+828h],1 ; call CView::Update ; lea ecx,[esp+0Ch] ; mov dword ptr [esp+1Ch],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+14h] ; pop edi ; pop esi ; mov al,1 ; pop ebx ; mov fs:[0],ecx ; add esp,14h ; ret 4
// A structure assignment of 21 dwords is the intrinsic block copy. The manifest label is
// propagated; the class is named by address.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


struct STheme_00c11860 {                   // 84 bytes
    long m_values[21];
};

struct CView_00c11860 {
    void Update();                         // 0x00C25EA0
};

struct CEditControlCentre_00c11860 {
    unsigned char _pad[0x7d8];
    CView_00c11860 m_view;                 // +0x7d8
    unsigned char _pad2[0x4f];
    bool m_themeChanged;                   // +0x828
    unsigned char _pad3[3];
    STheme_00c11860 m_theme;               // +0x82c
};

bool CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters& parameters)
{
    CEditControlCentre_00c11860* self = reinterpret_cast<CEditControlCentre_00c11860*>(this);   // the landed layout view of this row
    PKCProtectionInstance lock(&g_lock_0143bb14);
    self->m_theme = *reinterpret_cast<const STheme_00c11860*>(&parameters);   // 84 bytes to +0x82C
    self->m_themeChanged = true;
    self->m_view.Update();
    return true;
}
