// CFader::SetTailWaitTime(float time) -- sets how long the output has to stay silent before the tail is over (+0x40)
// Leaf: ?SetTailWaitTime@CFader@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E80, 10 bytes: mov eax,[esp+4] ; mov [ecx+40h],eax ; ret 4
// Evidence: CSoundEventManager::SetReverbTailWaitTimeMS 0x00C11710 (LHA::CEngine slot 32 in Ego_r and FableWin) hands its argument to it, and IsTailOver
//   0x00C25DE0 compares the value with the silent time. The constructor 0x00C26010 sets 250. The former name SetMaxRate had no such basis.
// Descriptive name (libpk has no PDB or RTTI); basis in rebuild/oracles/descriptive_names.tsv. CFader here is the libpk fader of libpk/CFader.h, not the
//   script class of that name in the PDBs.
// Shape: the function stands in one source file with the constructor 0x00C26010. The constructor calls the three setters without loading ecx again, and VC7.1 does
//   that only when their bodies stand strongly in the same file; a declaration or a pick-any copy adds the reloads. So the row takes it from that file (Option S).
#include "../src/compiled/00/c2/CFader_CFader_00c26010.cpp"
