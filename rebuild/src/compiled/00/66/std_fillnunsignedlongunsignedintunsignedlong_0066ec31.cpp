// std::fill_n<unsigned long*, unsigned int, unsigned long>(unsigned long*, unsigned int, const unsigned long&) -- STLport fill_n: writes n copies of a dword, returns the end
// Leaf: ??$fill_n@PAPBVCBase@NHeroInformationScreens@@IPBV12@@std@@YIPAPBVCBase@NHeroInformationScreens@@PAPBV12@IABQBV12@@Z
// Name fix (PB1, kit PB1_TINST_1): self respelt from ??$fill_n@PAKIK@std@@YIPAKPAKIABK@Z to
//   ??$fill_n@PAPBVCBase@NHeroInformationScreens@@IPBV12@@std@@YIPAPBVCBase@NHeroInformationScreens@@PAPBV12@IABQBV12@@Z, the STLport
//   4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which
//   the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation
//   (grade MATCH at HEAD probe); the row-local model is retired.
// Retail: Fable.exe @ 0x0066EC31, 23 bytes, `ret 4` (__fastcall: first in ecx, n in edx, &val on the stack); caller(s) 0x0066EC58, 0x0066ECD8, 0x0066ED67 (and a jmp at 0x0066EC85).
// The catalog name std::_Fill_n comes from Ego_r.pdb's Dinkumware build (??$_Fill_n@PAKIK@std@@YIXPAKIABK@Z, returning void);
// retail is STLport, whose fill_n returns the advanced iterator: the loop runs on eax (`mov eax,ecx`) and only the
// returning form reproduces that. One copy per TU (no ICF across these four).
// Shape: size TU (val loaded once before the loop, no loop alignment padding).
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NHeroInformationScreens_CBase.h"
#pragma optimize("s", on)

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0066EC31 is.
template NHeroInformationScreens::CBase const** __fastcall std::fill_n<NHeroInformationScreens::CBase const**, unsigned int, NHeroInformationScreens::CBase const*>(NHeroInformationScreens::CBase const**, unsigned int, NHeroInformationScreens::CBase const*const&);
