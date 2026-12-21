// CDefPointer<const NUISystem::CUILocaleGraphicsDef>::Release() -- engine/CDefPointer.h: when the pointer holds a counted def block, drop one
//   reference (destroy through the block's slot-1 virtual at zero) and null the pointer
// Leaf: ?Release@?$CDefPointer@$$CBVCUILocaleGraphicsDef@NUISystem@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415830, 27 bytes, speed TU; unreferenced (the out-of-line COMDAT copy; /OPT:NOREF). Byte-identical to every
//   landed CDefPointer<T>::Release (e.g. 0x0048AD60 CHeroCombatDef).
// Identity (LF21, LF21_DPREL_1; best-evidence name, main 2026-12-21): the body is the same for every T, so T comes from its compiland: both
//   neighbours are landed members of the NLocalisation unit that use exactly this T, 0x00415640 NLocalisation::GetUIGraphics(CDefPointer<const
//   NUISystem::CUILocaleGraphicsDef>&) (agree_pdb) and 0x00415890 CDefinitionManager::GetDef<NUISystem::CUILocaleGraphicsDef> (agree_pdb).
//   That T's ~CDefPointer already has its home (0x004854C7) and its Release has none, so this copy takes Release. The spelling is also in FableWin.pdb (one PDB), but the
//   address placement is by the same-compiland neighbours (byte-identical bodies for every T): descriptive_names.tsv line (basis
//   one-source:layout-predictor), as for the ~list rows.
// Was the stand-in ?Release@CIVCP@@QAEXXZ over a local model (group-1 collision).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
namespace NUISystem { class CUILocaleGraphicsDef; }
#pragma optimize("t", on)
template void CDefPointer<const NUISystem::CUILocaleGraphicsDef>::Release();
