// CFader::SetFadeOutTime(float time) -- the per-update fade-out step (+0x48): the whole range at once when the time is shorter than one update period, else period / time
// Leaf: ?SetFadeOutTime@CFader@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E50, 35 bytes (`ret 4`)
// Callers: the constructor 0x00C26010 (250) and CSoundEventManager::SetReverbFadeDownTimeMS 0x00C117F0. The twin of SetFadeInTime 0x00C25E20.
// Descriptive name (libpk has no PDB or RTTI); basis in rebuild/oracles/descriptive_names.tsv. CFader here is the libpk fader of libpk/CFader.h, not the
//   script class of that name in the PDBs.
// Shape: the function stands in one source file with the constructor 0x00C26010. The constructor calls the three setters without loading ecx again, and VC7.1 does
//   that only when their bodies stand strongly in the same file; a declaration or a pick-any copy adds the reloads. So the row takes it from that file (Option S).
#include "../src/compiled/00/c2/CFader_CFader_00c26010.cpp"
