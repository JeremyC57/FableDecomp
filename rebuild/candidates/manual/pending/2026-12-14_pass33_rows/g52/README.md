# Pass 33 rows, kit g52: 0x00C6AD10, 0x00C72D00, 0x00C733D0 on their GameCODA SDK names (row kit; lands after g51) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 604acc7a07 with kit g51 applied (g51 lands first: it gives the three
addresses these rows bind their SDK spellings). Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`). No script from
the Codex package was run; the row texts are the Codex pass 33 rows, read as data, with a full header added.

## Rows
| Row | Name (leaf) | Was held for | Grade (strict) | Flags |
|---|---|---|---|---|
| 0x00C6AD10 | `CSalBaseReverb::MixSourceDiscreteMultichannelFade` `?MixSourceDiscreteMultichannelFade@CSalBaseReverb@@QAEXPBFIGF@Z` | 0x00C6AAE0 agree_descriptive -> split_unknown (row binds the SDK kernel name; g51 respells it) | RELOCATION_MATCH PASS | /GS |
| 0x00C72D00 | `CSalOpenALVoice::SetBuffer` `?SetBuffer@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` | 0x00C72A40 agree_descriptive -> split_unknown (row binds the SDK protected overload; g51 respells it) | RELOCATION_MATCH PASS | - |
| 0x00C733D0 | `CSalOpenAL2DVoice::CalcParams` `?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z` | row self v table ApplySoftware stand-in (g51 respells the binding) | RELOCATION_MATCH PASS | - |

Names: 0x00C72D00 and 0x00C733D0 are exact GameCODA 2.10 CODAApi.lib symbols (SalOpenALVoice.obj), so they take descriptive lines with basis
`one-source:gamecoda-sdk` (0x00C733D0's came with g51; 0x00C72D00's is added here). 0x00C6AD10's descriptive line was already in the tree
(pass 33 header patch). Its operation name is the SDK's (SalSwReverb.obj, a virtual of CSalSwReverb / CSalOpenALReverb there). Its class is the
SDK's CSalBaseReverb, the type of `CSalPlatform::GetReverb` (retail calls it directly). The landed siblings 0x00C6AC90 / 0x00C6ACC0 still use the
older descriptive class `CSoundMixer`: that is a follow-up respell, not a split of any address.

Manifest relabels: 0x00C6AD10 (was the propagated `_Fill_n<...>`), 0x00C72D00 (was `_gapscan::sub_00c72d00`), 0x00C733D0 (was
`CAudioSource::ApplySoftware`).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` (the MMX kernel stays in libpk/MixKernelsSIMD.h) |
| pk_all `--leaf` | EQ 9, NOADDR 13, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | 3 row objects + 10 definers v the definers alone: 9 v 10 lines, **0 new LNK2005 symbols** |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x00C72D00 `-` -> agree_descriptive) |
| Table | 1 add (0x00C72A40 at witness 0x00C72D00), 0 misses |
| Booking | UNMATCHED_ROWS -3, UNMATCHED_NOW -3, RESERVED marked 3 |

Link note (`HEAD_DUPLICATES.tsv`, the g03 form). The rows emit seven `CSalOpenAL` header inlines (SourceI, GetSourceI, SourceStop,
GetError, SourceF, EAX3SetSource, ALGetProcAddress) as COMDATs. The strong landed owners of those inlines are in `DEFINERS.txt`. The first
link also reported these 7 symbols as new, because every one is already duplicated at HEAD by other landed audio rows: compiling the 92
landed rows that include CSalOpenAL from the tree shows 2 to 12 emitters per symbol. Two of those HEAD emitters, 0x00C880A0 and 0x00C72620,
are added to `DEFINERS.txt` so that the definers-alone link carries HEAD's own clash. With them the rows add 0 symbols. This is the same
R-LNK2005-HEADER debt the g51 owner link shows at HEAD (4 v 4 lines).

Last line of a passing run: `P33_G52_GATES_PASS`.
