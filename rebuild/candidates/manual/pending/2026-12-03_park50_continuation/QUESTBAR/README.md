# UNITS/QUESTBAR (P50AUDIT, park50 audit fix, 2026-12-03): 0x0064FDB4 NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::DrawAt

One row, land_scripted run dir, lock P50AUDIT. Audit finding: the row defined its own inline `NPlayerGui::GFToScreen(const C2DBoxF&)`
although engine/NPlayerGui_Graphics.h carries the same body under `FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23`.

Change: `#define FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23` with the other opt-ins, and `#include "engine/NPlayerGui_Graphics.h"` in
place of the row-local `namespace NPlayerGui { inline C2DBoxF FABLE_FASTCALL GFToScreen(const C2DBoxF&) ... }` block (the include sits
before the row's size pragma, which stays after every include: F519-3 form). No header change, no name change, test unchanged.

Result: the new object is byte-identical to HEAD's (work/tools/objeq.py: every section's bytes, relocations by symbol, symbol table;
leafcmp 2593 bytes raw EQUAL, 56 relocations same, .drectve EQUAL), so every other gate equals HEAD's: pk identical (0 NEQ), name_gate
FAIL (1) both (the pre-existing 0x004365B0 LowerBound split, R-WFM4-4 debt as the audit recorded), tracker 0 moves.
