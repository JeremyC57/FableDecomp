// CCountedPointer<CASoundManager>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the sound manager's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCASoundManager@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A6C00, 11 bytes: `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: it is stored as the count block's DeleteFunc (`mov [eax+4], 0x009A6C00` at 0x009A7320, inside Reset 0x009A72D0, its only reference).
// Name (NFB9 2026-12-08, run dd2_snd; was the behavioural extern "C" DeleteIfSet / gapscan sub_009a6c00): DESCRIPTIVE (rebuild/oracles/descriptive_names.tsv).
//   No PDB names this instantiation: the sound module is absent from Ego_r.pdb / FableWin.pdb / Ego_d. Basis: the member is the shared
//   CCountedPointer<T>::DeleteData (Ego_r / FableWin spell every other instantiation ?DeleteData@?$CCountedPointer@V<T>@@@@SIXPAX@Z; same 11-byte
//   virtual-delete body as FableWin's DeleteData<CResourceBank> 0x00991E00); T = CASoundManager: the pointer is CSystemManager +0x7C (retail-only member,
//   engine/CSystemManager.h RetailSoundManager007C, already CCountedPointer<CASoundManager>), set by CSystemManager::Initialise 0x009A6610 with
//   `new CSoundManagerLH` (ctor 0x00A3EF00); retail RTTI names the classes (vtable 0x0129A574 CASoundManager, 0x0129D2C4 CSoundManagerLH : CASoundManager),
//   and the counted pointers of CSystemManager hold the base interface type (Ego_r PInputManager CCountedPointer<CInputManager> holding a new CInputManagerDX).
//   CSoundManagerLH gives the same bytes (single inheritance, slot-0 deleting destructor); the base is retail's style and the landed member's spelling.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on a polymorphic T; the explicit instantiation emits the COMDAT.
#include "engine/CASoundManager.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CASoundManager>::DeleteData(void*);
