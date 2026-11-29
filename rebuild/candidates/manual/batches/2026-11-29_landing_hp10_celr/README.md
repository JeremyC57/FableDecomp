# HP10 landing (2026-11-29): 7 rows in 4 units and 4 headers

The hand-back is in `pending/2026-11-29_hp10_handback/` (SLOTS.md, NOTES.md, VERDICTS.tsv, evidence/). Rulings RHP10-1..9 are in
BRIEF_NF_BATCH.md. The batch dirs `2026-11-29_landing_hp10_{rhp92,swizzle,5ee24b}/` point here.

## Landed (land_scripted, 0 held)
- **hp10_celr:** 0x00B6CA20 `?GetConsoleEnableFunctionName@CEngineLandscapeRenderer@@UAE?AVCCharString@@XZ`, on
  engine/CEngineLandscapeRenderer.h's new opt-in `FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS` (the class's override list: slots
  1, 3, 4, 9, 11; slots 0 and 10 were already declared).
- **hp10_rhp92:**
  - 0x00747020 `?GetSneakingSpeed@CTCStealth@@QBEMXZ` (engine/CTCStealth.h);
  - 0x008F09C0 `?SelectCard@CTCTavernGameCardBase@@UAE_NXZ` (engine/CTCTavernGameCardBase.h);
  - the rival binder 0x00664CB0: its local stand-in `CTCSneakMovement::GetMaxSneakingSpeed` is respelled to the PDB
    `CTCStealth::GetSneakingSpeed` (RHP10-4); its test changes with it.
  - Table: one delete, `?GetMaxSneakingSpeed@CTCSneakMovement@@QBEMXZ 00747020 00664cb0`. The PDB spelling already holds the pair
    under witness 0x006AB5D0, so this is a delete, not a replace.
- **hp10_swizzle:** 0x009F2E40 `?Swizzle@CSurface@@QAEXAAVCSurfaceLockedRect@@@Z` and 0x009F2E50
  `?Unswizzle@CSurface@@QAEXAAVCSurfaceLockedRect@@@Z`. These come from gen_port's overload choice by parameter type. 0x009F2E40 is
  the twin, beyond the brief (RHP10-6).
- **hp10_5ee24b:** 0x005EE24B `?GetNumAssignedReceivedExpressions@CTCInventoryAbilities@@QBEJXZ`, HP9's port under RHP9-3. Its new copies
  are a std vector `operator[]`, pk EQ at 0x0040F220, and size / begin NOADDR; none is leaf-referenced.
- **Catalog (3 places each):**
  - 0x00747020 CTCStealth::GetSneakingSpeed;
  - 0x009F2E50 CSurface::Unswizzle;
  - 0x009F2E40 CSurface::Swizzle.
- **Registry:** 0x009F2E40 and 0x009F2E50 are `best-evidence:pdb-object-order` (RHP10-8). Both bodies are an identical 3-byte `ret 4`.
  Ego_r.pdb (6 < 7) and FableWin.pdb (37 < 38) both list Swizzle before Unswizzle. Below the pair, Uninitialise 0x009F2E20 is
  agree_pdb. Above it, the self at 0x009F2E70 is still the stand-in `??4CSurface_Methods`, although its 80-byte extent equals Ego_r's
  `??4CSurface`. The two names are promoted when 0x009F2E70 is respelled.
- **Headers (add-only):**
  - CEngineLandscapeRenderer.h `_VIRTUALS`;
  - CTCStealth.h and CTCTavernGameCardBase.h: their RHP9-2 blocks, gated on the prerequisite header's own guard. The bare include
    failed at HEAD (C1189), so the guard is accepted.
  - CCombatSequenceBase.h `FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS` (slots 1, 2 and 15 pure) has no consumer yet. It lands in its
    own commit.

## Gates
**HP10's (VERDICTS.tsv):**
- vland HEAD and new, non-strict and strict;
- strict not worse (0x00664CB0 is HEADER_POLICY on both sides: debt);
- leaf raw-equal; DEF only the old self replaced by the PDB self;
- pk;
- definer link with a planted copy;
- callee differential and absolute;
- the tracker dry run;
- equiv over the 321-row closure.

**The coordinator's:**
- rows.txt = ACCEPT; `orig/` = HEAD for all 7. HP10's run dirs had no `head/payload.json`, so one was built from `orig/` (RHP10-9).
- **The `??_7` proof, rerun on today's tree** (`FableVt7Probe : CEngineLandscapeRenderer`, cl 13.10.3077, RHP10-7):
  - with the header: 13 of 13 slots retail (11 EQ, slot 0 DTOR, slot 11 PDB2), and no EXTRA slot;
  - at HEAD: slots 1, 3, 4 and 9 DIFF;
  - control (the slot-9 declaration dropped): slot 9 alone DIFF. The row's own slot is 9, and it flips.
- **equiv at HEAD** over the includer closure of the 4 headers (323 rows): 0 differ. A token planted in each header flags 313. The
  10 that do not flag (0x008B0020 0x008B0440 0x008B04C0 0x008B4820 0x008B4F10 0x00906380 0x00908A20 0x00908B50 0x009092C0
  0x009093F0) include CCombatSequenceBase.h only under a macro they do not define (HP10's cpp -H).
- **Table re-witness (witness501, NF501 procedure):** the 7 rows compiled from the landed tree. 5 MATCH, 2 RELOCATION_MATCH, at their
  PDB leaves. 0 pairs missing, 3 under another witness. The positive control finds 0 table lines witnessed by these rows, so none
  fails to reproduce.
- **Hash-keyed lists:** none of the 7 rows has a line in datum_witnesses, einit_anchors or einit_thunks (case-blind grep).
- **T3:** one queue line names a unit address. nf305 line 1079 has address column 0x00661CD0, and names 0x00664CB0 in its reason only
  (its binder 0x00713EE0). The unit does not answer it, so it stays.
- **Tracker, catalog first, against the nf504 i2 run at the same tree:**
  - 0x005EE24B, 0x00747020 and 0x008F09C0 go split_fixable -> agree_pdb;
  - 0x00B6CA20 goes rtti_identified -> agree_pdb;
  - 0x009F2E40 and 0x009F2E50 go split_fixable -> agree_descriptive;
  - nothing else moves (0 new splits).

## Debt and holds
- **Debt (DEBT_BY_CLASS.tsv):**
  - 0x00664CB0 strict (RHP6-1);
  - 0x00DA7830 local CScriptThing model, and its leaf-referenced NEQ IsAlive copy (R502-2);
  - CEngineLandscapeRenderer's possible `??_7` definers: the ctor / dtor rows do not define `_VIRTUALS`, and are not measured yet.
- **Holds (HOLDS.tsv):** 0x00DA7830 and 0x004AAB30, as one unit after the 257-namer census (RHP10-3, HP11 item 3).
- **Not landed:** UNITS/hp10_da7830 (not ACCEPT).
- HP10's locks on the 7 landed rows are released. 0x00DA7830's lock passes to HP11.
