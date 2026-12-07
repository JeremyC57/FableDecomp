# BEH52 run uLU (re-gated for R51-A): CThingManager::OnLevelsUnload 0x00525CD0 and its TU (5 rows)

BEH51's held uLU (`batches/2026-12-07_landing_beh51_uCS/held_uLU/`), with one change: the vcall-thunk row 0x005271B0 no longer includes
0x00525CD0's row. It is now the R48-3 helper form: an unnamed-namespace helper (internal, no address) takes `&CThing::OnLevelUnload` under
0x00525CD0's own headers and macros, and the object holds the thunk and nothing else of 0x00525CD0's TU. The other four rows, the header, the
table lines, relabel, T3_PULL and the expected moves are BEH51's, unchanged (orig/ re-checked equal to this worktree's HEAD and to main).

| row | what |
|---|---|
| 0x00525CD0 | port: engine/CThingManager.h (add-only `FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD`), CThing.h `ORIGINAL_VTABLE`, STLport vectors, DEF42's functors; self CLongVector -> PDB; keeps the same-TU SaveThings stand-in (R51-A, DEBT.tsv). |
| 0x005271B0 | made-up `CSlot43Owner_Retail::func_005271b0` / `CThing::PrepareForLevelUnload_005271b0` -> `??_9@$BKM@AE` (VC7.1 vcall{172} thunk of &CThing::OnLevelUnload, slot 43 = 0x004C77D0); R48-3 helper form, no include. |
| 0x00525D90 | includes 0x00525CD0's real source (same retail TU): R37-4's NEQ OnLevelsUnload copy is now EQ; carries the SaveThings stand-in instead (DEBT.tsv). |
| 0x005252B0 | self respelt public pointer form -> PDB private reference form, row-local model, bytes unchanged (R51-C). |
| 0x004FEEC0 | CRegion::Maps as engine/CArray.h CArray<long>, binds the PDB OnLevelsUnload (R51-C / R51-D; nf310 pulled). |

## The R51-A test (scope 1)
The thunk's bytes depend only on CThing's slot order, so the thunk does not need 0x00525CD0's source. A TU that only takes
`&CThing::OnLevelUnload` (scratch first, then this row) emits `??_9@$BKM@AE` as an 8-byte pick-any COMDAT, `mov eax,[ecx] ; jmp [eax+0ACh]`,
equal to retail 0x005271B0: MATCH + test PASS under strict headers + strict leaf. pk (`PK_post.tsv`): EQ 0 / NEQ 0 / NOADDR 1 (the helper). At
HEAD this object was 0 / 0 / 0, and BEH51's include form made it NEQ 1 (the stand-in), so the thunk row is not newly NEQ.

The anonymous-namespace helper's decorated name carries a per-file hash (`?A0x...`); it is internal and has no retail address, as in the
landed R48-3 rows (e.g. 0x008C0040). It is a made-up helper name with no address; the landed R48-3 helpers (e.g. EmitUnblockableMidAttackDeletingDestructor, 0x008C0040) have no
line in rebuild/oracles/descriptive_names.tsv (grep: none) and R48-3 says "no symbol is invented", so this one takes none either.

## The stand-in that stays (R42-2 case, DEBT.tsv)
pk reads the 76-byte SaveThings stand-in copy at 0x005252B0 as NEQ in two objects, both already NEQ at HEAD:
- 0x00525CD0: in place of HEAD's NEQ 207-byte stand-in under the made-up CThingVector spelling (a changed already-NEQ copy; 76 bytes now).
- 0x00525D90: in place of R37-4's NEQ OnLevelsUnload copy, which is now EQ 0x00525CD0 (landing def37_tm DEBT.tsv's line retires).

**F39-1 (measured, logs/linkt.txt; RULINGS_NEEDED R52-1):** pk reads the copy as `strong`, not pickany: COFF COMDAT selection 1
(NODUPLICATES) in 0x00525CD0, in 0x00525D90 and in 0x005252B0's own landed self, and after this run all three use the PDB spelling. A VC7.1
link (link.exe 3077, /force:unresolved) of 0x005252B0's new object with 0x00525CD0's or 0x00525D90's gives LNK2005 on
SaveThingsOnLevelReadyForUnloading; the same links of the HEAD objects are clean (the spellings differed: CThingVector stand-in vs the public
pointer self). A pick-any stand-in (`inline`, selection 2; every COMDAT of the object stays identical) still gives LNK2005 against 0x005252B0's
NODUPLICATES self, in both link orders. For comparison, 0x00525D90 + 0x00525CD0 also give LNK2005 on OnLevelsUnload: that is the include-owner
(Option S) form, whose duplicates GOTCHAS 528 calls not real ("link and census sets take ONE object per TU"). The SaveThings one is real:
0x005252B0 and 0x00525CD0 are separate rebuild TUs.
This retires when the chain lands (0x005239C0 -> 0x00521EB0 / 0x00522160 -> 0x005252B0 on headers), when 0x00525CD0 can include 0x005252B0's
real source.

## Gates (logs/)
- Grades: `vland_strict.log` (strict headers + strict leaf): 0x00525CD0 RELOCATION_MATCH, 0x005271B0 MATCH, 0x00525D90 RELOCATION_MATCH, all
  test PASS; 0x005252B0 / 0x004FEEC0 HEADER_POLICY (row-local models, R51-C). `vland_nonstrict.log`: all 5 MATCH / RELOCATION_MATCH + PASS,
  strict leaf. No RELOC_IDENTITY. 0x00525D90 was graded with a copy of the new 0x00525CD0 source at its include path (overlay
  `work/uLU/gradeaid/include`, outside the run); at landing the include resolves to the landed file.
- pk_all: `PK_post.tsv`, `evidence/pk_post_lines.tsv` vs `evidence/pk_head_lines.tsv` (HEAD objects graded fresh by land_check pre's stale
  stage on this worktree). NEQ only as above; 0x005252B0 keeps its HEAD SavePersistentState NEQ (unchanged); 0x004FEEC0 NEQ 0.
- vtgate2: GATE2 OK. hdrcheck2: default and every pre-existing macro `=same`; the new LEVELSUNLOAD reads DIFF on its own (R51-B).
  Includer proof 108 / 108 SAME.
- Relocation symbols (`logs/relocs.txt`): as BEH51's; the two NOBIND symbols are bound by this run's two replace lines. The thunk object
  defines only `??_9@$BKM@AE` and the internal helper.
- Callers (`evidence/callers_scan.tsv`, re-run): E8/E9 sites 0x00525D12 (-> 0x005252B0), 0x00525D37 (-> 0x005271B0), 0x004FEEFC and 0x00525DC4
  (-> 0x00525CD0); all in this run; imm32 scan: no pointer to any of the three.
- Tracker simulation: EXPECTED_MOVES.tsv (3 moves), no new multi-target symbol (22 before, 22 after).
- land_check pre: stock (shim stripped) stops at exactly `holds: no claim line starts with 'BEH52'` (logs/land_check_pre.log). The no-claim
  copy with T3PORT=00525cd0:nf310 PASSes (logs/land_check_pre_noclaim.log). Pull the T3_PULL.tsv line (nf310, verbatim) before pre.
