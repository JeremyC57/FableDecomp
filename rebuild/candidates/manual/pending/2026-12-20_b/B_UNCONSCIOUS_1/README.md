# B_UNCONSCIOUS_1: FindUndiscoveredUnconsciousPerson 0x00937B10 and FindUnconsciousPerson 0x00937C20 move onto the shared headers and call the GetPBestThingInRoughArea template instances 0x00937420 / 0x00937690 by their PDB spellings

Account B link-first kit (B3, group 2 split_fixable, "binders with same-TU stand-ins"). Built with `respell_batch.py prep / build --headers`
(hand binder edits; `logs/B_UNCONSCIOUS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4294e9d769: `KIT_B_UNCONSCIOUS_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Rows 0x00937420 and 0x00937690 already carry the PDB template spellings (Ego_r 0x0095A6E0 / 0x0095A940, FableWin 0x02B70F70 /
0x02B716A0). Their only callers, CAIStateGroup_MinionReactToUnconsciousPerson::FindUndiscoveredUnconsciousPerson 0x00937B10 and
FindUnconsciousPerson 0x00937C20, sat on a ~230-line local model each. Each one also defined **strongly**, under `#pragma auto_inline(off)`, a
non-template stand-in `?GetPBestThingInRoughArea@CThingSearchTools@@QBE_N...` (an input-reading loop over a fake candidate list, not a
reconstruction). The call bound there, and the template selves lost their binding (rem_fix `W_nonrow_copy_strong`).

**Rows (2), both binders (in band).**
- **0x00937B10:**
  - Ported onto the shared headers with the define / include set of the landed template row 0x00937420. That row is in the same retail TU: Ego_r 0x0095A6E0..0x0095AE10 and FableWin 0x02B70C70..0x02B71F50 are one compiland.
  - Added header opt-ins only: CAIStateGroupBase MEMBERS / PEEK / GETCREATURE, CAIBrain GETCREATURE, CMAINGAMECOMPONENT, CWORLD.
  - The call spells the PDB factory `GFFilter_Bind4` (FableWin 0x02B70F30) and `std::not1` (FableWin 0x02B70F00).
  - It also uses the ctor `??0CThingFilter_IsAnAlly@@QAE@ABVCThing@@@Z` (FableWin 0x02B70DB0). It is declared inline on the row's local CThingFilter_IsAnAlly declaration (no shared header declares the class; layout as Ego_r `CThing* Thing`, as rows 0x00937420 / 0x00937690 declare it).
  - The stagger is `(GetFrame() + (__int64)GetUniqueID()) % GetConstantFPS()` (`__allrem`), as landed 0x006CC800 / 0x007F5AE0.
  - The box is built from one position reference.
  - Result: RELOCATION_MATCH (was RELOCATION_MATCH). LEAFEQ: the only changed relocation is the call, which moves to the template (HAND.tsv pair, target 0x00937420).
- **0x00937C20:** the same port, with `GFFilter_Bind3` (FableWin 0x02B71660; header opt-in FABLE_RETAIL_FILTER_BIND3_FUNCTION).
  - Result: RELOCATION_MATCH (was RELOCATION_MATCH). LEAFEQ: the call pair moves to target 0x00937690.

The template body stays visible in both TUs, as in retail's TU (BESTROUGH_BODY is an out-of-class non-`inline` template: /Ob1 calls it out of line).
Each binder therefore emits a pick-any copy of its template instance. Every pick-any COMDAT shared with the template row's object is comdat_cmp IDENTICAL:
- 0x00937B10 vs 0x00937420: 28 shared / 0 differ;
- 0x00937C20 vs 0x00937690: 27 shared / 0 differ.

No Option S unit was needed: the binders match with the template bodies visible as pick-any.

**Names.** Each spelling was grep -F'd in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv:
- both template instances: Ego_r + FableWin;
- the GFFilter_Bind4 / GFFilter_Bind3 / not1 / unary_negate / CFilter_Bind4 / CFilter_Bind3 ctors and the IsAnAlly ctor: FableWin.

All are proven, so there is no DESCRIPTIVE line.

**Old spellings (A rule 2657).** The two non-template stand-in spellings had one binder each (0x00937B10 / 0x00937C20, both ported). No landed row defines or references them any more, so TABLE_CHANGES deletes both table lines and adds the PDB ones. No self respell.

**Headers.** None changed.

**Link items cleared (group 2).** 0x00937420 and 0x00937690 (split_fixable -> agree_pdb; the strong stand-in definitions are gone).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00937B10 and 0x00937C20 are in band and in no pause file. Nothing is out of band.

**Moves.** EXPECTED_MOVES.tsv (2): 0x00937420 and 0x00937690, both split_fixable -> agree_pdb (tracker check matches).

**Left.** 0 lines.

## Landing
- Queue subject: `land: FindUndiscoveredUnconsciousPerson 0x00937B10 and FindUnconsciousPerson 0x00937C20 leave their local models and strong GetPBestThingInRoughArea stand-ins for the shared headers, binding the template instances 0x00937420 / 0x00937690, 2 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3): both callers defined a non-template GetPBestThingInRoughArea stand-in strongly in their own TU, so the PDB template selves lost their binding. Ported onto the template rows' define / include set (same retail compiland), with the PDB GFFilter_Bind factories, they stay RELOCATION_MATCH and their pick-any template copies are comdat_cmp identical to the selves.`
