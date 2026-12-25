// CSoundEmitterLH::~CSoundEmitterLH() -- the user destructor: reset the class vtable, stop every active sound (StopAllSamples), destroy the active-sound list (out-of-line clear, then the sentinel node freed), then ~CBaseClass
// Leaf: ??1CSoundEmitterLH@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAC4F0, 49 bytes, thiscall, tail `jmp ~CBaseClass`.
// Identity (proven): vtable 0x0129E6EC stored first (RTTI .?AVCSoundEmitterLH@@ : CASoundEmitter : CBaseClass); its slot-0
//   `??_G` 0x00AACEA0 (landed) expands the same body; the landed clear() 0x00AACC60 names this row as the destructor that
//   clears this+0x14. CSoundEmitterLH is a TLC class absent from both PDBs: the class name is RTTI's, the destructor
//   spelling follows from the virtual ~CBaseClass. No callers (the ??_G has its own copy). The catalog label
//   "CTCInventoryItem::OnDie" is propagated.
// Callees: CSoundEmitterLH::StopAllSamples 0x00AAC2E0 (vtable slot 10, called directly as every virtual is inside a destructor;
//   descriptive name -- no PDB -- kept in the spelling the landed ??_G 0x00AACEA0 binds), std::_List_base<CCountedPointer<
//   CSoundEmitterLH::CActiveSound> >::clear 0x00AACC60 (landed leaf), free 0x00BFEA14 (the node allocator's deallocate),
//   CBaseClass::~CBaseClass 0x0099A2E0.
// Shape: `virtual ~CSoundEmitterLH() { StopAllSamples(); }` out of line; ActiveSounds is the real STLport 4.6 list: `~list() {}`
//   inline, ~_List_base inline (clear() out of line, then the null-tested sentinel free through edi); CASoundEmitter
//   declares no destructor (no 0x0129E684 store), so the tail is ~CBaseClass.
// Layout: the landed ctors 0x00AAC530 / 0x00AAC580: manager +0x04, position +0x08, ActiveSounds +0x14 (4-byte STLport
//   list), three flag bytes +0x18..+0x1A, emitter id +0x1C (member names descriptive: no PDB).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the class comes from engine/CSoundEmitterLH.h.
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#include "engine/CSoundEmitterLH.h"

CSoundEmitterLH::~CSoundEmitterLH()
{
    StopAllSamples();
}
