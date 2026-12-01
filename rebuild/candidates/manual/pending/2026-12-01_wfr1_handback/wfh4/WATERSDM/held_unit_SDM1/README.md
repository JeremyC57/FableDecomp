# Unit SDM1 = F-WB1-SDM (WH4B-WATERSDM, workflow wfh4; HEAD = the current repo copy; tracker base = lwb1/post_trk/trk/after.json)

One row, one unit. 0x00CD3F40 `CScriptDefinitionManager::Set` keeps its self. The static it resets was reached through the address
0x0143E920 typed as a number (purity `baked_address`); it is now the member `CScriptDefinitionManager::PClass`, a relocation.
**HELD pending RN-WH4B-1 (RESULTS.tsv verdict `HELD`): every gate passes except "0 new splits"; the table add gives 0x0143E920 a
second spelling.** On a yes the coordinator sets the verdict to ACCEPT and lands the unit unchanged.
- `?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A` is in one PDB set: Ego_d
  (egod_carved_names.tsv line 29844). It is not in egor_pdb_names or fablewin_pdb_names, which name only its dynamic initializer and
  atexit destructor. One PDB set: used as proven, no descriptive line.
- Self `?Set@CScriptDefinitionManager@@SIXPAV1@@Z`: Ego_r.pdb + FableWin.pdb, unchanged.
- Discharges HEADER_QUEUE line `F-WB1-SDM engine/CScriptDefinitionManager.h 00cd3f40`. HOLD_ROWS.tsv line 46 of
  pending/2026-11-25_nf415_handback is answered.

## Header (HEADERS/, HEADERS_SDM1.diff against the current repo copy; add-only: 6 lines added, 0 removed)
- `FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS`, in the protected section after ErrorCallback (the wfb1 overlay text, byte-equal to
  ov/sdm): `static CCountedPointer<CScriptDefinitionManager> PClass;`. Declaration only; the includer supplies engine/CCountedPointer.h.
- The macro is new (grep of rebuild/, tools/, docs/). pin_asserts: pinned 0 (the one assert is already `_AT(23, ...)`).

## Row (rows/00cd3f40.cpp v orig/00cd3f40.cpp)
- The wfb1 draft unchanged: the `#define CScriptDefinitionManager_PClass (*(CCountedPointer<...>*)0x0143e920)` line goes, the macro
  define is added before the header include, the body is `PClass.Reset(manager);`, and the PClass comment is rewritten.
- Test: unchanged, tests/ is empty (a stale standalone model, DEBT, R-WFB1-TEST). First probe passed; 1 probe used.

## Gates (evidence/)
- **vland** (vland/): RELOCATION_MATCH PASS on both sides, non-strict and strict.
- **leaf, relocation-masked** (maskcmp/00cd3f40.txt): 12 / 12 bytes, MASKED_EQUAL, 0 unmasked differences. Relocations 1 -> 2: the new
  one is DIR32 at +0x2 to `?PClass@CScriptDefinitionManager@@...@@A`, and HEAD's bytes hold 0x0143E920 there. The Reset call's REL32 is
  unchanged.
- **purity** (purity/purity.txt): HEAD genuine with baked 0x0143E920 (grade baked_address), new genuine with none.
- **.drectve**: equal. **Symbols**: defined set equal; undefined gains only PClass (syms/).
- **pk_all --leaf** (pk/, pk_addrs/): `# leaf` names the self; 0 copies on both sides, 0 NEQ.
- **vftables**: none on either side (slots/: 0 vftables, 0 slot lines).
- **layout**: no row-local model on either side (HEAD already used the engine headers), so R484-1 has nothing to compare.
- **definer link** (link/; EXPECT.txt; the run of record repeats a first run that raced the writing of EXPECT.txt, kept as run1_*.txt):
  - 11 ext HEAD objects + 0x00CD3F40 HEAD v new: duplicates 1 -> 1, added 0, as stated;
  - control: added exactly 1, the self; control_head: added 1, the same symbol; both as stated;
  - unresolved by unique mangled name: 34 -> 35, the one new name is PClass, as stated (no landed object defines the static yet).
- **callee pairs** (callee/): differential = one added pair (PClass, 0143e920). Absolute: Reset -> 00cd43a0 is the target's SELF
  (agree_pdb); PClass -> 0143e920 is NOT_BOUND at HEAD (the target is `standin`), which is the table add below.
- **name_gate**: FAIL(1) -> PASS.
- **table** (TABLE_CHANGES.tsv, table/rederive.txt, apply_table_dry.txt):
  - the one line witnessed by 00cd3f40 (Reset, 00cd43a0) REPRODUCES;
  - add (PClass, 0143e920, 00cd3f40). apply_table --dry: `{'add': 1}` misses 0, multi-target 21 -> 21;
  - R495-2 counts: 0x0143E920 has 1 spelling before (`?g_pointer_0143e920@@3UCCountedPointerStatic@@A`, witness 0122aeb0) and 2 after.
- **old-spelling census** (census/old_spelling.txt): no symbol is dropped. The number 0x0143E920 stays typed in this row's test only;
  0x0122AEB0 keeps its extern stand-in. rebuild/oracles/data_vas.tsv line 5429 names the stand-in for this VA (a derived list: the
  coordinator's regeneration will read both spellings).
- **includers** (includers/, equiv/, objeq/): closure 5 rows. equiv real 0 / 5 differ; token 5 / 5 flag. objeq HEAD v overlay on all
  four other includers (00cd3ec0 00cd3ee0 00cd42e0 00cddcb0): 4 / 4 SYMS_EQUAL SECTIONS_EQUAL.
- **hash-keyed lists**: 0 lines for 00cd3f40 or 0143e920 in datum_witnesses, einit_anchors and einit_thunks.
- **T3** (T3_PULL.tsv; t3_grep.txt, every column): nf415 3316 names 0x00CD3F40 in column 2 (pull_and_restore without it); nf366 2810
  names 0x0143E920 in column 2 (pull_and_restore with the remaining work).
- **tracker** (tracker/; EXPECT.txt written first):
  - 1 changed address, as stated: 0143e920 standin -> split_fixable, spellings 1 -> 2. trkdiff prints it as NEW_SPLIT;
  - 00cd3f40 and 00cd43a0 stay agree_pdb; agree_pdb stays 32,809; standin 8,390 -> 8,389, split_fixable 3,668 -> 3,669;
  - the shadow table differs from the repo's by exactly the one added line; repo inputs stable (stable.txt).
- **land_check pre**: not run (its stale stage runs `git show`). Screen re-implemented: 0 hits. orig/, head/payload.json and the
  header base equal the repo at hand-back (cmp_at_handback.txt).

## The ruling this unit needs (RN-WH4B-1, `<folder>/RULINGS_NEEDED.tsv`)
- The brief asks for 0 new splits. This unit makes one, at a datum: 0x0143E920 goes from one stand-in spelling to stand-in + PDB.
- It is the case R495-2 describes (a binding a landed object has gets its line even when it raises a spelling count), and the
  wfb1 hand-back predicted it. The stand-in's only binder is the atexit destructor 0x0122AEB0 on a row-local class.
- The split closes when 0x0122AEB0 and its dynamic initializer 0x01224CD0 are ported as the TU that defines the static
  (pattern: landed 0x0121A2DC, `CStartupDefinitionManager::PClass`). That is a static-init unit with hash-keyed lists and was out of
  this item's two rows: HEADER_QUEUE_ADD F-WH4B-2, PRIORITY.
- If the answer is "land now", nothing else is open: set RESULTS to ACCEPT. If it is "wait", the unit lands unchanged together with
  that port.

## Locks / landing
- Lock 00cd3f40 (WH4BWATERSDM) was taken with the marker absent and is released at hand-back.
- Lands: rows/00cd3f40.cpp, HEADERS_SDM1.diff, TABLE_CHANGES.tsv (1 add). T3: restore nf415 3316 without 0x00CD3F40; restore nf366 2810
  with the remaining work. HEADER_QUEUE F-WB1-SDM: done.
