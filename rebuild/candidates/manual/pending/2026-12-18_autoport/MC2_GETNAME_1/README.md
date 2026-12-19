# MC2_GETNAME_1: CScriptThing::GetName 0x004AA8B0 home fix (EXTRA_RULES 2026-12-18 rule 3, pilot home 19 of 20)

Gate: (origin/FullDecomp a4f89dcf98, 2026-12-19): KIT_MC2_GETNAME_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 0 NOADDR 1 NEQ 0; no vftable object; strong-definition pre-check 0 clashes; selection-change check: 1 symbol the owner
now emits pick-any instead of NODUPLICATES (the pilot change), read with the new selves; new-self definers: 5 landed objects outside the
kit define the self, all identical pick-any copies; owner link 0 LNK2005; moves 0/0. Log: logs/land_check.log.

## The change
- Owner 0x004AA8B0 ?GetName@CScriptThing@@UBEABVCCharString@@XZ (18 B, RELOCATION_MATCH, test unchanged). No new row, no header change.
- HEAD already has the in-class slot 1 body in engine/CScriptThing.h under FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33 (pass 33), and five
  landed rows expand GetName with it: 0x008D0C50, 0x008D0E00, 0x00E2E520, 0x00E39140, 0x00F08590; MC2_NY_1's 0x00D93C30 is the sixth. Each
  of them also emits the pick-any copy. The home defined the same body out of line as a strong (NODUPLICATES) definition, so a full link
  had a pick-any copy next to a strong home: LNK2005.
- The home now defines the opt-in itself and emits the pick-any copy through one anonymous-namespace helper under `#pragma inline_depth(0)`,
  marked `Fidelity: scaffolding, not retail`, with an `// Inline-budget:` line (the MC2_ET_1 form the coordinator approved for 0x004AB000).
  Its out-of-line definition is gone; the evidence comment block is HEAD's, verbatim, plus the `Home change` lines. The selection goes from
  NODUPLICATES to pick-any: that is the pilot change. Same 18 bytes.
- All six users and the home take the protected NullString spelling (FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32), so every copy
  is identical in size, bytes and relocation.

### Link items, before and after
- Before, the five landed rows + the NY_1 row object + the HEAD home object (link test, lnk.py): 1 LNK2005, `?GetName@CScriptThing@@UBEABVCCharString@@XZ
  already defined in 008d0e00.obj` (reported on the home object), then LNK1169.
- After, the same six objects + the kit home object: rc 0, 0 LNK2005 / LNK1169.

## Landing
- Queue subject: `land: MC2_GETNAME_1, CScriptThing::GetName's home stops clashing with the rows that expand it (missing-code kit MC2_GETNAME_1)`
- Body: `The home 0x004AA8B0 takes the header's in-class GetName body (the pass 33 opt-in five landed rows and the Nymph Main already use) and emits it as the pick-any copy through one scaffolding helper, instead of a second strong definition; same 18 bytes, RELOCATION_MATCH, test unchanged. A link of the six users with the home goes from 1 LNK2005 to 0. Rule 3 pilot home 19 of 20.`
