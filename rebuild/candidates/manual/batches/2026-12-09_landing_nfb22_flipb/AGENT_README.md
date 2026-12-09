# run flipb (agent NFB22, 2026-12-09): SalSw wave step 03, sub-run 2b -- the forced flips 0x00C5A2A0 / 0x00C5A5B0 with their closure (R-NFB2-2)

**HAND_TABLE_CHANGES is not empty: two `rewitness` lines onto the out-of-run witness 0x00C5B1A0 (see Tables).** No T3 line is set aside.

4 rows, all ACCEPT; no header change; tests unchanged. Base: wt_BEH69 = main at 77221f97a0 (flipa landed). orig/ and head/payload.json equal main.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5A2A0 | `?Reset@CSoftwareVoice@@UAEXXZ` | `?InitPlay@CSalSwBaseVoice@@MAEXXZ` | RELOCATION_MATCH PASS / PASS |
| 0x00C5A5B0 | `?ReadChannel@CSoftwareVoice@@UAEXPAVCAudioRingBuffer@@PBEKK@Z` | `?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C59860 | `?Reset@CCodaVoice@@UAEXXZ` | `?InitPlay@CSalBaseVoice@@MAEXXZ` | MATCH PASS / PASS |
| 0x00C5C290 | `?OpenScratchStream@CAudioDevice_00c5c290@@QAEXXZ` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |

## Why these names
- The flips are forced by the statics' access (R-NFB2-2): 0x00C5A2A0 reads the private `m_ProcessBuffer`, 0x00C5A5B0 writes the protected
  `m_FormatBuffer`. The SDK object SalSwBaseVoice.obj defines both members: `InitPlay` (calls `?InitPlay@CSalBaseVoice@@MAEXXZ`, then touches both
  static buffers) and `ConvertFormat` (slot 23, the slot ProcessSamples 0x00C5B480 calls with `m_PlayBuffer`).
- 0x00C59860 is the base call 0x00C5A2A0 makes first. As a CSalSwBaseVoice member that call can only spell `CSalBaseVoice::InitPlay`, so the
  base row is respelt in the same cut (one name per address).
- All three are GameCODA SDK names: DESCRIPTIVE_NAMES.tsv, basis one-source:gamecoda-sdk (two lines REPLACE the style lines of 0x00C59860 /
  0x00C5A5B0).

## Sources
- 0x00C5A2A0, 0x00C5A5B0 on engine/CSalSwBaseVoice.h; 0x00C59860 on engine/CSalBaseVoice.h (m_rtStop / m_rtRelease = 0, m_ffParams = 0,
  m_ffStatus = 1). Existing opt-ins only.
- 0x00C5A5B0 still reads the buffer description through the landed stand-in `?GetDesc@CSoundBuffer@@QBEPBUSBufferDesc@@XZ` (0x00C3C4A0 has
  four spellings today, F-NFB22-3; this run does not widen the set).
- 0x00C5C290 keeps its stand-in self and its other callee; the 0x00C5A2A0 call goes through a row-local using-declaration view
  (protected virtual member, qualified so the call stays direct), the 0x00C5A2E0 idiom. It gains a `// Leaf:` line. It fits the SDK
  `?InitPlay@CSalSw2DVoice@@MAEXXZ`; that respell waits on the 0x00C5CE00 Create cut (F-NFB22-2).

## Cut (R-NFB4-2; x/refgraph.tsv regenerated at 17df27b49b)
- 0x00C5A2A0: one code reference (0x00C5C290, in the run), one binding (`?Prepare@CAudioDevice_00c5c290`, replaced). Vtable slots only otherwise.
- 0x00C5A5B0: no code reference, no binding as a target (vtable slot 23 of 0x012B5C60 / 5CD0 / 5D70 / 8AE0).
- 0x00C59860: one code reference (0x00C5A2A0, in the run), one binding (`?Reset@CCodaVoice`, replaced). Vtable slots only otherwise.
- No landed vftable emitter binds these slots by name today (no table line), so no emitter enters the cut.
- None of the four is in UNMATCHED_ROWS.tsv, a B batch, a T3 line, or DEF64's address set.

## Tables
- **SELF_SYMBOLS:** 4 (three respelt; 0x00C5C290 unchanged, leaf_given now the mangled self).
- **TABLE_CHANGES:** 2 deletes (`?Prepare@CAudioDevice_00c5c290 00c5a2a0`, `?Reset@CCodaVoice 00c59860`) and 2 adds
  (`?InitPlay@CSalSwBaseVoice@@MAEXXZ 00c5a2a0` witness 00c5c290; `?InitPlay@CSalBaseVoice@@MAEXXZ 00c59860` witness 00c5a2a0). Neither add pair
  exists at main.
- **HAND_TABLE_CHANGES:** `rewitness ?g_mixRing 0143bf68 00c5a2a0 -> 00c5b1a0` and `rewitness ?g_monoRing 0143bf88 00c5a5b0 -> 00c5b1a0`. The two
  ported rows stop emitting the stand-ins; the held ctor 0x00C5B1A0 (HELD.tsv) still emits both (nm of its HEAD object:
  evidence/REWITNESS_00c5b1a0.txt). These are the only stale lines: the rows' other witnessed lines (Invalidate 00c5cea0, Add 00c5cf00,
  Open 00c5ce00, g_audioScratch) are still emitted (control 6 of 6).
- **relabel:** 3 (CSalSwBaseVoice::InitPlay, CSalSwBaseVoice::ConvertFormat, CSalBaseVoice::InitPlay).
- **EXPECTED_MOVES:** 00c5a2a0 split_unknown -> agree_descriptive. 00c59860 / 00c5a5b0 stay agree_descriptive; 00c5c290 does not move.
- **T3_PULL / CATALOG_CHANGES:** none.

## Gates (evidence/)
- Grades head / new / after, ns and strict (GRADE_*). The after sandbox's STANDIN_LEAF warnings quote the catalog label, which the lander's
  relabel replaces.
- relsym: 4 objects, 0 problems. pk against main + the run: 0 NEQ; one gained NOADDR inline accessor (GetWriteBuffer) in 0x00C5A5B0.
- Witness: control 6 of 6; derive 0 missing. The two other_spelling pairs predate the run (GetDesc 00c3c4a0, Open 00c5ce00).
- Tracker on a fresh before at 77221f97a0, with the descriptive lines applied: the one expected move.
- purity genuine / genuine x4; passchk: 4 unchanged tests print their catalog PassPattern (0x00C59860's is `CLOSE_OK`).
- land_check pre stops at the claim stage only; lcrest PASS.
