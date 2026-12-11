# C32X run r1: four new rows from Codex pass 32 (matrix READY)

Rows (all new, no build_candidates.ps1 entry; C32V run form):

| Address | Row | Length |
|---|---|---|
| 0x007FF2F0 | CTCNamedUserActionPoints::OnCreate | 360 |
| 0x00985A60 | CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate | 752 |
| 0x00986830 | CAIStateGroup_OpinionReactionRoot::BackAwayUpdate | 733 |
| 0x00C780C0 | CFloatReverbParameterTranslator::UpdateDiffusion | 133 |

Files: rows.tsv, payload.json, rows/, tests/, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv (one line), EXPECTED_MOVES.tsv, MANIFEST_RELABEL.tsv
(four manifest lines to the demangled leaf), CATALOG_CHANGES.tsv (none), BOUNDS.tsv (three tail starts), DESCRIPTIVE_NAMES.tsv (one data name),
DEBT.tsv (three lines), T3_PULL / NAME_FIXES / HAND_TABLE_CHANGES (none), VERDICTS.tsv, RESULTS.tsv, evidence/.

## Landing order
Independent: no owner unit, no caller unit, no other run needed. Land with its BOUNDS lines (the three tail starts) in the same commit.

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS strict (LANDVERIFY_STRICT_HEADERS + _LEAF) and non-strict, all four; test PASS.
- Purity genuine (source and test); no banned text.
- pk_all (--merge-anon --fold-eg): no NEQ. 0x007FF2F0: 14 EQ, 11 EQ_AMBIG. The EQ_AMBIG is `??_GCCharString@@QAEPAXI@Z`, NEQ only against the 28-B
  /Os copies at landed 0x004509F8 / 0x00CD22A4, whose self ??_GCCharString is assigned, never emitted. Let through by ruling R-PK-GSELF-2 with a
  debt line (DEBT.tsv). 0x00985A60: 10 EQ; 0x00986830: 6 EQ; 0x00C780C0: no pick-any copies.
- Full-definer /FORCE link: 25 / 10 / 6 / 0 definers, no_object 0, own duplicates 0.
- vtgate2: GATE2 OK on the three rows that reference vftables.
- objcheck9: 0x00C780C0's leaf is in no PDB set; HEAD already carries its descriptive line (`one-source:gamecoda-sdk`, descriptive_names line 1909).
- Tracker sim (with the table line and the descriptive line): 2 moves, 0 new splits: 0x007FF2F0 - -> agree_pdb; 0x012BF158 - -> agree_descriptive
  (`_sc_fDefaultShortReverbInputGain`, as the landed tables at 0x012BF088 / 0x012BF138 / 0x012BF178).
- Warning (pre-existing, not new): 0x00986830 RELOC_NAME on 0x007C2930. The row binds the converting-ctor spelling already bound at HEAD by
  0x00955C90 (reloc_bindings line 36486); the self there is the copy-ctor spelling. The row adds no binding line.
- Tests: 0x007FF2F0 and 0x00C780C0 include the row. 0x00985A60 and 0x00986830 are body-copy tests; they land under R-HOSTMODEL with a debt line each.

## TABLE_CHANGES: one line, not two
The generator derived two pairs for `_sc_fDefaultShortReverbInputGain` from 0x00C780C0, at 0x012BF158 and 0x012BF150. Retail 0x00C780CB
`mov edi,0x012BF158` is the object's DIR32 with addend 0, so it is the table's own address. Retail 0x00C780FE `fmul [eax+0x012BF150]` is the same
symbol with addend -8 (object `fmul -8[eax]`): an interior reference, not a second address. The 0x012BF150 pair is dropped, and the tracker sim was
rerun without it. With both lines the sim showed 0x012BF150 and 0x012BF158 as standin; with one line plus the descriptive line 0x012BF158 is
agree_descriptive. HEAD's layout agrees: the landed `_sc_fDefaultLongReverbInputDelay` [2][4] spans 0x012BF138..0x012BF157, so 0x012BF150 lies
inside it, and the [4][2] input-gain table at 0x012BF158 ends exactly at the landed `_sc_fDefaultShortReverbInputDelay` (0x012BF178).
**Landing note:** if the lander derives pairs from the object the same way, it will bring the 0x012BF150 line back; it must not be added.
The name is in GameCODA CODAApi.lib (.\Release\FloatReverbParameterTranslator.obj) and CODAApiDbg.lib (.\Debug\FloatReverbParameterTranslator.obj), the same basis as the landed
`_sc_fDefaultShortReverbInputDelay` at 0x012BF178. It is given a `one-source:gamecoda-sdk` line in DESCRIPTIVE_NAMES.tsv.

## BOUNDS (tail starts after the rows, from retail bytes)
- 0x007FF460, 6 B: `mov eax,5Dh ; ret`. Unreferenced.
- 0x00985D50, 309 B: a prologue after 0x00985A60's jump table (0x00985D3C..0x00985D4F). Its address is stored by the static initializer at 0x012231F4,
  as 0x00985A60's own is at 0x01222EC0. The queue's name candidate ?ShoutAweUpdate is not used (one source only, not proven for this address).
- 0x00986B10, 13 B: `mov eax,ecx ; mov ecx,[esp+4] ; mov edx,[ecx] ; mov [eax],edx ; ret 4` after int3 padding. Unreferenced.

## What changed against Codex's return
Sources and tests: Codex's, unchanged (no override). Table: the displaced 0x012BF150 pair is dropped (above). Added: the descriptive data-name line,
the three BOUNDS lines and the three debt lines.
