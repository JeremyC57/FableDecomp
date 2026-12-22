// CCountedPointer<NPlayerGui::CMultiStatBar>::reset(CMultiStatBar*) -- the lower-case spelling, forwards to Reset
// Leaf: ?reset@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@QAEXPAVCMultiStatBar@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004453E0.
// Identity: FableWin.pdb has the name; in FableWin reset(T*) of each CCountedPointer is the wrapper that only calls Reset(T*), here 0x00445270.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "engine/CCountedPointer.h"

namespace NPlayerGui { class CMultiStatBar; }
template void CCountedPointer<NPlayerGui::CMultiStatBar>::reset(NPlayerGui::CMultiStatBar*);
