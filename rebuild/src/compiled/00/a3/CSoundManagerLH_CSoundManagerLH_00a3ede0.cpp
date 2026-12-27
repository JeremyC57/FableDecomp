// CSoundManagerLH::~CSoundManagerLH() -- Lionhead-audio sound manager destructor: restore the CSoundManagerLH vtable, clear the base bank map, shut the sound system down (its slot 13, pointer cleared), then the members (name map, name-pair map, sound list) and the CASoundManager base
// Leaf: ??1CSoundManagerLH@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3EDE0, 104 bytes, thiscall, tail `jmp ??1CASoundManager@@UAE@XZ` (0x00991880).
// Identity (proven): stores vtable 0x0129D2C4 first (RTTI .?AVCSoundManagerLH@@ : CASoundManager : CBaseClassNonCopyable : CBaseClass);
//   sole caller is that vtable's slot-0 scalar deleting destructor 0x00A41A50 (call at 0x00A41A53); the tail is the base destructor
//   ~CASoundManager 0x00991880 (chunk 668). The catalog label CIconText::ClearIcons is propagated from a masked twin. The sound
//   module is in neither PDB: class names are RTTI's, the members follow the retail constructor 0x00A3EF00 and the landed
//   CSoundManagerLH slots (system +0x40, sound list +0x4C, emitter id +0x50, name-pair map +0x54 = FindByNamePair 0x00A3EE50,
//   name map +0x64 = FindByName 0x00A3ED30, vector +0x74 = vfunc_52 0x00A41800), descriptive where no name exists.
// Callees: CASoundManager 0x009918F0 (erases every Banks entry: `Banks.Data.erase(begin, end)` via 0x00993030; also called by
//   CMainGameComponent::Shutdown 0x00417641 and CNewFrontendGameComponent::Shutdown 0x0042EC25; descriptive name), the sound
//   system's slot 13 (+0x34), ~CCharString 0x0099EAE0, free 0x00BFEA14, STLport ~vector<pair<pair<CCharString, CCharString>,
//   CSoundBankLH*> > 0x00A40BD0, STLport ~_List_base<CSoundObjectLH*> 0x00A3FF60, ~CASoundManager 0x00991880.
// Layout: CASoundManager as the landed 0x00991880 model (Banks CVectorMap<long, CSoundBankRecord> +0x30..+0x3F); CSoundManagerLH:
//   m_pSoundSystem +0x40, m_pMain +0x44, m_48 +0x48, Sounds (STLport list, 4 bytes) +0x4C, m_nextEmitterID +0x50, NamePairMap
//   CVectorMap<pair<CCharString, CCharString>, CSoundBankLH*> +0x54 (Dirty +0x61), NameMap CVectorMap<CCharString, CSoundBankLH*>
//   +0x64 (Dirty +0x71), m_vector C3DVector +0x74.
// Shape: a user destructor (vtable store) whose body clears the base banks and releases the system pointer; the members'
//   implicit destructors follow in reverse order. The real STLport 4.6 text decides the per-member inlining exactly as retail:
//   NameMap's ~vector (pair<CCharString, T*>: one ~CCharString per element) expands inline, NamePairMap's ~vector (two strings
//   per element) stays the out-of-line COMDAT 0x00A40BD0, and the list's ~_List_base (clear() defined out of class as in _list.c)
//   stays the out-of-line COMDAT 0x00A3FF60.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the class comes from engine/CSoundManagerLH.h with its 54 slots.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#include "engine/CSoundManagerLH.h"

CSoundManagerLH::~CSoundManagerLH()
{
    CloseAllBanks();
    if (SoundSystem) {
        SoundSystem->DeleteMe();
        SoundSystem = 0;
    }
}
