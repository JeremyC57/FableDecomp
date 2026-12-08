// CCountedPointer<NCameraModes::CBase>::Reset(NCameraModes::CBase*) -- drop the shared count block (destroying the mode on its last reference),
//   then adopt the new mode with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069C2F0, 103 bytes, thiscall, `ret 4`.
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): FableWin.pdb 0x02204790 ?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z
//   (also in Ego_r.pdb publics; the spelling the landed 0x00698840 and 0x0069A2A0 already bind); was the stand-in ?Reset@CCountedPointer_0056c0f0@@QAEXPAX@Z.
// Port (NFB12 run cam): the row-local CCountedPointer_0056c0f0 / SCountBlock models replaced by the shared engine/CCountedPointer.h, an
//   explicit instantiation of the header's Reset as the landed CCountedPointer Reset rows (0x00436CC0); the count block's deleter is
//   CCountedPointer<NCameraModes::CBase>::DeleteData 0x0056C0F0 (declared only here; its landed spelling ?DeleteData@?$CCountedPointer@VCBase@NCameraModes@@@@SIXPAX@Z).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NCameraModes { class CBase; }

template void CCountedPointer<NCameraModes::CBase>::Reset(NCameraModes::CBase*);
