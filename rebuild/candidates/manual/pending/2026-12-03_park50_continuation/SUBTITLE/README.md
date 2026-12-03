# UNITS/SUBTITLE (P50AUDIT, park50 audit fix, 2026-12-03): 0x00490494 CSubtitleRenderer::DrawPreparePrimitivesForEngine

One row + one add-only header opt-in (HEADERS_SUBTITLE.diff, a/ b/ against the current rebuild/include/engine/CUserProfileManager.h;
HEADERS/ holds the full new header). Lock P50AUDIT. Land the header first, then the run.

Audit finding (block): the row opened `optimize("s",on)` / `("y",off)` before three includes so the header inline
`CUserProfileManager::IsSubtitlingEnabled` (pick-any, owner 0x0048DB35, 17 bytes in retail's size TU) came out in size mode. Moving the
pragma below the includes made that copy NEQ (18 v 17). R-WM4SPELL-2: size-mode member bodies go in an add-only header opt-in.

Header: nested opt-in `FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING_SIZE_BODY_P50` inside the existing SUBTITLING block: the class
declares `inline bool IsSubtitlingEnabled() const;` and the same body is defined after the class under `#pragma optimize("s", on)`,
then `#pragma optimize("", on)` (EXTRA_RULES 2026-11-20 size-pragma scaffolding, `Fidelity: scaffolding, not retail`, the owner row
sets `optimize("s",on)` itself). Form copied from the landed CAnimInit FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY (nf184): the existing
in-class definition stays, unchanged, in the `#else` branch (RULINGS_TAKEN.md R1). Every added line is inside the new macro's
#ifdef / #if; without the macro the preprocessed text is identical.

Row: defines the new macro; the size pragma before the includes and its #ifdef are removed (the row's own pragma after its last
include stays, F519-3). The test prelude (which mirrors the row's) gets the same two edits.

Result: the new object is byte-identical to HEAD's (objeq.py: every section, relocation and symbol), so pk is identical
(IsSubtitlingEnabled EQ 0048db35 17 = 17), and the leaf, .drectve, name_gate (PASS both) and tracker (0 moves) equal HEAD's.

Includer closure: the changed lines sit inside `#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING`, which only 5 landed rows define
(0x0048E062, 0x0048FAA0, 0x00493281, 0x00490494, 0x0088F890; no header or other source defines it); none but 0x00490494 defines the new
macro. All four other rows were compiled with the new header and are OBJ EQUAL to HEAD (complete closure, not a sample); the other 72
includers of CUserProfileManager.h never see the changed lines. FOLLOWUPS: port owner 0x0048DB35 (row-local CUserProfileManager
model, SHARED_HEADER_AVAILABLE warning) onto the header opt-in.
