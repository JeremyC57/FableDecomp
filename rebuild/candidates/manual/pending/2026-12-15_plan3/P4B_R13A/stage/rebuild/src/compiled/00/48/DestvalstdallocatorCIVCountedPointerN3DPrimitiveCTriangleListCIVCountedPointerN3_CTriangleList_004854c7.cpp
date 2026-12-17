// CDefPointer::~CDefPointer() -- destroy the def handle: its inline Release() expanded (count down, pointee self-delete at zero, empty)
// Leaf: ??1?$CDefPointer@$$CBVCUILocaleGraphicsDef@NUISystem@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004854C7, 24 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const NUISystem::CUILocaleGraphicsDef>::~CDefPointer() (Release() forced inline, the header's FABLE_DEFPTR_INLINE) that the tc_in_game_menu TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_in_game_menu.obj module stream lists ?Release@ / ??1 of CDefPointer<const NUISystem::CUILocaleGraphicsDef>;
// the retail TU holds exactly as many byte-identical copies as the module lists names (NF426 FAMILY_TABLE: count-equal multi-T).
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17): copy 6 of 7 in address order. The
// copies are byte-identical with no relocations, so the bytes cannot place them. VC7.1 /O1-/O2 emits a TU's out-of-line Release
// copies as one group before the ~CDefPointer group (NF426 toy TUs; retail tc_register's two runs of 28), and the T order inside
// each group is taken from the module's listing order of that member.
// Was the shared stand-in ?Reset@AutoTinyCountedHandle@@QAEXXZ (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"

namespace NUISystem { class CUILocaleGraphicsDef; }

template CDefPointer<const NUISystem::CUILocaleGraphicsDef>::~CDefPointer();
