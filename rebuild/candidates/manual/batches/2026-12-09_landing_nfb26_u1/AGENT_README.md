# run u1 (agent NFB26, 2026-12-09): SalSw unit U1 -- `??0CSalBaseVoice`, the Release pair, the CSalBaseVoice / CSalSwBaseVoice destructors with their `??_G`, and the forced ports (20 rows)

**Needs at landing:** T3 line nf285 0x00C72600 set aside for this run and KEPT (R-NFB24-1: calls-only port; its identity hold is not resolved:
T3_PULL.tsv is header-only). HAND_TABLE_CHANGES is empty. CATALOG_CHANGES has 4 lines (CompilerFlags gain /EHsc; apply after the pre step).
HEADERS/ has four headers; engine/CSalVoice.h is a **retirement** (R-NFB25-3), not add-only.

Base: wt_BEH69 = main at c5883efc2a. Stacks on nothing; shares no row with another open run. All 20 rows ACCEPT.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C59BA0 | `??0CCodaVoice@@QAE@XZ` -> `??0CSalBaseVoice@@QAE@XZ` | natural TU on engine/CSalBaseVoice.h; + /EHsc |
| 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 | unchanged (`??0CSalVoice`, `??1CSalVoice`, `??_GCSalVoice`) | thin rows of the 0x00C59BA0 TU (R-NFB25-3); `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` retired |
| 0x00C3F3D0 | `??1CVtable_012B5C10@@UAE@XZ` -> `??1CSalBaseVoice@@UAE@XZ` | on the header; release test in line (R-NFB24-3) |
| 0x00C3F470 | stand-in free function -> `??_GCSalBaseVoice@@UAEPAXI@Z` | thin row of 0x00C3F3D0; + /EHsc |
| 0x012151E0 | funclet of 0x00C3F3D0 | comment + parent self |
| 0x00C59710 | `?Stop@CCodaVoice@@UAEXXZ` -> `?Release@CSalBaseVoice@@UAEXXZ` | on the header |
| 0x00C5A1F0 | `?Stop@CSoftwareVoice@@UAEXXZ` -> `?Release@CSalSwBaseVoice@@UAEXXZ` | on the header |
| 0x00C3F490 | `??1CVtable_012b5c60@@UAE@XZ` -> `??1CSalSwBaseVoice@@UAE@XZ` | on the header; inline `~CSalSwBuffer` opt-in |
| 0x00C3F5A0 | `?VecDel@T@@QAEPAXI@Z` -> `??_GCSalSwBaseVoice@@UAEPAXI@Z` | thin row of 0x00C3F490; + /EHsc |
| 0x01215200 / 0x01215208 | funclets of 0x00C3F490 | comment + parent self |
| 0x00C5B1A0 | unchanged `??0CSoftwareVoice@@QAE@XZ` | binder port: base class = engine/CSalBaseVoice.h |
| 0x00C72600 | unchanged `??0C3DAnimationUtil@@QAE@XZ` | calls-only port (R-NFB24-1): base class = engine/CSalBaseVoice.h; full Leaf line |
| 0x00C55130 | `??1CLandscapeBackgroundTreeNode@@QAE@XZ` -> `??1CSalSw3DVoice@@UAE@XZ` | on engine/CSalSw3DVoice.h (see below) |
| 0x01216160 / 0x01216168 | funclets of 0x00C55130 | comment + parent self |
| 0x00C3F620 | `_Forward` -> `??1CSalSwVoice@@UAE@XZ` | thin row of 0x00C55130; + /EHsc |
| 0x00C3F0B0 | `??_ECUnprovenObject_00c3f0b0@@UAEPAXI@Z` -> `??_ECSalSw3DVoice@@UAEPAXI@Z` | the 0x00C55130 TU + array-new anchor |

## Why this cut, and why it differs from the brief's list (verified unless marked)
- The base and software levels are tied: 0x00C5A1F0 jumps to 0x00C59710, 0x00C3F490 calls 0x00C3F3D0 and 0x00C5A1F0, both destructors and the
  constructor store the vftables whose table lines move. One name per address makes it one cut (callers.py scan in evidence/CLOSURE.txt).
- Forced ports = rows whose object carries an old BOUND spelling (reloc_bindings lines by target or witness, evidence/CLOSURE.txt):
  0x00C72600 and 0x00C5B1A0 (`??0CCodaVoice`), 0x00C55130 (`??1CTreeNodeBase_00c55130` -> 0x00C3F490), 0x00C3F0B0
  (`??1CUnprovenObject_00c3f0b0` -> 0x00C55130).
- **0x00C55130 is respelt, not ported calls-only.** A stand-in class cannot derive from the header's CSalSwBaseVoice and keep the row's old
  class name (strict HEADER_POLICY: engine/CLandscapeBackgroundTreeNode.h exists; the row failed strict at HEAD for that reason), and the
  address is already bound as `??1CSalSw3DVoice@@UAE@XZ` through CSalPlatform::CreateSwVoices 0x00C3F800. `CSalSw3DVoice::~CSalSw3DVoice()
  { if (m_pRender) delete m_pRender; }` on engine/CSalSw3DVoice.h gives retail's 100 bytes once CSalSwVoice has no declared destructor
  (retail calls 0x00C3F490 directly and the unwind funclet 0x01216160 jumps to 0x00C3F620 = the implicit `??1CSalSwVoice`). That pulls
  in 0x00C3F620 (thin), 0x00C3F0B0 (the vector deleting destructor, slot 0 of 0x012B8AE0) and the two funclets.
- **Left out of the brief's binder list: 0x00C564B0 / 0x00C56850 / 0x00C568E0 (jmp 0x00C3F3D0) and 0x00C3F630.** They spell UNBOUND stand-ins
  (`ForwardTarget_00c3f3d0`, `vb_helper_00c3f490`; no table line), so nothing forces them, and a port changes their self (`_Forward`
  cannot pass `this`): they are implicit / derived destructors of classes not yet named (0x00C3F630 is already bound `??1CSalSw2DVoice`;
  its vftable 0x012B5D70 has two slots without a landed self). RULINGS_NEEDED R-NFB26-2 / HELD.tsv.
- Stand-in vftables (inferred consequence, flagged F-NFB26-1): 0x00C5B1A0 and 0x00C72600 keep stand-in classes that now derive from the
  header's CSalBaseVoice, so the stand-in `??_7CSoftwareVoice@@6B@` / `??_7C3DAnimationUtil@@6B@` their TUs emit carry the 19
  CSalBaseVoice-level slot names; retail 0x012B5C60 has software overrides in ten of those slots. `??_7CSoftwareVoice@@6B@` -> 012b5c60
  (witness 00c5b1a0) stays in the table until unit U2 respells the constructor; no gate reads the stand-in table's slots.
- Ownership (evidence/OWNERSHIP.txt): no row is in UNMATCHED_ROWS.tsv, the B pools or an acctB rows.txt; T3 columns 2 / 3 name only
  0x00C72600 (nf285; released for a calls-only port by R-NFB24-1). Slot 9 of 0x012B5C60 / 0x012B8AE0 is account B's 0x00C5B7C0: the
  emitted slot spells its landed Leaf `?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z`; no table line targets it.

## Names (evidence/SDKCMP.txt: sdkcmp2 + sdkrel listings)
- one-source:gamecoda-sdk: `??0CSalBaseVoice` (25 bytes / 8 instructions, 0 differences outside 2 relocations), `?Release@CSalBaseVoice`
  (byte-identical), `?Release@CSalSwBaseVoice` (same 8 instructions, 1 layout difference), `??_7CSalBaseVoice@@6B@`.
- slot-position (SDK 2.10 fork; body differs): `??1CSalBaseVoice`, `??1CSalSwBaseVoice`, `??1CSalSw3DVoice` (SDK statements, but retail has
  a C++ EH frame; by analogy with R-NFB25-4 (b): **inferred**, R-NFB26-1), `??_GCSalBaseVoice` / `??_GCSalSwBaseVoice` (the SDK copies
  inline the destructor), `??_ECSalSw3DVoice`, `??1CSalSwVoice` (no SDK COMDAT), `??_7CSalSwBaseVoice@@6B@`, `??_7CSalSw3DVoice@@6B@`.
- No PDB set has any of them.

## Headers (HEADERS/engine, logs/ppid.txt)
- CSalBaseVoice.h (add-only): `FABLE_RETAIL_CSALBASEVOICE_CTOR` (declares the constructor), `FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED` (drops
  the IsCreated override, F-NFB25-4: slot 6 of 0x012B5C10 is `?IsCreated@CSalVoice`).
- CSalSwBuffer.h (add-only): `FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR` (inline empty `~CSalSwBuffer() {}`; row 0x00C3E4C0 keeps the default).
- CSalSwVoice.h (add-only): `FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR` (no declared destructor).
- CSalVoice.h (**retirement**, R-NFB25-3): the `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` block is removed; its only user was row 0x00C596A0.
- ppid: 140 landed includers; 99 same byte for byte; 41 differ in the raw `clang -E -P` text, of which 40 are equal once blank lines are
  dropped (clang prints a different number of blank lines when a skipped region changes length) and 1 is a real difference: the landed
  source of 0x00C596A0, a row of this run (the retired macro). No landed file defines any of the four new macros. Controls: 12 run rows
  same (the thin rows and rows that use existing opt-ins only), 8 DIFF.
- Emitted vftables v retail, slot by slot (evidence/VTABLES.txt): `??_7CSalVoice@@6B@` 17, `??_7CSalBaseVoice@@6B@` 19, `??_7CSalSwBaseVoice@@6B@`
  28 slots: every relocation is the landed self (slot 9: B's Leaf) of the retail slot target. `??_7CSalSw3DVoice@@6B@` 28 slots: equal
  except slot 24 (header `?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z`, landed self of 0x00C54F30 a stand-in): F-NFB26-2.

## Tables
- SELF_SYMBOLS 15 (five are first lines: 0x00C3F470, 0x00C59710, 0x00C5A1F0, 0x00C3F5A0, 0x00C3F0B0). relabel 10.
- TABLE_CHANGES: 13 deletes (every stand-in line whose target or witness is a row of the run and that the new objects no longer
  reproduce), 8 adds. No line for `??1CSalSwVoice` -> 00c3f620: its only references in the run are unwind funclets, which the witness
  control does not grade (the self_symbols line binds it).
- Not added (witness derive suggests it, evidence/HAND_TABLE_CHANGES_1.tsv): `??_7C3DAnimationUtil@@6B@` -> 012bee40 (witness 00c72600).
  The pair is missing at HEAD too; C3DAnimationUtil is a propagated stand-in already bound to two other vftables (T3 nf285 / nf445).
- DESCRIPTIVE_NAMES 13 (10 rows + the vftables 0x012B5C10 / 0x012B5C60 / 0x012B8AE0).
- CATALOG_CHANGES 4: /EHsc for 0x00C59BA0, 0x00C3F470, 0x00C3F5A0, 0x00C3F620.

## Gates (final pass, all read from the files named)

| gate | result | file |
|---|---|---|
| head grade (HEAD rows, no overlay) | ns 19 RELOCATION_MATCH + 1 MATCH; strict 14 RM + 1 MATCH, 2 HEADER_POLICY, 3 LEAF_MISMATCH (the state this run repairs) | evidence/GRADE_head_*.txt |
| new grade (run rows + HEADERS overlay) | 19 RELOCATION_MATCH + 1 MATCH, all PASS, non-strict and strict | evidence/GRADE_new_*.txt |
| after sandbox (tables + catalog + rows + headers applied) | 19 RM + 1 MATCH PASS, ns and strict, EXIT 0 | evidence/GRADE_after_*.txt |
| witness (NF501 sim) | 16 table lines, 16 reproduced, 5 funclets not graded (by design) | evidence/WITNESS_control.log |
| witness derive | suggests one more line, `??_7C3DAnimationUtil@@6B@ -> 012bee40 w 00c72600`: NOT added (stand-in class name of a held T3 row; see Rulings) | evidence/HAND_TABLE_CHANGES_1.tsv |
| pick-any (pkrun, funclet lines skipped) | 0 NEQ | evidence/PK_MAIN_RUN.txt |
| relsym | 0 vftables unbound; remaining lines are slot externals that are landed selves without a reloc_bindings line, ??_G weak aliases, and slot 24 of the 3D table (F-NFB26-2) | evidence/RELSYM.txt |
| purity | all rows genuine (no asm) | evidence/PURITY.txt |
| passchk | every row: test unchanged (HEAD test) | evidence/PASSCHK.txt |
| ppid (header opt-ins add-only) | 140 TUs: 99 byte-same; 41 differ raw, of which 40 are the clang -E -P blank-line artefact (same when blank lines ignored) and 1 is the landed 0x00C596A0 source, a row of this run (the retired macro) | logs/ppid.txt |
| land_check pre | stops only at "claim NFB26 is still claimed" (expected until the coordinator closes the claim) | evidence/land_check_pre.txt |
| land_check rest (REL=nf285) | PASS; 00c72600 noted as T3 nf285 released by this run | evidence/land_check_rest.txt |
| B rows regrade, read-only, on the after tree | 0x00C724F0 MATCH PASS, 0x00C5B7C0 RELOCATION_MATCH PASS, ns and strict (one existing RELOC_NAME warning on 00c3c4a0, not from this run) | evidence/GRADE_B_regrade_*.txt |

Expected tracker moves: EXPECTED_MOVES.tsv (17 lines, from the tracker sim evidence/TRACKER_MOVES.txt).
Note 012b8ae0 ends split_unknown, not agree. Verified cause: reloc_bindings keeps a second name for the address,
`??_7CLandscapeBackgroundTreeNode_00c555e0@@6B@` (witness 0x00C555E0, the 3D constructor, a U2 row still under its stand-in),
so the address has two names until U2 respells 0x00C555E0. Separately, slot 24 (0x00C54F30, self `?MixBlock@CAudioSource`)
differs from the header's `?Mix@CSalSw3DVoice` (F-NFB26-2); whether that also weighs in the tracker class is not verified.

Also not clean, and why:
- pick-any prints 9 NOREAD / ADDR_CONFLICT(EQ) lines, all on funclet rows (pick-any artefact; 0 NEQ).
- evidence/GRADE_new_* predates a comment-only restore of the `funclet block offset` line on three funclet rows;
  evidence/GRADE_after_* is the grade of the final text.
- nf285 (0x00C72600) is released through REL=nf285 per R-NFB24-1 while T3_PULL.tsv is empty: the row keeps its stand-in
  self `??0C3DAnimationUtil@@QAE@XZ`, so the T3 name question stays open; only its base-class callee is ported.
- R-NFB26-3: the run names Release through CSalVoice.h, which T3 header line nf445 holds until a ruling. land_check with
  REL=nf285 does not cover that line.
