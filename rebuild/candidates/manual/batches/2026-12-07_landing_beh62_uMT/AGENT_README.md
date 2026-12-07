# BEH62 run uMT (land_scripted): R56-4, 0x013CA894 respelt to Ego_d's PActiveScript (2 rows, 0x009D8890 / 0x009D87F0; unblocks nMT 0x009D8690)
| row | self (unchanged) | old spelling of 0x013CA894 | new |
|---|---|---|---|
| 0x009D8890 | ?MicroThreadStackSize@MicroThreadDetails@MicroThread@@UBEIXZ | extern ?g_pActiveMicroThread@MicroThread@@3PAVMicroThreadInfo@1@A (made-up) | `static MicroThreadDetails* PActiveScript;` -> `_PActiveScript` |
| 0x009D87F0 | ?SwitchToMicroThread@MicroThread@@YI_NPAVMicroThreadInfo@1@@Z | `static MicroThreadInfo* ActiveThread;` -> `_ActiveThread` (descriptive) | `static MicroThreadDetails* PActiveScript;` -> `_PActiveScript` |
- Name: Ego_d.pdb S_LDATA32 `PActiveScript` in lib_microthread.obj, type MicroThread::MicroThreadDetails* (one PDB, used as proven: R56-4; the
  Anniversary PDB has the same record, `pending/2026-11-18_egod_asm_009d8650/NAME_FIXES.tsv` line 3).
- Form: S_LDATA32 is a TU-static. All four retail referencers (0x009D8620, 0x009D8690, 0x009D87F0, 0x009D8890; evidence/retail_refs.tsv, whole-PE
  scan) are in retail's lib_microthread TU, so each row declares the static as retail did. VC7.1 names a static datum in C form, `_PActiveScript`
  (namespace and type do not enter it), so one spelling binds the address. 0x009D87F0 needs the static: its comment shows an extern global
  changes the store order. A mangled extern `?PActiveScript@MicroThread@@3PAVMicroThreadDetails@1@A` in the other rows would only make a new split.
- 0x009D8890 also gets a `// Leaf:` line (it had none, so strict leaf failed on the short HEAD leaf), and `struct MicroThreadDetails` becomes
  `class` (the PDB type is a class: ??_R0?AVMicroThreadDetails@MicroThread@@@8). Both tests rename the global; they stay self-contained.
- TABLE_CHANGES: replace `_ActiveThread -> _PActiveScript` (witness 009d87f0); delete `?g_pActiveMicroThread@...` (witness 009d8890). No other
  landed source or binding names either old spelling. No T3 line: T3_PORT_QUEUE.tsv and the T3_CLOSED_*.tsv files name none of 013ca894 /
  009d8890 / 009d87f0 / 009d8690 (the queue's one MicroThread hit is nf301 on 0x00CB7940, unrelated). The tracker's T3 tier for 013ca894 is the
  split itself, which this run closes. The NAME_FIXES_QUEUE line `PRIORITY beh60 0x013CA894` retires.
- data_vas.tsv line 5091 (0x013CA894 bound ?g_pActiveMicroThread@...) is generated (crawl/build_data_vas.py): the coordinator regenerates it.
## Gates
- vland --recheck-landed, strict headers + strict leaf: RELOCATION_MATCH + PASS x2, no WARN (logs/vland_new.log). 0x009D87F0's disassembly
  is identical to HEAD's object.
- pk_all, worktree bindings (PK_post.tsv) and main-repo HEAD bindings after the 23:01 landing (logs/pk_main.txt): 0x009D8890 EQ 0 / NEQ 0. 0x009D87F0 NEQ 1: `?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z`
  (pick-any copy, 25 v 24 bytes, not leaf-referenced). It is not gained: HEAD's landed 0x009D87F0 object emits the same copy, symeq-identical
  (7d3a9990b09c, relocations included), and pk_all on the HEAD object gives the same NEQ line.
- vtgate2 GATE2 OK 2 / 2. Relocation symbols (logs/relocs_hint.txt): `_PActiveScript` -> 013ca894 once the table applies.
- Tracker (trksim2): 013ca894 split_unknown -> agree_unverified. Not agree_pdb: the tracker's name sets hold no S_LDATA32 records
  (egod_carved_names.tsv is PUB32 only). RULINGS_NEEDED 1 asks how the tracker should count it; no DESCRIPTIVE_NAMES line is added (R56-4).
- Witness (witsim): 3 / 3 table lines reproduced, 0 rows miss a pair, control 0 NOT_REPRODUCED. Witness sweep 0 missing.
- land_check pre (no-claim copy): PASS. No header touched.
