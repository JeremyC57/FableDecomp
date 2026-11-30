# HP26 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP26 (W below). Lock owner HP26.

## Item 1: a vftable-slot reader for witness501 -- DONE (tool only; nothing lands, nothing applied: RHP25-5)
- **Tool:** W/tools/witness501.py (patched copy of r28/nf501/rv/tools/witness501.py, kept as W/tools/witness501_orig.py; unified diff
  W/tools/witness501.diff). The coordinator's copy was only read.
- **Diff summary:**
  - `obj_vftables(obj)`: every external `??_7` the object defines and its .rdata DIR32 slots. Reader: `llvm-objdump -t` (section, value,
    storage class), `llvm-objdump -h` (section sizes), and **`llvm-readobj -r`** for the relocations. `llvm-objdump -r` names a block by
    section name only and skips sections with no relocations (0x0064DA8A's object: 17 blocks for 26 sections), so its blocks cannot be tied
    to the `??_7`'s section when an object has several .rdata COMDATs (GOTCHAS nf432). llvm-readobj is the same LLVM COFF reader and labels
    each block `Section (N)`. A table runs from its symbol's value to the next symbol of its section (or the section end; HP25's reader
    had no upper bound); slot = (offset - value) / 4.
  - `one` reads the slots of the freshly compiled object inside the `try`, before CLEAN, when the leaf grades MATCH / RELOCATION_MATCH;
    `grade_src` reads them too (item 2 uses it). They are stored raw in the xr JSON (`vftables`: [[`??_7` symbol, [[slot, symbol]...]]]),
    and resolved late, against the table in use:
    - the vftable's retail address = its reloc_bindings `??_7` line (the line the row witnesses, else the symbol's single target; the
      ?A0x hash merged; HP25 slot_derive's rule); unresolved tables are counted (`no_line` / `multi_line`);
    - each slot's retail target = rtti-vtables-full.tsv (vtable_va, slot); none = `no_retail_slot`.
  - `derive`: the leaf pass is unchanged (same code, same HAND_TABLE_CHANGES files). A second pass adds the slot pairs: PAIRS.tsv rows with
    two new LAST columns (`source` leaf/slot, `vftable_slot`), table lookup with `normsym` on both sides (?A0x merged, `??_E` folded to
    `??_G`), missing pairs as **SLOT_TABLE_CHANGES_<k>.tsv** adds (separate files so they can be gated on their own; the object's own spelling;
    deduplicated on the folded key and against every leaf add; partitioned by target). A slot whose target is the row itself is listed as
    `self_target` and not added, as for leaf pairs. summary.txt gains the slot counts.
  - `control`: a row's table line reproduces through a leaf pair (as before) or a slot pair (printed `REPRODUCED_SLOT`).
  - `slots_obj <tag> <objdir> <list>`: census ingest of existing objects (no compile, no lock), slot-only xr JSONs (status CENSUS_OBJ);
    derive reads them, control skips them (no leaf grade).
  - Options `--table <file>` (derive / control read a copy of the table, for plants) and `--no-slots` (the leaf-only behaviour). Env
    `W501_OWNER` (default COORD) and `W501_COMPILE_ONLY=1` (pre / one / grade_src also run a row whose lock is free, without claiming it;
    a row another owner holds is still NOLOCK). Not changed: lock / release / pre / the leaf rule / RI.check / the HAND_TABLE_CHANGES format.
- **Controls (W/evidence/i1/):** 0x0064DA8A, 0x008C74F0, 0x004439C0, 0x0064E83F compiled on HEAD, no overlay (W/tools/job_ctl.sh;
  pre PASS 4/4; one RELOCATION_MATCH 4/4, W/rv/work/ctl4/xr). Table = HEAD reloc_bindings copy W/work/tables/rb_ctl.tsv (06:11).
  - unpatched tool (control_orig_tool.txt): the four R495-2 lines NOT_REPRODUCED, 7 of 11 reproduced;
  - patched, `--no-slots` (control_slots_off.txt): identical (4 NOT_REPRODUCED, reproduced_leaf 7): the leaf path is unchanged;
  - **patched, slots on (control_slots_on.txt): all four REPRODUCED_SLOT, 11 of 11** (0x0064DA8A slot 0 -> 0x00646567; 0x008C74F0
    `??_7CCreatureAction_RockTrollShakeAndExplode@@6B@` slot 64 -> 0x006923A0; 0x004439C0 `??_7CEnginePrimitiveHandle@@6B@` slot 0
    (single-line resolution, witness 0x0041B800) -> 0x0041C500; 0x0064E83F `?v00` slot 0 -> 0x00643DE5);
  - **planted (PLANTS.tsv, control_planted.txt), same run:** right symbol + neighbouring slot's target
    (`?ClearPrimitivesIfNecessary@CDraw2DText...` 0x00442760) NOT_REPRODUCED; wrong symbol + right target
    (`?ClearPrimitives@CDrawBase...` 0x00646567) NOT_REPRODUCED; wrong symbol at 0x008C74F0's slot 64 target NOT_REPRODUCED; the fold
    plant `??_GCEnginePrimitiveHandle@@UAEPAXI@Z 0041c500` REPRODUCED_SLOT through the `??_E` slot (the alias fold works). 12 of 15.
  - Reader cross-checks: llvm-objdump -r's .rdata block = the reader's slots on the three HP24 census objects that hold one
    (llvm_objdump_r_xcheck.txt); over all 1,400 HP24 census objects the reader's 14,445 (vftable, slot, symbol) triples equal HP25's pk_all
    reader's exactly (W/tools/reader_xcheck.py; the upper bound never bit on these objects).
- **HP25 reconciliation** (slots_obj over agentHP24/work/vtc/obj, 1,400 census objects = HP25's range, then derive with HP25's own table
  snapshot (agentHP25 work/trk/all2_head) and rec dump (all2_head/status/rec.json); derive_hp25cen_hp25table/, reconcile_hp25table.txt):
  - vftables resolved 1,983 (row_line 1,488 + single_line 495), unresolved 109 (no_line 92 + multi_line 17), slots read 14,109,
    no_retail_slot 274: **all equal HP25's figures**.
  - HP25 RECORDED 1,445 = my in-table slots 1,439 (other_witness 1,427 + same_witness 12, all exact matches) + 6 recorded self_target
    slots. HP25 candidate slots 12,390 = my missing 12,322 + 68 unrecorded self_target slots (74 self_target - 6).
  - Distinct pairs, joined on (symbol, target): HP25 4,135; derive's slot adds 4,081, **all 4,081 in HP25's set**; the 54 HP25-only pairs
    are all self_target (every emitter's own address: a row's `??_E` in its own class's vftable, e.g. `??_ECActionParam@@UAEPAXI@Z`
    0x0041C88F); new-only 0; **residual 0**. The alias fold and the folded dedupe changed nothing on this range (0 alias matches; HP25's
    exact RECORDED test agrees); missing_anon 0.
  - Rerun on the HEAD table (06:11, HP25 landed: 4 lines differ, none a slot pair of these objects; derive_hp25cen_headtable/): the same
    counts, reconcile residual 0.
  - This range is census objects, so `one`'s graded-only filter (slots only for MATCH / RELOCATION rows) is not exercised there; the
    four controls exercise it. The rec dump is HP25's (pre-HP25 landing); only the self_check column depends on it.
- derive on the four control rows (derive_ctl4/): 75 slot adds, all from 0x008C74F0's 81-slot CCreatureAction vftable (CCreatureAction
  family: not mine, RHP25-5: not applied).
- 0x0064E83F's HEAD xr JSON is kept as item 2's "before" (evidence/i1/0064e83f_HEAD_xr.json: leaf `??0CDrawMiniMap@`, one slot `?v00`).

## Item 2: the MiniMap typed-class overrides, then the ctor 0x0064E83F (in progress; see the final state below)
- **RHP24-2 grep:** no header declares `CMiniMapDisplay()`, `CFadeInFadeOutBase()`, `ClearPrimitiveHandles` or the two CDrawMiniMap overrides;
  the typed class is engine/CDrawMiniMap.h `_TYPED_PASS26` (HP25_DECLS declares the ctor). Three add-only opt-ins (HEADERS/, HEADERS.diff, 0 `-`
  lines), all asserts after the insert points already `_AT`-pinned:
  - engine/CDrawMiniMap.h `FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP26_VIRTUALS` (in `_TYPED_PASS26`): `virtual void ClearPrimitivesIfNecessary();`
    (slot 0, 0x00643DE5) and `virtual void ClearPrimitives();` (slot 1, 0x00644660); retail order needs CDrawBase's `_VSLOTS`.
  - engine/CMiniMapDisplay.h `FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS`: `CMiniMapDisplay();` (0x0082A460) and `void ClearPrimitiveHandles();`
    (0x0082A1D0).
  - engine/CFadeInFadeOutBase.h `FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR`: `CFadeInFadeOutBase();` (0x00436560).
  - Every name is in Ego_r.pdb and FableWin.pdb, character for character (`??_7CDrawMiniMap@NPlayerGui@@6B@`: Ego_d carved).
- **The ctor 0x0064E83F (rows/i2/0064e83f.cpp, NF517 K1 form):** first spelling, HEAD pragma `optimize("s",on)`: RELOCATION_MATCH 157 v 157;
  HEAD v new leaf **raw-equal** (objcmp, evidence/i2/objcmp_0064e83f.txt); strong DEF: the PDB ctor replaces the stand-in, no other strong
  symbol; vftable `??_7CDrawMiniMap@NPlayerGui@@6B@` with 2 slots = rtti-vtables-full 0x0125A634 (slot 0 0x00643DE5, slot 1 0x00644660);
  pk_all `--leaf` (header line names the PDB ctor): HEAD 1 NEQ (the handle vector dtor, leafref n) + 11 NOADDR, new 0 NEQ + 18 NOADDR (std /
  C2DBoxF pick-any, leafref n). Strict vland: HEAD HEADER_POLICY -> new RELOCATION_MATCH PASS.
- **`??_7` control (witness501 patched, evidence/i2/vt_control.txt):** HEAD object on HEAD table: v00 line REPRODUCED_SLOT; new object on HEAD
  table: v00 NOT_REPRODUCED (re-derived GONE); new on the proposed table (v00 deleted, both slot lines added): 5/5; planted (the two slot
  symbols swapped between targets): both plants NOT_REPRODUCED; HEAD object on the proposed table: both slot lines NOT_REPRODUCED.
- **F519-1 (coordinator):** the ctor alone only narrows 0x00643DE5 (its self is the stand-in `?ClearPrimitivesIfNecessary@CDrawMiniMap_Methods@@QAEXXZ`,
  no Leaf line, T3 nf378). The unit therefore also ports 0x00643DE5 and 0x00644660 onto the typed class (full Leaf lines, PDB selves); they are
  the HP26_VIRTUALS opt-in's definers, the ctor the definer of HP26_DECLS / HP26_CTOR's ctors.
- **Corrected expected tracker moves (stated before the run):** 0x00643DE5 split_unknown -> agree_pdb; 0x0064E83F split_fixable -> agree_pdb;
  0x0082A1D0 split_fixable -> agree_pdb (the stand-in callee line `?Clear@MiniMapPrimitiveStorage@@QAEXXZ` replaced by its PDB self);
  0x00644660 agree_pdb stays; 0x0125A634 agree_pdb stays; 0 NEW_SPLIT.
- **Final state of item 2 -- DONE: unit UNITS/hp26_minimap_unit (3 rows, each its own UNITS.tsv row).** Rows:
  - 0x0064E83F ctor: self `??0CDrawMiniMap@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z` becomes the PDB ctor;
  - 0x00643DE5: the CDrawMiniMap_Methods stand-in becomes `?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ`;
  - 0x00644660: self unchanged; it moves off its row-local model.
  Each row has a full Leaf line, compiles RELOCATION_MATCH on its first spelling, and its leaf is **raw-equal HEAD v new** (evidence/i2/objcmp2_*.txt).
  Each strong DEF change is the self only.
  - **Opt-in definers:** HP26_VIRTUALS lands with 0x00643DE5 / 0x00644660. CMiniMapDisplay HP26_DECLS lands with 0x0064E83F (ctor) and
    0x00643DE5 (ClearPrimitiveHandles). CFadeInFadeOutBase HP26_CTOR lands with 0x0064E83F.
  - **Strict vland (g_i2u/, mkpair on HEAD ae1554753b):** HEAD 0x0064E83F / 0x00644660 HEADER_POLICY, 0x00643DE5 PASS -> new all three
    RELOCATION_MATCH PASS. RELOC_IDENTITY is inside that grade. Tests unchanged: they are self-contained, `<cstdio>` only.
  - **pk_all `--leaf`** (the `# leaf` line names each new self): 0 NEQ in all three new objects.
    - 0x0064E83F: HEAD 1 NEQ (`??1?$vector<CEnginePrimitiveHandle>`, leafref n) -> new 0 NEQ / 18 NOADDR (leafref n).
    - 0x00643DE5: 0 copies on both sides.
    - 0x00644660: 4 NOADDR -> 4 NOADDR.
  - **Table:** TABLE_CHANGES.tsv has two lines; apply_table --dry gives `{'replace': 1, 'delete': 1} misses 0`, multi-target 21 -> 21.
    - Replace `?Clear@MiniMapPrimitiveStorage@@QAEXXZ` -> `?ClearPrimitiveHandles@CMiniMapDisplay@@QAEXXZ` at 0x0082A1D0, witness 0x00643DE5.
    - Delete the R495-2 hand line `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5 0064e83f`.
  - **HAND_TABLE_CHANGES.tsv:** the two slot adds, slot 0 0x00643DE5 and slot 1 0x00644660, witness 0x0064E83F. apply_table --dry gives
    `{'add': 2} misses 0`, multi-target 21 -> 21.
  - **witness501 re-derive (patched, evidence/i2/derive_unit/, current table):** the only missing leaf pair is the replace target and the
    only missing slot pairs are the two adds. control on HEAD's table: exactly the 2 lines changed above are NOT_REPRODUCED. No other line
    the rows witness changes.
  - **Hash-keyed lists:** no datum_witnesses / einit_anchors / einit_thunks line names the three addresses.
  - **Census:** the old spellings `??0CDrawMiniMap@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z`, `CDrawMiniMap_Methods` and `MiniMapPrimitiveStorage`
    appear in no other table line or landed row outside the unit. One table line has the stand-in callee and the unit replaces it.
  - **equiv_check** (includer closure, hclosure on HEAD: 344 rows; evidence/i2/equiv_real2.tsv / equiv_tok2.tsv / noflag_why_*.txt):
    - real HEAD v new: 0 differing once a false DIFF is set aside. 0x00CBFB7D read DIFF only because `__FILE__` expands to the repo path
      through the `inc_head` symlink. A mirror-built HEAD tree gives 0 (equiv_cbfb7d_mirror.tsv).
    - token tree: 108 rows flag. Every row whose preprocessor opens one of the headers flags: CDrawMiniMap 16/16, CMiniMapDisplay 19/19,
      CFadeInFadeOutBase 89/89. The 236 rows that do not flag never open CFadeInFadeOutBase.h (a conditional hclosure path, NOT_INCLUDED).
  - **pin_asserts:** 0 asserts moved in the three headers; every assert after an insert point was already `_AT`-pinned.
  - **`??_7` definer:** HEAD v new with plants, done above (vt_control.txt). The unit's control on HEAD's table is also in derive_unit.
  - **Definer link** (work/link/, tools/job_link.sh). The set is 0x0043B570 (it names the PDB ctor), 0x00436560 / 0x0082A1D0 / 0x0082A460
    (Leaf rows of the callees the unit names) and the unit, HEAD v new.
    - Expectation stated in the script: 0 added; the control adds exactly one duplicate, `?ClearPrimitivesIfNecessary@CDrawMiniMap...`.
    - Result: HEAD 1 = new 1 (the pre-existing `??0CFadeInFadeOutBase@@QAE@XZ` 0x0082A460 v 0x00436560), added 0; the control added exactly +1 of that symbol.
  - **Tracker** (trk_sandbox25, HEAD ae1554753b baseline v the 3-unit spec, REPO_STABLE both; work/trk/i2u.diff): 3 SPLIT_CLOSED, 1 CHANGED,
    **0 NEW_SPLIT, agree_pdb 31,985 -> 31,988**, matching the corrected expectation:
    - 0x0064E83F split_fixable -> agree_pdb;
    - 0x00643DE5 split_unknown -> agree_pdb;
    - 0x0082A1D0 split_fixable -> agree_pdb;
    - 0x00644660 agree_pdb, which gains the 0x0064E83F witness;
    - 0x0125A634 agree_pdb unchanged.
  - **T3:** T3_CLOSED.tsv closes nf378 0x00643DE5 (line 3262 at read) and nf303 0x0082A1D0 (line 755 at read). Line numbers are after the
    nf334 shift; match them by tag and address.
  - **Stop rule:** not reached; the first spelling of each row reproduced raw-equal.
- Locks held: 0x0064E83F, 0x00643DE5, 0x00644660 (LOCKS.txt). They stay held for the coordinator's landing; release with lock.sh HP26 <a> release.

## Item 3: the CDrawDamage / CDrawHighlightingTargetingCursor drawers -- diagnosis and EQ-76 probe DONE; port not started (context)
- **Why 63 v 76:** 0x0043B570 still models both drawers as one-line local classes (`unsigned char _body[0x2c - 0x28]` / `[0x48 - 0x28]`),
  so their implicit destructor has no member to destroy. Retail DeleteData 0x00443840 / 0x00443930 (76 B) first destroys the member at +0x28
  out of line:
  - Damage: `lea ecx,[ebx+28h] ; call 0x0043FCF0`, which is `??1?$_List_base<SDamageValue>`, the DamageValues list base, called out of line;
  - HTC: `call 0x00A01C10`, which is `??1CBaseIntelligentPointer@@UAE@XZ`, the PTargetedThing pointer at +0x28.
  After that call both copies tear down the CDrawBase handle vector and free the block (their loop top is 16-byte aligned). The 63 B
  copies lack the member call and the alignment pad, and they load esi/edi in the other order. Disassembly: evidence/i3, shown in the terminal only.
- **Probe (evidence/i3/probe_headers/, PROBE_HEADERS.diff, 0043b570_scratch.cpp, probe_0043b570.diff):**
  - the two one-line models are replaced by the shared headers, with two add-only probe opt-ins:
    - `FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP26_DECLS` declares the ctor (0x0064D3DA) and an explicit-specialization **declaration**
      `template<> std::_List_base<SDamageValue, allocator<SDamageValue> >::~_List_base();`, so the list base dtor is called out of line at
      0x0043FCF0 without a TU-wide list macro. The file's one unpinned assert is pinned `_AT(33)`, its HEAD line.
    - `FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_HP26_DECLS` declares the ctor (0x006542A4). The header's
      CIntelligentPointer member already gives the out-of-line `??1CBaseIntelligentPointer@@UAE@XZ`.
  - The scratch 0x0043B570 was compiled with the overlay; its leaf stays **raw-equal** to HEAD (3,661 B).
  - **pk_all `--leaf`** (HEAD v probe; evidence/i3/pk_{head,i3}_0043b570.tsv): **DeleteData<CDrawDamage> 0x00443840 and
    <CDrawHighlightingTargetingCursor> 0x00443930 read NEQ 63 v 76 -> EQ 76 v 76.** NEQ 6 -> 4 and EQ 107 -> 109. The Reset copies
    0x004446E0 / 0x004448A0 stay EQ 103. The `??_G` copies become 78 B (retail 0x00442D50 / 0x00442E60 are 78 B). They read NOADDR because
    no table line names them; the `??1` copies are 58 B, NOADDR.
  - objcmp: 6 BODY_DIFFs, all of them these drawers' `??1` / `??_G` / DeleteData copies.
- **Not done (context ran short):**
  - porting the rows that would land the opt-ins with a definer (the pair form);
  - the gates (equiv_check over the two headers' closure, r449d strict count, definer link, tracker).
  - Open point for that port: `??1?$_List_base<SDamageValue>` becomes a **new unresolved external** in 0x0043B570's object. 0x0043FCF0 is
    not landed (catalog: 62 B, no self), so no landed row defines it.
    - The Damage port therefore needs a 0x0043FCF0 row.
    - Or the explicit-specialization declaration needs a ruling: is it a header form, or should a row instantiate `~_List_base` there?
    - The HTC half has no such gap: `??1CBaseIntelligentPointer@@UAE@XZ` is already referenced by landed rows (table witness 0x00692F30).
  - Rows for the port, per the brief: Damage `??_G` 0x00442D50 / DeleteData 0x00443840 / Reset 0x004446E0 / ctor 0x0064D3DA; HTC `??_G`
    0x00442E60 / DeleteData 0x00443930 / Reset 0x004448A0 / ctor 0x006542A4. None is locked or edited.
