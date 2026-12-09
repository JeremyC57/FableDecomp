# run oal (agent NFB27, 2026-12-09): 0x00C72600 -> ??0CSalOpenALVoice and its compiler-generated members (9 rows). Ruling R-NFB27-1

**Needs at landing:** HEADERS/engine/CSalOpenALVoice.h (B's header; strictly add-only, two opt-ins, 25 lines added, 0 removed or changed);
CATALOG_CHANGES 3 lines (/EHsc for 0x00C72600 / 0x00C72910 / 0x00C564B0; 0x00C72600 was `Flags: none`); T3_PULL 1 line (nf285 0x00C72600);
TABLE_CHANGES 5 delete + 3 add; relabel 3; DESCRIPTIVE_NAMES 4. The factories 0x00C56860 / 0x00C56CD0 stay on T3 rename2 (selves untouched;
gates were run with REL=nf285,rename2). No dependence on u2a / u2b files (ordered after them only by the coordinator's queue).
Base: wt_BEH69 = main at 1778ef2e76.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72600 | `??0C3DAnimationUtil@@QAE@XZ` -> `??0CSalOpenALVoice@@QAE@XZ` | on engine/CSalOpenALVoice.h, empty-body ctor, /EHsc |
| 0x00C72910 | `?VecDel@T@@QAEPAXI@Z` -> `??_GCSalOpenALVoice@@UAEPAXI@Z` | thin row of the 0x00C72600 TU, /EHsc |
| 0x00C564B0 | `_Forward` -> `??1CSalOpenALVoice@@UAE@XZ` | thin row of the 0x00C72600 TU (implicit destructor, R-NFB26-2), /EHsc |
| 0x00C564C0, 0x00C56810 | unchanged (stand-in derived ctors) | calls-only: base = header CSalOpenALVoice, call spells the real ctor |
| 0x00C56860, 0x00C56CD0 | unchanged (stand-in factories, T3 rename2) | calls-only: real ctor; `??2CDerived_*` -> `_CodaMalloc` via inline CCodaObjectBase operators |
| 0x01216270, 0x01216290 | unchanged | funclets, source unchanged, regraded on the new parent objects |

## Two things that go past the ruling's wording (say no and I rework)
- **Second opt-in in B's header.** R-NFB27-1 allowed an add-only constructor opt-in. I also added FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
  (declarations of 7 or 8 virtual overrides). Reason: without them the header class is abstract and the two factory TUs (`new CDerived_*`)
  do not compile; the factories must be ported because their stand-in `??0CBase_*` bindings to 0x00C72600 have to go (one address, one name).
  The three CSalOpenALVoice rows' graded bytes do not depend on it (pk does not check vftable slot targets). Off by default; ppid 6 same.
- **Calls-only ports over a T3 hold.** 0x00C56860 / 0x00C56CD0 are held by rename2 and T3_PULL releases only nf285. Their selves are unchanged;
  only the callee spellings change. Landing them needs the coordinator to allow that (RULINGS_NEEDED RN-NFB27-3).

## Evidence for the name (verified)
- xrefs: 0x00C72600 has 4 callers (0x00C564C3, 0x00C56813, 0x00C56896, 0x00C56D06); 0x00C72910 one reference (vftable 0x012BEE40 slot 0);
  0x00C564B0 one reference (call at 0x00C72913). 0x00C56850 / 0x00C568E0 are `jmp 0x00C3F3D0` (??1CSalBaseVoice).
- SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj `??0CSalOpenALVoice@@QAE@XZ`: 18-byte COMDAT, same 7 instructions (sdkcmp2 0 / 0 differences).
- Only two SDK ctors call `??0CSalBaseVoice`; retail 0x00C59BA0 has two callers (0x00C5B1BF `??0CSalSwBaseVoice`, 0x00C72603).
- Vftable 0x012BEE40 (20 slots): override set = SDK `??_7CSalOpenALVoice`; B's landed slots 15 / 16 / 19 are EAXSet / EAXGet / GetBufferID@CSalOpenALVoice.
- One /EHsc TU (`CSalOpenALVoice::CSalOpenALVoice() { }`) emits all three functions byte-equal to retail. Without /EHsc `??_G` inlines the
  destructor (wrong relocation target): hence the catalog change.
- Basis: ctor `one-source:gamecoda-sdk`; `??_G`, `??1`, `??_7` `slot-position (SDK 2.10 fork; body differs)` (RULINGS_NEEDED RN-NFB27-2 if you prefer otherwise).

## Inferred, not done (FLAGS F-NFB27-1 / 1b / 2 in the agent dir)
- 0x012B8CC8 (ctor 0x00C564C0, overrides Is3D only) = CSalOpenAL3DVoice; 0x012B8D48 (ctor 0x00C56810, overrides GetBufferID + one own slot) =
  CSalOpenAL2DVoice; 0x00C56850 / 0x00C568E0 their implicit destructors. Ctor shapes match the SDK; slot bodies not compared. Not respelt here.
- The stand-in vftables the four calls-only TUs emit now carry CSalOpenALVoice slot names (COMDAT, not graded bytes; DEBT D-NFB27-3).
- Slots 1 / 2 / 3 / 8 / 9 / 11 / 13 / 14 of 0x012BEE40 are landed under stand-in selves; 0x00C72D00 has no landed row.

## Gates
| gate | result | file |
|---|---|---|
| grade HEAD / new, ns + strict | 9 PASS each, EXIT 0 | runwork (not kept); evidence/GATES.txt |
| after sandbox (tables + catalog + rows + header) | 9 PASS ns and strict, EXIT 0; 1 WARN STANDIN_LEAF on 0x00C72600 (catalog label, cured by relabel.tsv; same as u2a) | evidence/GRADE_after_*.txt, AFTER.txt |
| pk (worktree tables) | 0 NEQ; `??3CCodaObjectBase` ADDR_CONFLICT(EQ) 0x00C33100 on the two funclet objects (pre-existing, F-NFB24-7) | evidence/PK_WT_RUN.txt, pk_new_*.tsv |
| witness / purity / passchk | done; all rows genuine/genuine; tests unchanged | evidence/WITNESS_summary.txt, PURITY.txt, PASSCHK.txt |
| ppid | 6 landed includers of CSalOpenALVoice.h (B's rows 0x00C71E10 / 0x00C71E90 / 0x00C724F0 and tests) all `same`; 0 landed files define the new macros; control 5 DIFF (the ported rows), 4 same (thin rows + funclets) | logs/ppid.txt |
| B rows regraded read-only with the header overlaid | 3 PASS ns and strict | evidence/B_ROWS_REGRADE.txt |
| land_check | pre stops only at "claim NFB27 is still claimed"; rest PASS **only with REL=nf285,rename2** (without REL: "3 row(s) would be held" = 0x00C72600 nf285, 0x00C56860 / 0x00C56CD0 rename2) | evidence/land_check_*.txt |
| tracker sim | EXPECTED_MOVES.tsv (4 lines) | evidence/TRACKER_MOVES.txt |

0x00C5B7C0 (B) does not include the header (not among the 6 includers), so it was not regraded.

Thin rows 0x00C72910 / 0x00C564B0 include the parent by its landed file name `src/compiled/00/c7/C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp`: if the file is renamed at landing, change the two #include lines.
