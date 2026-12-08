// CCountedPointer<CASoundManager>::Reset(CASoundManager* data) -- drop the current share (destroying the sound manager on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCASoundManager@@@@QAEXPAVCASoundManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A72D0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x009A6C00.
// Name (NFB9 2026-12-08, run dd2_snd; was the stand-in CCountedPointer_009a6c00::Reset with a local count-block model): DESCRIPTIVE
//   (rebuild/oracles/descriptive_names.tsv), the PDB spelling of CCountedPointer<T>::Reset for T = CASoundManager (basis on 0x009A6C00's row).
//   Retail callers: CSystemManager::Initialise 0x009A6610 (0x009A68D5, `PSoundManager.Reset(new CSoundManagerLH(init.SoundManagerInit, ExclusiveMode))`)
//   and the `jmp` 0x009A74F0.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 / 0x00AECCC0 recipe). The DeleteData COMDAT this TU instantiates is 0x009A6C00's body.
#include "engine/CASoundManager.h"
#include "engine/CCountedPointer.h"

template void CCountedPointer<CASoundManager>::Reset(CASoundManager*);
