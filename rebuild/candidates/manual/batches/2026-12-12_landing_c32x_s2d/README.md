# Landing c32x_s2d (2026-12-12): Codex pass 32 row 0x009919C0 CASoundManager::RegisterSoundBank (descriptive), test ported

Agent C32X (slice S2C-2, run s2d); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of the in-place run s2di (batch 2026-12-12_landing_c32x_s2di: 0x00992220 re-authored on engine/CCountedPointer.h as
`CCountedPointer<CLipSyncDataBank>::Reset`, bytes SAME as HEAD; the deleter binding 0x00991E10 respelled `DeleteData`), committed together.
Codex's source on the shared engine headers; the test is the agent's port and links the row object (Codex's test was model-only and
used a banned linker directive). Agent README: AGENT_README.md.

| address | row | grade (strict + plain, /Gr) | test |
|---|---|---|---|
| 0x009919C0 | `?RegisterSoundBank@CASoundManager@@QAEXKABVCWideString@@00ABVCCharString@@@Z` (descriptive, `one-source:caller-binding`) | RELOCATION_MATCH | PASS, 48 cases, links the row |

## Names
In no PDB name set; CMainGameComponent::InitSound binds the name at 0x00417A58 (the one source). One descriptive_names line.
MANIFEST_RELABEL replaces the manifest's `_global::RegisterSoundBanks`; one address, one name.

## Gates
- vland --land 1 win of 1, strict headers + strict leaf, own `// Flags:`; flags bad 0; manifest bad []. Table: 8 adds (witness 009919c0;
  one reported "dup add", already present once); multi-target 20 -> 20. objcheck9: 1 `leaf:` line = the descriptive leaf (expected).
- pk_all / gained (agent evidence/POSTPK_group.txt, s2di + s2d landed): OK, EQ 2 / NOADDR 19; all 19 NOADDR copies are pick-any inline
  bodies with leafref n / reach n (not R524-1); fx/gained.py 0 holds.
- Tracker: exactly the 1 expected move (0x009919C0 agree_unverified -> agree_descriptive), 0 new splits (base taken after s2di; s2di
  moved 0x00992220 standin -> agree_descriptive).

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
