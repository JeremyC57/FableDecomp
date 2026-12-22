# SR12: game and library class functions (29 rows, 34 caller lines)

Names: 18 PROVEN (all pdb), 11 DESCRIPTIVE, 0 OPEN. `name_proposal_check.py` says PROPOSALS OK.
Routes (34 caller lines): 32 TRIED_OK (30 OWNER, 2 OPTIN), 2 TRIED_DIFF. 00856780 has no caller line: its name is right.
Every number here is a try.sh grade at the stated address with an explicit `// Leaf:`; nothing was gated.
The recipe for a caller carries that caller's Leaf; to grade another member of the unit, change only the Leaf line.

## Recipes that generalise
- Owner unit: real bodies of home + caller on shared headers, home under `#pragma auto_inline(off)`, other members thin rows.
- When c2 reloads a local that retail keeps in a register, look for the callee that lets its address escape and add that callee's
  real body to the unit (LOS: adding 008771a0 fixed 00877c40; TARGETSORT: 007f9e70 and the scoring bodies fixed the sort helpers).
- Visible but noinline helper bodies (`..._OVERFLOW_OUTOFLINE`, `..._TEXT_EQ_OWNER_BODY`) keep locals in registers; a declaration does not.
- A pick-any template home needs one shared body for home and callers (SCAN), not a unit.
- In four units the landed caller source already grades at the home with no change: GUILDSEAL, SCOREBOARD, INVITEM, SALSW2D.

## 00c5c130 (ruling: Option S, owner 00c5ca60)
- The landed 00c5ca60 source needs no code change. Graded with the right Leaf: 00c5c130, 00c5c980, 00c5ca60 RELOCATION_MATCH, 0 NEQ.
- Binding line: keep `?sal_levelToGain@@YAMH@Z 00c5c130 00c5ca60` as it is. reloc_identity.second_target returns `flag:internal_linkage`
  (the object defines the symbol with storage class 3), so it is recorded and flagged, not refused. If it is deleted, the lander writes it again.
- Landed precedent: `_vorbis_ftoi@8`. 00c89be0 is a retail-asm file static, a thin row of owner 00c8bb20; the external copy is 00ca3b10.
  Both binding lines and both self symbols are in the tables. So 00c54ae0 stays the only external target, but not the only line.
- Bytes come from that TU's own copy under its flags: the thin row only includes the owner.
- The asm stays in libpk/Pow10.h (LIBPK_POW10_BLOCK); the row source has none. The thin row needs its own `// Retail-asm:` line.
- 00c54ae0 / 00c54c10 do not need this: 00c54ae0 is the external copy, as 00ca3b10 is in the precedent. The SDK object has it static too;
  recipes/optional_salsw3d_00c54c10.cpp does that and grades RELOCATION_MATCH, 0 NEQ at both, if wanted later.

## Not finished
- 007a0d90 / 007a16f0 (LIGHTNING): both functions match and the strong copy is equal, but the unit gains one NEQ pick-any copy,
  `??1?$CIntelligentPointer@VCThing@@@@UAE@XZ` bound at 00a01c10. Retail calls ~CCountedPointer in GetTargets and expands it in the caller;
  inline_depth(0) at the closing brace does that but also stops two temporaries being expanded. /d2inlT60, 120, 200: 1529 v 1517 bytes.
- 0099f2e0 / 004fe630 (NAVSECTION): ported to shared headers (0 NEQ, right spelling), DIFFER 453 v 440. c2 keeps the set parameter in ebp and
  spills the loop counter; retail does the reverse. Ten spellings tried.

## Disclosures
- TARGETSORT keeps one NEQ copy (007f9660). The landed 008098b0 has the same one; the three callers' own landed objects did not.
- SUBEVENT keeps EQ_AMBIG NEQ lines at 01213c2c, 01213c3e, 01213c46: EH unwind stubs of the unit's siblings.
- GUILDSEAL keeps the 31 NEQ lines the landed 004a3740 already has.

## Rulings and claims needed
- SCAN: adding `/d2inlT400` to 008fadb0 (landed 008fac30 has it, with an Inline-budget note). Without it: 220 v 446 bytes.
- Claims if made thin rows: 008771a0 (LOS), 00a65f00 (FIXEDALLOC), 007f9e70 (TARGETSORT), 005beaf5 (INVCATEGORY), 00c1bb80 / 00c1bba0 (SOUNDPARAMS).
- Pending-kit names to check first: S2_SPLIT26D (007786f0), "pooled" / "g03" (00c265b0).
