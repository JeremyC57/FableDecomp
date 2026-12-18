# Kit MC1_CTHING_1: 9 new rows, CThing base virtuals 0x004CD1F0..0x004CD290 (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 2351e9677b (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_CTHING_1_GATES_PASS`. Nothing committed.

## What the kit does
- **9 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv). Each is a slot of CThing's own
  RTTI vftable 0x01239ABC with no manifest line until now; the full-link probe found each leaf unresolved (class (b) code).
- Every row is the landed siblings' text (DrawIsInDrawList 0x004CD1E0, DrawGetThingDisplayInformation 0x004CD220,
  DrawGetPhysicsDebugInfo 0x004CD230): the same opt-ins on the shared header `engine/CThing.h`. **9 MATCH**, tests PASS.
- Slots were read from the image (0x01239ABC + 4 x slot == row address, 9 of 9) and agree with engine/CThing.h's declaration order;
  the two GetThingStandingOn overloads sit in VC7.1's reversed overload order (non-const slot 38, const slot 39).
- Names: each spelling is a FableWin.pdb public that reloc_bindings.tsv binds to this address for the landed callers; Ego_r.pdb and
  Ego_d have no line for them, so each is a **one-PDB name** used as proven (owner rule 2026-11-30); no descriptive names.

| address | bytes | slot | leaf |
|---|---:|---:|---|
| 0x004CD1F0 | 3 | 31 | DrawGetPhysicsMesh() const (returns 0) |
| 0x004CD200 | 3 | 32 | DrawIsShowingFacingDirection() const (false) |
| 0x004CD210 | 3 | 33 | DrawIsDisplayingInformation() const (false) |
| 0x004CD240 | 3 | 37 | SetThingStandingOn(CThing*) (ignored, `ret 4`) |
| 0x004CD250 | 3 | 39 | GetThingStandingOn() const (null) |
| 0x004CD260 | 3 | 38 | GetThingStandingOn() (null) |
| 0x004CD270 | 3 | 40 | GetFloorMaterial() const (0) |
| 0x004CD280 | 1 | 42 | OnNonKillingLevelUnload() (empty) |
| 0x004CD290 | 1 | 45 | SetPositionUsingBrain() (empty) |

## Gate notes
- Tracker: 0 moves (EXPECTED_MOVES is the header only). pk_all: EQ 0, NOADDR 0, NEQ 0; header policy 0 gained warnings.
- vtgate2: no row emits a vftable. Link: 0 LNK2005. GAPS.tsv adds nothing.
- The tests are self-contained C++98 models of each body.

## Landing
- Queue subject: `land: MC1_CTHING_1, nine CThing base virtuals (0x004CD1F0..0x004CD290) get manifest rows and byte-matching sources, 9 rows (missing-code kit MC1_CTHING_1)`
- Body: `The nine trivial CThing virtuals sit in vftable 0x01239ABC slots with no manifest line, so the full-link probe found their spellings unresolved. Each new row is the landed siblings' text on engine/CThing.h under the FableWin.pdb spelling the landed callers bind (one PDB): 9 MATCH, tests PASS, 0 tracker moves, 0 LNK2005.`
