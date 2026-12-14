# Pass 33 kit g51: three GameCODA SDK respells in the audio voice / mixer family (rename kit, ahead of row kit g52) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 604acc7a07. Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`). In-place rename kit: no new row; four landed rows change (OWNERS.tsv). No script from the Codex package was run
(the bodies of two respelled rows are the Codex pass 33 respell units `respell/00c72a40` and `respell/00c6aae0`, read as data).

## Why
Three held Codex pass 33 rows bind an address that the tree spells with a made-up name. In each case the Codex spelling is the exact
symbol in the GameCODA 2.10 SDK library (`CODAApi.lib`, checked with `strings` on the SDK tree; no PDB covers libpk). The SDK name is
a one-source name and ranks above a style guess (owner 2026-11-25 best-guess rule), so the landed side is respelled, with one name per
address everywhere:

| Address | Landed spelling (descriptive / stand-in) | SDK spelling | Unblocks |
|---|---|---|---|
| 0x00C72A40 | `?SetSourceProperty@CAudioSource@@QAEJPAUCItem@@@Z` (self) | `?SetBuffer@CSalOpenALVoice@@IAEHAAVCSalBuffer@@@Z` (SalOpenALVoice.obj) | 0x00C72D00 |
| 0x00C6AAE0 | `?ScaleAccumulate16RampMMX@@YAXPBFKPAJFF@Z` (self + caller 0x00C6AC90) | `?mmxMixFadeUnaligned@@YAXPBFIPAHGF@Z` (SalSwReverb.obj) | 0x00C6AD10 |
| 0x00C733D0 | `?ApplySoftware@CAudioSource@@QAEXPAVCAudioObject@@K@Z` (binding of caller 0x00C72E00) | `?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z` (SalOpenALVoice.obj) | 0x00C733D0 |

## What this kit does
- 0x00C72A40: the source and test are replaced by the respell unit on `engine/CSalOpenALVoice.h` (its existing `int SetBuffer(CSalBuffer&)`
  declaration). The landed row-local stand-in classes are gone. The file name is unchanged.
- 0x00C6AAE0: the same, with the SDK parameter types (`unsigned int`, `int*`, `unsigned short`). The address-named same-TU caller
  `MixQuadsMMX_00c6aae0` (test entry, already landed) is kept.
- 0x00C6AC90 `CSoundMixer::MixBlockRamped`: its same-TU kernel copy takes the SDK name and types, and the call casts the accumulator and
  `initial`. The bytes are unchanged (RELOCATION_MATCH).
- 0x00C72E00 `CSalOpenALVoice::CalcParams`: the software branch calls `static_cast<CSalOpenAL2DVoice*>(this)->CalcParams(...)` through
  `engine/CSalOpenAL2DVoice.h`, as the 3D branch already does with `CSalOpenAL3DVoice`. The `ApplySoftware` binder member is removed.
- Tables: 2 reloc_bindings replaces (0x00C6AAE0 at witness 0x00C6AC90, 0x00C733D0 at witness 0x00C72E00); self_symbols lines of 0x00C6AAE0 /
  0x00C72A40 replaced; descriptive_names: 2 replaces + 1 add (basis `one-source:gamecoda-sdk`); catalog Module, oracle name and manifest
  relabel of 0x00C72A40 / 0x00C6AAE0; labels file `ghidra_out/labels_pass33_rows_g51_<day>.tsv`.
- `land_check.sh` is g16's with three additions for renames:
  - SELF_SYMBOLS lines of OWNERS rows replace the address's line (last line wins in naming_status, but a stale line misleads).
  - DESCRIPTIVE `replace` / `delete` actions, which check the old symbol (`was:` in the note).
  - `RENAMED.tsv` feeds self-only respells to the residual-binder census.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 4 / 4 owners RELOCATION_MATCH, test PASS (0x00C6AAE0 was LEAF_MISMATCH at HEAD under strict leaf; now a full leaf) |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged file (the MMX block stays in the shared libpk/MixKernelsSIMD.h helper) |
| pk_all `--leaf` | EQ 5, NOADDR 7, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 4 new owner objects + 3 definers v HEAD's objects + the same: 4 v 4 lines, 0 LNK2005 symbols gained |
| Residual binders (3b) | 0 (3 old spellings: no table line left, no landed source spells them) |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x00C733D0 agree_unverified -> agree_descriptive); 0x00C72A40 / 0x00C6AAE0 stay agree_descriptive under the SDK names |

Last line of a passing run: `P33_G51_GATES_PASS`.

## Not in this kit
0x00C64420's binding `?SetPrimaryFXSlotID@CEAXListener@@QAEJU_GUID@@@Z` has the SDK spelling `?SetEAX4ContextPrimaryFXSlotID@CEAXListener@@AAEHU_GUID@@@Z`. Its two
landed callers, 0x00C67AE0 and 0x00C683C0, fail strict headers at HEAD (HEADER_POLICY: row-local CEAXListener models). 0x00C67AE0 also
carries a strong duplicate body of 0x00C645D0, which is the Option S hold. That respell needs their header ports first (see the
findings of the last kit).
