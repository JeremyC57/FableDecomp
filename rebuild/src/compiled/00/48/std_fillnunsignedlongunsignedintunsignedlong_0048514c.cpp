// std::fill_n<unsigned long*, unsigned int, unsigned long>(unsigned long*, unsigned int, const unsigned long&) -- STLport fill_n: writes n copies of a dword, returns the end
// Retail: Fable.exe @ 0x0048514C, 23 bytes, `ret 4` (__fastcall: first in ecx, n in edx, &val on the stack); caller(s) 0x00485E06.
// The catalog name std::_Fill_n comes from Ego_r.pdb's Dinkumware build (??$_Fill_n@PAKIK@std@@YIXPAKIABK@Z, returning void);
// retail is STLport, whose fill_n returns the advanced iterator: the loop runs on eax (`mov eax,ecx`) and only the
// returning form reproduces that. One copy per TU (no ICF across these four).
// Shape: size TU (val loaded once before the loop, no loop alignment padding).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/0048514c (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$fill_n@PAPAVCComponent@NUISystem@@IPAV12@@std@@YIPAPAVCComponent@NUISystem@@PAPAV12@IABQAV12@@Z
// Flags: /Gr
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent** FABLE_FASTCALL std::fill_n(NUISystem::CComponent**,unsigned int,NUISystem::CComponent* const&);
