# B13A run 1, held row landed, 2026-12-09 (Account B): 0x00D886B0

**Row:** NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main. Agent B13A run 1, pool A order 1. Matched in run 1; held until A
cleared the header opt-in.

**Clearance:** COORDINATION_LOG 2026-12-09 A->B: "yes, land the add-only opt-in ... yourself, now". A had already released its NScript / CQ_*
header claim.

**Grade:** RELOCATION_MATCH PASS under strict vland, per-row `/d2inlT23`.
- T23 is the smallest budget that matches; T20 / T22 give DIFFER. The flag is preference 2 of EXTRA_RULES' inline-control order.
- Out-of-class Main per the 2026-12-08 advisor decision. FableWin.pdb marks this Main inline.

**Header:** `engine/CQ_HeroSoulsNostroScript.h`, add-only FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH.
- It declares the nested CGuardNearGraveyardPath: Alloc 0x00D885E0, GetParentScript 0x00D88680, Main 0x00D886B0, ParentClass +0x14,
  PMasterData +0x18, sizeof 0x1c. This is the landed CBriarRose form; evidence in HEADERS_00d886b0.md.
- Its three includes sit under the opt-in.
- Default branch: the three existing asserts are pinned by pin_asserts.py (`FABLE_STATIC_ASSERT_AT(26/27/28, ...)`); nothing else changed.

**Pick-any** (the agent's two checkers): every copy EQ except two, both booked in T3_PORT_QUEUE as `acctB_b13a1b`:
- ~MovieBase 0x006E7B80: leaf-called, object-identical to landed 0x00D62480's copy (2026-11-24 debt clause). Added to the nf340 emitters.
- ~CIsThingAlive 0x00E241B0: not leaf-bound, the same copy landed 0x00E10E60 / 0x00D0A830 / 0x00D067A0 emit (2026-11-21 rule).
- The lander's pk_all on the landed object: 7 EQ, 9 NOADDR, 4 NEQ. Two NEQ are the ones above. The other two are the compiler-generated deleting
  destructors ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z (0x007E7520) and ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z
  (0x006E7BD0). pk_all finds them only through its third address source; neither is in reloc_bindings.tsv, and the row does not call them.
  The 2026-11-21 pick-any check covers COMDATs the binding table maps, so they do not hold the row. Recorded here for the owner rows.

## Recheck
- incl.py lists one landed includer besides this row (0x00D89710). All 34 landed rows of the CQ_HeroSoulsNostroScript class (that one
  included) were regraded from the catalog after landing: 34 pass (8 MATCH, 26 RELOCATION_MATCH).
