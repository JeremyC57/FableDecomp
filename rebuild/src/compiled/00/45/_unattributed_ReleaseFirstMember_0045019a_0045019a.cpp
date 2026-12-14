// _unattributed::ReleaseFirstMember_0045019a() -- call 0x00BFEA14 on the first member when it is set (a release/free helper; owner unknown)
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/45/CActiveFile_OnReadFinished_0045019a.cpp: 14-byte `if (first member) call 0x00BFEA14(member)` (size-optimised: pop ecx); neither the owner nor the callee's class is recoverable from the bytes; the propagated OnReadFinished label is wrong (no vtable, no CFileInstaller caller); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045019A, 14 bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0045019a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$vector@KV?$allocator@K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Inferred: the two Bandit quest vector cleanup sites call this specialization.
// See the paired caller comparison for the distinction between the two releases.
#include "stlport/fable_containers.h"

template std::vector<unsigned long>::~vector();
