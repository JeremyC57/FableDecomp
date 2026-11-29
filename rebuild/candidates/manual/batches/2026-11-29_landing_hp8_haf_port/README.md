# HP8 landing (2026-11-29): header health, 41 headers and 16 rows

The hand-back is in `pending/2026-11-29_hp8_handback/`: HEALTH.md, NOTES.md, VERDICTS.tsv, RULINGS_NEEDED.tsv, DEBT.tsv, evidence/,
tools/. The rulings are RHP8-1..8 in BRIEF_NF_BATCH.md.

## Landed
- **41 engine headers**, add-only. 39 carry a "contract default" block at the top, gated on the header's branch macro: the macros and
  prerequisite includes that every landed includer of that branch already supplies, so the header compiles alone (RHP8-2).
  CCombatSequenceBase.h gains `#include "rebuild_abi.h"`. CSurface.h gains `Unswizzle(CSurfaceLockedRect &)` and
  `Swizzle(CSurfaceLockedRect &)` under `FABLE_RETAIL_CSURFACE_HP7_DECLS` (RHP8-1). The only removed lines are 60
  `FABLE_STATIC_ASSERT` lines that pin_asserts rewrote.
- **16 rows** (land_scripted, one unit per row): gen_port ports of rows whose class header failed to compile alone at HEAD. 0 held at
  landing.

## Held by the coordinator
- **CTCStealth.h, CTCTavernGameCardBase.h, and rows 0x00747020 / 0x008F09C0** (RHP8-3). Their blocks are gated on
  FABLE_RETAIL_DEF_CLASS_BASE, which neither header's own text tests. Both are in `pending/2026-11-29_research/HOLDS.tsv`.
- HP8's own holds stand: 0x004AAAF0 / 0x004AAB30 (item 4, RHP8-5), 0x00B8FD90 (its new name is already 0x00B8D0B0's), and the 3
  census rows. All are in the holds file or DEBT_BY_CLASS.tsv.

## Gates
**HP8's:** vland HEAD and new; leaf raw-equal; DEF delta only the old self replaced by the PDB self; UND delta empty; `??_7` definers
none, with a planted control; callee pairs equal HEAD v new (differential), and the absolute check over 16 pairs; whole-set link 0
duplicates, with a planted copy.

**The coordinator's, at today's HEAD, with the 41 headers:**
- **equiv_check**, HEAD include tree against the 41-header tree, over the includer closure (2,643 rows, conditions ignored): 0 differ.
  A control with a token planted at the end of EVERY one of the 41 headers flags 2,404 rows. The other 239 include an edited header
  only on a branch they do not take: two were preprocessed against the planted tree, and neither contains the token. None of NF502's 8
  changed rows is in the closure.
- **vland `--recheck-landed`** (land_scripted): all 16 PASS.
- **Definer link (RHP8-6):**
  - no other landed address claims any of the 16 selves in self_symbols.tsv;
  - 47 other landed rows name one of the 16 members in their text;
  - those 47 and the 16 compile (63 of 63 MATCH / RELOCATION_MATCH) and link with 0 duplicates, and a planted copy of 0x00AB0870's
    object adds exactly 1.
- **Table lines:**
  - the 16 rows witness 3 reloc_bindings lines;
  - re-derived from the new objects (witness501 `one` / `control`): 2 reproduce;
  - `?g_logicFramesPerSecond@@3JA 01375550` (witness 0x00907670) does not reproduce: the port binds
    `?ConstantFPS@CMainGameComponent@@1JA`, already in the table under witness 0x008E72D0, so it is deleted (`HAND_TABLE_CHANGES.tsv`).
  - None of the 16 is a row in datum_witnesses.tsv, einit_anchors.tsv or einit_thunks.tsv.
- **R502-2:** the 3 strict rows (HEADER_POLICY on both sides: 0x00662820, 0x00907670, 0x00908DA0) are booked as debt. Their only other
  functions are inline accessors with no retail address (pk NOADDR), so no NEQ copy exists.
- **Catalog (RHP8-7):** 0x008139B0 -> CTCBoastingPodium::OnHeroLeaveBoastArea and 0x00A4BE00 -> C3DAnimation2::SetMemoryPool, applied
  before the tracker run.
- **Tracker** against the pre-landing status: 14 -> agree_pdb (10 rtti_identified, 4 split_fixable); 3 narrowed (0x00A23CE0,
  0x01375550, 0x008B0650); 0 new splits. HP8's dry run, minus the two held rows (0x008F09C0 closed, 0x00747020 narrowed), address for
  address.
- **T3:** nf374 line 3193 names 0x00662820 only in its reason text, for target 0x004C7AB0. It stays: 0x00662820 still binds the
  stand-in spellings it had at HEAD (debt).
