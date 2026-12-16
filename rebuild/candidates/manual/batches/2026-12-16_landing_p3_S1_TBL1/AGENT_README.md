# Plan 3 kit S1_TBL1: three table lines that S1 kits left stale are deleted, after 0x01229DE0's copy of its owner TU takes S1_SIG4's PlaySpeech spelling

Staged and gated by N3 (S1 sweep, round 4), as the coordinator asked after the census at 620c90ea47 (its README's 620c90ea47 delta). Nothing is landed.

- **1 landed row changes:** 0x01229DE0, in place. There is no header, test or catalog change.
- **Tables:** `reloc_bindings.tsv` gets 3 deletes. `self_symbols.tsv` is unchanged.
- **Tracker moves:** 5 (`EXPECTED_MOVES.tsv` = the tracker).
- **Gated on origin/FullDecomp** at or after 620c90ea47 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_TBL1_GATES_PASS`.
  - The first run stopped at step 8 on two tracker moves the kit had not listed. Both are consequences of the 0x013CAA68 delete; see the tracker section.
- **Scope:** none of these addresses is on identity, K04-K07 or TWO_HOMES, or in a pending N1_* / S2_* kit. No `??_7` / `??_R` / `??_G` / `??_E` symbol.

## The three lines
| target | deleted spelling | witness | evidence |
|---|---|---|---|
| 0x00413590 | `?Reset@CCodeSectionManagerPointer@@QAEXPAVCCodeSectionManager@@@Z` | 0x004B3A20 | Stale since S1_CSM1. A cc.py compile of 0x004B3A20 at the tip relocates only `?Reset@?$CCountedPointer@VCCodeSectionManager@@@@QAEXPAVCCodeSectionManager@@@Z` (3 relocations), which the census at 620c90ea47 also reads. |
| 0x013CAA68 | `?g_pCodeSectionManager@@3UCCodeSectionManagerPointer@@A` | 0x004B3A20 | The same object relocates only `?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A` (8 relocations). |
| 0x006E3B10 | `?PlaySpeech@CTCTalk@@QAEJKW4EDialogueLayer@@_N1@Z` | 0x01229DE0 | **Not stale until this kit.** See the 0x01229DE0 section below. |

## 0x01229DE0
0x01229DE0 is the atexit destructor thunk of the static `no_text_entry`. Its source carries the owner TU 0x007E5FF0 copied verbatim (not an `#include`), and only the 10-byte thunk `_$E2` is graded.

What happened:
- S1_SIG4 respelt 0x007E5FF0's PlaySpeech binding to the Ego_r + FableWin `?PlaySpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@KW4EDialogueLayer@NSpeechGainManager@@_N1@Z`.
- The copy in 0x01229DE0 still referenced the old spelling from its GetTextWithNarrator copy. S1_SIG4's `DEFINER_KEPT.tsv` recorded that.
- The census reads only the graded thunk, which is why it called the line stale.

The fix:
- The copied text now carries the same two edits as 0x007E5FF0: the `NSpeechGainManager` enum, and the nested forward enum `ESpeechPlaybackResult` return. Apart from the owner's own Leaf / provenance header lines, the copy now matches 0x007E5FF0's text again (diff checked).
- The row's `// Flags: none` line is dropped. respell_batch rejects it against the catalog's empty CompilerFlags (the round 1 trap).
- A `// Name fix (N3 S1_TBL1)` line records the change.

Proof:
- respell_batch build: OBJEQ_RENAME PASS on the whole object, 1 map line (old -> new PlaySpeech).
- Gate 7d: LEAFEQ PASS on the graded thunk `_$E2` (10 bytes, 2 relocations).
- Regrade RELOCATION_MATCH with test PASS.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| include gate (step 1) | 1 changed path, 0 includer lines |
| header policy | 0 gained warnings; 1 note: the PlaySpeech declaration in the copy's local CTCTalk model, the same edit 0x007E5FF0 carries; HDR_AS_HEAD 1 row |
| tables | 3 deletes, misses 0; multi-target 44 -> 44 |
| 3d orphans | 3 symbols leave the tables (0 still a live self); 2,128 landed candidate objects; 0 define or reference any |
| 3b residual binders | 0 |
| regrade | 1 / 1 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | EQ 5, NOADDR 10, NEQ 0 gained; debt copies changed 0 |
| no-home copies | 0 gained |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes; 1 HEAD debt, unchanged: 0x01229DE0's strong copy of `?GetTextWithNarrator@CTCOracleMinigame@@QAE?AVCWideString@@K@Z` v 0x007E5FF0 (the verbatim owner-TU copy; not new) |
| 7d | LEAFEQ PASS 0x01229DE0 (10 B) |
| owner link 7b | 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 5 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0.
- Orphan census: 3 symbols, 2,128 candidates, 0 definers or referrers.

**LNK2005, kept apart from LNK1169:** 0 and 0. **Multi-target before / after:** 44 / 44.

## Tracker moves (5)
- **split_fixable -> agree_pdb (3):** 0x00413590, 0x013CAA68, 0x006E3B10.
- **standin -> agree_std (2):** 0x01224230 (`_$E1`) and 0x0122A960 (`?Release_013caa68@@YAXXZ`).
  - These are the dynamic initializer / atexit pair of the 0x013CAA68 static.
  - The tracker reclassifies them once the static's only table name is the PDB `CTBaseSingleton<CCodeSectionManager>::PClass`.
  - The first gate run listed both as UNEXPECTED; they were added after that run.

Per kind: other (table-only), 3 lines; passed 3, failed 0, unopened 0.

## T3
- **Added:** none.
- **Fixed:** none. No T3 line names these rows. The S1_SIG4 `DEFINER_KEPT.tsv` line on 0x006E3B10 is resolved here.

## S kit
No S kit follows.

## Landing
This kit is independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_TBL1 \
      "land: three table lines S1 kits left stale are deleted, after 0x01229DE0's copy of its owner TU takes S1_SIG4's PlaySpeech spelling (PLAN3 kit S1_TBL1)" \
      "N3 table kit (census at 620c90ea47): 0x004B3A20 no longer binds ?Reset@CCodeSectionManagerPointer@@... (0x00413590) or ?g_pCodeSectionManager@@... (0x013CAA68) since S1_CSM1, so both lines are deleted; 0x01229DE0's verbatim copy of the 0x007E5FF0 TU takes S1_SIG4's PDB PlaySpeech spelling (OBJEQ_RENAME, LEAFEQ 10 B on the graded thunk), and then the old ?PlaySpeech@CTCTalk@@QAEJKW4EDialogueLayer@@_N1@Z line (0x006E3B10) is deleted. 3d: 0 definers or referrers. 5 tracker moves (0x00413590 / 0x013CAA68 / 0x006E3B10 split_fixable -> agree_pdb; 0x01224230 / 0x0122A960 standin -> agree_std)."
