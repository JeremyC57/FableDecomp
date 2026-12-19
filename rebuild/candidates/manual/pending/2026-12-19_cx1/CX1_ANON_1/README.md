# CX1_ANON_1: six file-static helpers are bound by their callers in an anonymous namespace, as the target rows define them

CX1 link-first hand kit (group 3, unresolved without alias). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_ANON_1.tsv`, `logs/edits.patch`). Built at aff44cca7d. Gated at aff44cca7d: `KIT_CX1_ANON_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0068D5F0 `?PreProcessStickVector@?A0xc5e6a41b@@YIXAAVC2DVector@@@Z` (was `?`), 0x00802B60 `?GetTargetingRangeForTarget@?A0x58ed6966@@YIMABVCThing@@0PBV2@@Z` (was `?`), 0x008619C0 `?AddCombinationIdles@?A0x9eb7a2f3@@YIXABVCThingCreatureBase@@AAVCAnimateThing@@@Z` (was `?`), 0x00859040 `?GetThingDoingDamageFromCreatureAndEventName@?A0xad05d24c@@YIPAVCThing@@AAV2@ABVCCharString@@_N22@Z` (was `?`), 0x00787C62 `?GetUpdateTimeForThing@?A0xedf0dd2a@@YIMABVCThing@@ABVCWorld@@@Z` (was `?`), 0x004BBF00 `?GetRenderPositionForThing@?A0xc76c19b4@@YI?AVC3DVector@@ABVCThing@@M@Z` (was `?`).

**Headers.** No header change.

**Rows.** No target row changes: each already defines the PDB's anonymous-namespace spelling (tracker split_fixable). The seven caller rows declared the callee in the global namespace (or in NGraphicAppearance) with pointer parameters; each declaration is now in `namespace { }` with the PDB signature (references where the PDB has them), and the call sites pass `*p` / the reference. All seven callers stay RELOCATION_MATCH. Callers: 0x0068D700, 0x008090E0, 0x00862EC0, 0x00859A70, 0x00788555, 0x004C11F0, 0x004BC4F0.
**Tests.** The callers' tests are standalone copies with their own fixture for the callee; none names the old external spelling, so none is staged.
**Ownership.** Targets are Codex-released link-first items (CX1 list). The caller rows are binder rows of the Claude lanes; reserved.py was run with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX" (link_first ownership).

**Link items cleared (6).** group 3 (unresolved, the alias table cannot fix): the callers' global-namespace / NGraphicAppearance spellings with pointer parameters were defined by no row; every caller of 0x0068D5F0, 0x00802B60, 0x008619C0, 0x00859040, 0x00787C62 and 0x004BBF00 now uses the target row's own spelling (one address, one spelling; the per-TU hash is the object-grouping build's business).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 0068d5f0 split_fixable -> agree_pdb; 00802b60 split_fixable -> agree_pdb; 00859040 split_fixable -> agree_pdb; 008619c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: six file-static helpers are bound by their callers in an anonymous namespace, as the target rows define them, 6 rows, 4 tracker moves (CX1 kit CX1_ANON_1)`
- Body: `Link-first group 3 (Codex-released): the callers of six file-static helpers (PreProcessStickVector, GetTargetingRangeForTarget, AddCombinationIdles, GetThingDoingDamageFromCreatureAndEventName, GetUpdateTimeForThing, GetRenderPositionForThing) declared them outside the anonymous namespace with pointer parameters, a spelling no row defines; the seven caller rows now bind the PDB anonymous-namespace spelling the target rows define. Built at aff44cca7d: 4 moves expected (split_fixable -> agree_pdb).`
