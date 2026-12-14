// _unattributed::ReleaseFirstMember_004cffb0() -- call 0x00BFEA14 on the first member when it is set (a release/free helper; owner unknown)
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/4c/CActiveFile_OnReadFinished_004cffb0.cpp: 14-byte `if (first member) call 0x00BFEA14(member)` (size-optimised: pop ecx); neither the owner nor the callee's class is recoverable from the bytes; the propagated OnReadFinished label is wrong (no vtable, no CFileInstaller caller); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CFFB0, 14 bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004cffb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$_Rb_tree_base@KV?$allocator@K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// The original DebugCycleThroughSpeech Main owns a std::set<unsigned long>.
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_SET
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree_base<unsigned long, std::allocator<unsigned long> >::~_Rb_tree_base();
