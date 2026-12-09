# run ds2 (agent NFB35, 2026-12-09): DS output cut 2 of 3 -- the three buffer-creation rows of CSalOutputDs / CSalOutputDsReverb

**Needs at landing:** HEADERS/engine/CSalOutputDs.h (the same NEW file run ds1 carries, byte for byte; whichever of ds1 / ds2 lands first adds it).
TABLE_CHANGES: 1 delete + 1 add. 3 self respells (SELF_SYMBOLS.tsv), relabel.tsv 3 lines, 3 descriptive lines (replacing the old stand-in
lines by address). No T3 line, no catalog flag change, no test change. **Base:** wt_BEH69 = main 005cac7000, no stack: independent of csd
and of ds1 (no ds1 name is bound by these rows; relsym is clean on the worktree table plus this run's own selfs). Run ds3 stacks on it.

| row | self (old -> new) | basis of the new name |
|---|---|---|
| 0x00C57140 | `?CreateBuffer@CDSoundStreamBuffer@@QAE_NKK_N@Z` -> `?CreateDSBuffer@CSalOutputDs@@IAE_NII_N@Z` | one-source:gamecoda-sdk (member name; retail signature) |
| 0x00C57380 | `?CreateAndPlay@CDSoundStreamBuffer@@UAE_NKK@Z` -> `?CreateBuffer@CSalOutputDs@@UAE_NII@Z` | slot-position (SDK 2.10 fork; body differs) |
| 0x00C56D70 | `?CreateLoopingBuffer@CDSoundStreamBuffer@@UAE_NK@Z` -> `?CreateReverbBuffer@CSalOutputDsReverb@@UAE_NI@Z` | style (retail-only slot 4) |

## What changed in the rows
The row-local stand-in classes (`CDSoundStreamBuffer` and its pad members) are gone; `this` is engine/CSalOutputDs.h. All three grade
RELOCATION_MATCH PASS non-strict and strict on HEAD's flags (0x00C57140 keeps `/GS`).
- 0x00C57140 `CreateDSBuffer`: retail's fork of the SDK member. Retail takes three parameters (`ret 0Ch`), the SDK 2.10 member four
  (`IDirectSoundBuffer*&, int, unsigned int, bool`); retail stores into m_pDsBuffer itself. The channel count is `unsigned int`:
  retail compares it unsigned (`cmp edi,2 ; ja` at 0x00C571EA), an `int` parameter compiles `jg` (DIFF at byte 170). So the decorated name
  is `@@IAE_NII_N@Z`, not a spelling the SDK has: the member NAME is the one-source part, the signature is retail's.
  It keeps one row-local model, `struct CWaveFormatExtensible` (binds the landed `??0CWaveFormatExtensible@@QAE@KGG@Z` 0x00C56EC0):
  the SDK spells that class CSalWaveFormatExtensible; respelling a landed self outside the cut is FLAGS.tsv F-NFB35-2, not done here.
- 0x00C57380 `CreateBuffer`: slot 3 of the vftable 0x012B8DF8; calls CreateDSBuffer and starts the looping play. The SDK body differs (fork).
- 0x00C56D70 `CreateReverbBuffer`: the one override of the retail-only slot 4 (engine/CSalOutputKS.h, account B, declares it on CSalOutput
  under FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23); sets the EAX source properties through IKsPropertySet (EAX40.h).

## Tables
- TABLE_CHANGES.tsv: delete `?CreateBuffer@CDSoundStreamBuffer@@QAE_NKK_N@Z 00c57140 00c57380` (stand-in spelling; both binders are in this
  run); add `?CreateDSBuffer@CSalOutputDs@@IAE_NII_N@Z 00c57140 00c56d70` (the line the witness stage derived in the first pass).
- EXPECTED_MOVES.tsv: none (header only). The three rows are agree_descriptive before and after; no address leaves the tracker.
- DESCRIPTIVE_NAMES.tsv: 3 lines (address, symbol, basis, note), replacing the lines these addresses have now.

## Gates
evidence/GATES.txt. In short: HEAD / new / after-sandbox grades 3 x PASS (ns + strict); relsym 0 problems; pk no copy besides the leaf;
landing-form pk (tools/pkland.py, the rule that stopped csd) OK with 0 findings; witness 3 / 3 lines reproduced, nothing derived; tracker
sim no move; purity genuine; tests unchanged; ppid: no other includer of the new header; land_check pre stops only at the open claim,
rest PASS.

## Verified v inferred
Verified by compile: the three bodies (byte-exact but for relocation fields), the member order of the header, the unsigned channel
parameter. One source (SDK): the member name CreateDSBuffer and the class names. Mine: parameter and local names, the CreateReverbBuffer
slot name follows B's header (descriptive there too).
