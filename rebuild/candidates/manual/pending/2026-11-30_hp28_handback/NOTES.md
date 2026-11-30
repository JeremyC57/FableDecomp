# HP28 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28 (B below). Lock owner HP28.
Tools: HP27's tools/ copied (paths agentHP27 -> agentHP28, token HP28_TOKEN_), HP26's job_i2* as hp26_job_i2*.sh (reference only).
HEAD: started on e7d87e91b3 (HP27 not yet in); coordinator "HEAD moved" to 9f6581729d (HP27 landed) during item 1.

## Item 1: the QuestInfo override opt-in and ctor 0x0064F659 (R520-1, F520-1)
- **0x00644D0E's own self (read first):** no `// Leaf:` line, but its object's graded symbol and the rec dump self_leaf are the PDB name
  `?ClearPrimitivesIfNecessary@CDrawQuestInfo@NPlayerGui@@UAEXXZ` (agree_pdb; Ego_r + FableWin). Not a stand-in: not ported (unlike F519-1's
  0x00643DE5). Retail 0x0125A688: slot 0 = 0x00644D0E, slot 1 = 0x00442760 (CDrawBase::ClearPrimitives, agree_pdb) (rtti-vtables-full.tsv).
- **Header (HEADERS/, HEADERS.diff; all `+` lines):** engine/NPlayerGui_CDrawQuestInfo.h
  - `FABLE_RETAIL_CDRAWQUESTINFO_HP28_VIRTUALS` (new, declaration only): `virtual void ClearPrimitivesIfNecessary();` (slot 0) after the
    CTOR_PASS23 ctor (CTOR_PASS23 is defined by landed rows 0x0043B570 / 0x00650E98, so a new opt-in: RHP15-6).
  - `FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE` (new; NOT declarations-only: a member type swap, RHP14-1 body change): `EPlayerGuiMode GuiMode;`
    (Ego_r's type, struct_layouts_egor.tsv) in place of the default `unsigned char GuiMode[4];` (kept as the #else line, unchanged). Same 4
    bytes at +0x28 (size assert `_AT(133)` sizeof 0x5c unchanged; the +0x28 store reads in the leaf). Why it is needed: t1 (the default array
    with a `GuiMode()` mem-initializer) compiled DIFFER 128 v 131, the only missing instruction retail's `mov dword ptr [esi+28h],ebx`
    (VC7.1 emits no store for a value-initialised array member); t2 with the enum emits it. The includer declares the enum (engine/CPlayerGui.h
    with FABLE_RETAIL_CPLAYERGUI + _GUIMODE).
- **Rows:** B/rows/i1/0064f659.cpp (NF517 K1 form) and B/rows/i1/00655b33.cpp (0x00655B4E's NF518 form: explicit instantiation of the
  STLport _List_base ctor for CCountedPointer<CQuestInfoElement>, the callee the ported ctor now names; its old self is the stand-in
  `?std_list_allocate_sentinel_0x10@@YIPAPAXPAPAXPAX1@Z`, so porting the ctor alone would leave the new callee spelling with no definer).
- **NF518 guard (0x00655B33):** rel32 sites (tools/callsites.py): 0x0064F6B8 (the ctor) and 0x006567E1 inside 0x006567DA, an uncatalogued
  `list(const allocator&)` wrapper (push esi / push arg / call / ret 4) between the QuestInfo element GetType rows; 0x006567DA itself has 0
  rel32 sites and 0 absolute references in the image (dead COMDAT). The only live caller builds CDrawQuestInfo::Elements: guard passes.
- **Spelling probe t3 (rejected):** FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE instead of _OUTOFLINE: leaf raw-equal to t2 and no
  non-CRT UND, but pk_all gains NEQ copies HEAD lacks (?clear<CQI elem> 0x00441140, ??1CCountedPointer<CQI elem> 0x0043E1C0), so not used.
- **Item 1 result -- DONE: unit UNITS/hp28_questinfo_unit (2 rows, each its own UNITS.tsv row: 0x0064F659, 0x00655B33).** HEAD sides on
  9f6581729d / 2d9a2b1dff (HP27 landed; neither row's source, test or include closure changed: obj_h1 compiled after the HEAD move, and the
  coordinator's 2d9a2b1dff move changed only the table).
  - **Grades:** both RELOCATION_MATCH on the first spelling with the header (witness501s grade_src, rv/work/i1n); 0x0064F659 131 v 131,
    0x00655B33 27. **Leaf raw-equal HEAD v new** both (evidence/i1/objcmp_*.txt). Strong DEF change = the self only (0x0064F659: the PDB
    ctor replaces the stand-in; 0x00655B33: the stand-in strong function gives way to the pick-any explicit instantiation, as 0x00655B4E).
  - **Vftable:** `??_7CDrawQuestInfo@NPlayerGui@@6B@` 2 slots: 0 `?ClearPrimitivesIfNecessary@CDrawQuestInfo@NPlayerGui@@UAEXXZ`, 1
    `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ` = retail 0x0125A688 (0x00644D0E, 0x00442760). HEAD's was 1 slot `?v00@CDrawQuestInfo@..`.
  - **pk_all --leaf** (`# leaf` names the self; evidence/i1/pk_{head,new}_0064f659.tsv): HEAD 1 NEQ + 23 NOADDR -> new 1 NEQ + 25 NOADDR;
    the one NEQ is the same on both sides (`??1?$vector<CEnginePrimitiveHandle>` 0x00440C40, pickany, leafref n, reach n: HEAD debt, RHP25-2).
    0x00655B33: 0 EQ / 0 NEQ, NOADDR pick-any allocator copies only (leafref n).
  - **Strict vland** (root_head / root_new, per-entry mirrors work/inc_head / inc_new): 0x0064F659 HEADER_POLICY -> RELOCATION_MATCH PASS;
    0x00655B33 PASS -> PASS. Non-strict new: PASS both.
  - **equiv_check** (hclosure on the HEAD mirror: 42 rows reach NPlayerGui_CDrawQuestInfo.h): real HEAD v new **0 differing**; token tree
    (HP28_TOKEN in the edited header): **42 of 42 flag** (47 lines with tests). evidence/i1/equiv_{real,tok}.tsv.
  - **pin_asserts:** 0 moved (the three asserts are `_AT(131..133)` already).
  - **Table (witness501s derive / control, table copy work/rb_head.tsv = 2d9a2b1dff; rec = my base1 baseline):** missing leaf pair = the
    `_List_base<CQI elem>` ctor at 0x00655B33 (TABLE_CHANGES replace of the CRetailElementList line, which the new object NOT_REPRODUCEs);
    missing slot pair = slot 0 (HAND_TABLE_CHANGES add); slot 1 is in the table under another witness (no add, a dup otherwise).
    apply_table --dry: TABLE_CHANGES `{'replace': 1} misses 0`, HAND `{'add': 1} misses 0`, multi-target 21 -> 21 (UNITS/.../apply_table_dry.txt).
  - **`??_7` definer (RHP10-7):** control on the proposed table (rb_prop): new 3/3 reproduced (2 leaf + 1 slot); HEAD object on it: the two
    changed lines NOT_REPRODUCED; **planted** (slot symbols swapped between 0x00644D0E / 0x00442760, evidence/i1/PLANTS.tsv): exactly the 2
    plants NOT_REPRODUCED. Scope: the table's only `??_7CDrawQuestInfo` line is witnessed by 0x0064F659; no other row's text changes (equiv 0).
  - **Definer link** (tools/job_i1l.sh, stated in the script first; set = HEAD objects of 0x0043B570, 0x00644D0E, 0x0064CC65, 0x0042AB58,
    0x0042AB73, 0x0099AED0, 0x00443F90, 0x00440D70, 0x00442760 + the unit HEAD v new): duplicates 0 -> 0, added 0; control (+ a second
    copy of the new 0x0064F659 object) added exactly 1, the PDB ctor, as stated. Unresolved (evidence/i1/link_unresolved.txt): 82 -> 78, 0 new;
    gone ?v00@CDrawQuestInfo, ??0CRetailElementList, ??0CDrawBase@..PAX, and the PDB ctor that 0x0043B570 references (now defined).
  - **The one new object UND (RULINGS_NEEDED HR1, informational):** the new 0x0064F659 object has `U ??1?$_List_base<CCountedPointer<CQuestInfoElement>>`,
    referenced only by the unreferenced pick-any `??1?$list<...>` copy (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE declares the base dtor; HEAD has
    the same shape for list<long>, defined by 0x0042AB73). The link never pulls it (not in the unresolved set). No landed row defines it:
    the retail homes are the stand-in `~list` rows 0x00442330 / 0x00443290 (both call clear 0x00441140; identical bodies), naming-lane items.
  - **Hash-keyed lists:** none names 0x0064F659 / 0x00655B33 (grep -i). **T3:** no T3_PORT_QUEUE line names either address. T3_CLOSED: none.
  - **Census:** old spellings `??0CDrawQuestInfo@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z`, `?std_list_allocate_sentinel_0x10@@..`,
    `??0CRetailElementList@NPlayerGui@@QAE@ABUSAllocator@@@Z` appear only in the unit's own rows / test and the replaced table line (other
    QuestInfo rows use a local `CRetailElementList` type name but bind no ctor of it). New spellings: the PDB ctor (table-bound, 0x0043B570);
    the `_List_base<CQI elem>` ctor named by no landed row but the unit.
  - **Tracker** (trk_sandbox25 base1 = HEAD 2d9a2b1dff v the unit spec work/spec_i1.json, catalog line first, the HAND add as table_add_file;
    REPO_STABLE both; expectations evidence/i1/EXPECT_i1.txt): **0x0064F659 split_fixable -> agree_pdb, 0x00655B33 split_unknown -> agree_std,
    0x00644D0E CHANGED (gains the 0x0064F659 witness), 0 NEW_SPLIT; agree_pdb 31,996 -> 31,997** (evidence/i1/trkdiff_i1.tsv). As stated.
  - Locks held for the landing: 0x0064F659, 0x00655B33.
- Departure (recorded): one shell call began with `sleep 0` (no wait; a slip against the no-sleep rule).

## Item 2: SLOT_QUEUE's five header_lane items -- 2 GATED (unit UNITS/hp28_defslots_unit), 3 CHoverable to a ruling (HR2)
- **Headers (add-only opt-ins; HEADERS/, HEADERS.diff):**
  - engine/CFrontEndDef.h `FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS`: `public: virtual unsigned long GetSizeofClass();` (slot 20; FableWin
    `?GetSizeofClass@CFrontEndDef@@UAEKXZ`, one PDB: used as proven, owner 2026-11-30; CDefClassBase.h declares the pure slot-20 virtual).
  - engine/CObjectFamilyDef.h `FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS` (inside the `_REWARD_PICKUP_PASS27` class): `virtual void
    Transfer(CPersistContext& context);` (slot 18; Ego_r + FableWin). Its one assert was unpinned: pin_asserts made it
    `FABLE_STATIC_ASSERT_AT(16, ...)` (its HEAD line; the only `-` line of the diff).
- **Rows** (rows/i2; each its own unit row): 0x00431E30 `return sizeof(CFrontEndDef);` on the header (MATCH 6 v 6, the header's sizeof is
  0x54); 0x0046C294 `ctx.Xfer_0046c2a4(&Objects);` on the header class, pointer -> reference (R489-3: the body only forwards ctx), with
  HEAD's local `CPersistContext { Xfer_0046c2a4 }` model kept for the stand-in callee 0x0046C2A4 (split_unknown; its respell is that row's,
  F520-2; DEBT line). No `??_7` is emitted by either row (out-of-line virtual definitions only).
- **Gates:**
  - grade_src: both first spelling (MATCH / RELOCATION_MATCH 16); **leaf raw-equal HEAD v new**, the strong DEF change is the self only
    (evidence/i2/objcmp_*.txt); new objects define only the self (0x0046C294 one UND: the HEAD callee spelling). pk_all: no copies.
  - Strict vland (root_head / root_new2): 0x00431E30 HEADER_POLICY -> MATCH PASS; 0x0046C294 HEADER_POLICY both, WARN set 2 -> 1
    (CObjectFamilyDef gone; SHARED_HEADER_AVAILABLE CPersistContext stays): not worse.
  - equiv_check (hclosure on the HEAD mirror: 6 rows reach the two headers; the two rows' HEAD text includes neither): real 0 differing;
    token tree (a token in each header, inc_tok2): 6 of 6 flag (0x00432E50 through its test only).
  - Slot witnesses confirmed with the witness501s slot reader on fresh HEAD objects of the emitters (slots_obj cen2): 0x00431E40
    `??_7CFrontEndDef@@6B@` slot 20 = `?GetSizeofClass@CFrontEndDef@@UAEKXZ` (retail 0x01230FBC slot 20 = 0x00431E30); 0x0045851D
    `??_7CObjectFamilyDef@@6B@` slot 18 = `?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z` (retail 0x01234A84 slot 18 = 0x0046C294).
    derive (table 2d9a2b1dff): both `missing` -> HAND_TABLE_CHANGES 2 adds (witnessed outside the run); `apply_table --dry` `{'add': 2}
    misses 0`, multi-target 21 -> 21. The rows' own leaf line (?Xfer_0046c2a4, witness 0x0046C294) re-derives on both sides: TABLE_CHANGES empty.
  - Definer link (tools/job_i2g.sh, stated first; set = HEAD objects of 0x00431E40, 0x0045851D, 0x0046C2A4 + the unit HEAD v new):
    duplicates 0 -> 0, added 0; unresolved 36 -> 34: the two PDB slot symbols GONE, nothing new; control (+ a second copy of the new
    0x00431E30) added exactly 1 (`?GetSizeofClass@CFrontEndDef@@UAEKXZ`), as stated.
  - Census: old selves `?GetSizeofClass@CFrontEndDef@@QAEHXZ` / `?Transfer@CObjectFamilyDef@@QAEXPAVCPersistContext@@@Z` only in their own
    rows (and a comment in 0x0046C4A4); no table line. Hash-keyed lists: none. T3: no line names either address. Catalog: unchanged.
  - Tracker (base1 v spec_i2.json with the 2 HAND adds; expectations evidence/i2/EXPECT_i2.txt): **0x00431E30 / 0x0046C294 rtti_identified
    -> agree_pdb, 0 NEW_SPLIT, agree_pdb 31,996 -> 31,998** (evidence/i2/trkdiff_i2.tsv). As stated.
- **CHoverable (0x0055BAE0, 0x0055BBF0, 0x0055BDE0): stopped for a ruling (RULINGS_NEEDED HR2).** engine/CHoverable.h is the generated flat
  global struct (no virtuals, no NUISystem); a NUISystem::CHoverable branch needs the CComponent base chain (155 slots), for which no
  engine header exists: a layout / new-class change, so not written. No lock taken.

## Item 3 (after "HEAD moved" 9f6581729d): the Damage / HTC ctors 0x0064D3DA and 0x006542A4 -- DONE: unit UNITS/hp28_drawer_ctors_unit (3 rows)
- Rows (rows/i3; no header edit: HP27's `_HP27_DECLS` opt-ins are in the repo): 0x0064D3DA on engine/NPlayerGui_CDrawDamage.h (K1 form, CDrawBase
  CTOR / VSLOTS / HANDLES, FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE); 0x006542A4 on engine/NPlayerGui_CDrawHighlightingTargetingCursor.h (K1 form,
  CINTELLIGENTPOINTER + _CTOR_OUTOFLINE, VECTOR_RESIZE_ONE_DECL; `CurrentColour(0, 0, 0, 0xff)` = retail's R, G, B, A byte stores;
  CursorType `HIGHLIGHTING_CURSOR_NONE`); and **0x00655B18** (the Damage list-base ctor callee; stand-in self `?std_list_allocate_sentinel_0x14@@..`)
  as the explicit instantiation of `_List_base<SDamageValue>`'s ctor (0x00655B4E / 0x00655B33 form) so the new callee spelling has a definer.
  NF518 guard: rel32 sites 0x0064D3F8 (the ctor) and 0x00655E99 in 0x00655E92, an uncatalogued list wrapper with 0 rel32 / 0 absolute refs.
  HP27_LIST_BASE_DTOR_DECL is not needed: LIST_BASE_OUTOFLINE declares the base dtor (the pick-any ~list copy's UND resolves to the landed 0x0043FCF0).
- Gates: grade_src RELOCATION_MATCH on the first spelling, all three (42 / 83 / 27); **leaf raw-equal HEAD v new** (evidence/i3/objcmp_*.txt),
  strong DEF change = the self only. Vftables `??_7CDrawDamage@NPlayerGui@@6B@` / `??_7CDrawHighlightingTargetingCursor@NPlayerGui@@6B@`, slots 0/1
  = CDrawBase's ClearPrimitivesIfNecessary / ClearPrimitives = retail 0x0125A5A4 / 0x0125A720 (0x00644627, 0x00442760; both pairs in the table
  under other witnesses). HEAD's were 1-slot `?v00` stand-ins (no table line).
  - pk_all --leaf: Damage HEAD 1 NOADDR -> new 4 NOADDR, 0 NEQ; HTC HEAD 1 NEQ (~vector<CEPH> 0x00440C40) + 11 NOADDR -> new 0 NEQ + 2 NOADDR;
    0x00655B18 new 6 NOADDR (allocator pick-anys). 0 leaf-referenced NEQ.
  - Strict vland (root_head both: no header change): 0x0064D3DA / 0x006542A4 HEADER_POLICY -> RELOCATION_MATCH PASS (HP27's DEBT rows for r449d
    leave); 0x00655B18 PASS -> PASS. equiv_check / pin_asserts: not applicable (no header edited).
  - Table (derive / control on 2d9a2b1dff's table): TABLE_CHANGES 3 lines (replace the CRetailList_node0x14 ctor line with `_List_base<SDamageValue>`
    at 0x00655B18; replace `??_7CDrawDamage@@6B@` -> `??_7CDrawDamage@NPlayerGui@@6B@` at 0x0125A5A4 (Ego_d carved name); delete the
    `??0CIntelligentPointer_CThing` line at 0x004A96F0: the ctor now binds the target's landed self, already recorded under witness 0x004E2250);
    apply_table --dry `{'replace': 2, 'delete': 1} misses 0`, 21 -> 21. No slot add (both slot pairs present). Control on the proposed table:
    new 3/3; HEAD on it: the two replaced lines NOT_REPRODUCED; plant (Damage slot-0 symbol at slot-1's target): NOT_REPRODUCED. derive on the
    proposed table: 0 leaf adds, 0 slot adds, both vftables resolve (row_line).
  - Definer link (tools/job_i3g.sh, stated first): duplicates 0 -> 0, added 0; control +1 (the HTC PDB ctor) as stated; unresolved 85 -> 77,
    0 new (gone: both PDB ctors 0x0043B570 references, the CDrawBase / CRetailList / CIntelligentPointer_CThing stand-ins, both `?v00`).
  - Census: `CRetailList_node0x14`, `??_7CDrawDamage@@6B@`, `??0CIntelligentPointer_CThing@@..` table lines only witnessed by the unit rows;
    `std_list_allocate_sentinel_0x14` in the unit row and two comments (0x006543AF, 0x006543FF). Hash-keyed lists: none.
  - Tracker (base1 v spec_i3.json, catalog line first; EXPECT_i3.txt): 0x0064D3DA / 0x006542A4 split_fixable -> agree_pdb, 0x00655B18
    split_unknown -> agree_std, 0x0125A5A4 agree_std -> agree_pdb, 0x004A96F0 SPLIT_NARROWED 7 -> 6 (R513-2: not a new split); 0 NEW_SPLIT;
    **agree_pdb 31,996 -> 31,999**.
  - T3: nf432 (line 3554 at read) names 0x0064D3DA in its reason column (the old list-copy NEQ); T3_PULL.tsv: pull and restore without that clause.

## Item 4 (no compile): HP27's 1,283 pdb_name slot pairs by NF520's kinds -- SLOT_PDB_CLASSES.tsv (evidence/i4/SLOT_PDB_COUNTS.txt)
- tools/slot_pdb_classes.py over agentHP27/evidence/i3/p12/SLOT_OTHER.tsv (class pdb_name), fresh selves from base1's rec dump (+ the
  witness501 one-spelling fallback), both symbols demangled with llvm-undname (scope = class::member; `??_E`/`??_G` = deleting dtor).
- **Counts: port_onto_header 532, header_lane 396, unclassified 231, folded 60, not_respell 59, same_scope 5 (= 1,283).**
  - folded: another spelling at the target is a PDB name of a different class (mostly `??_E<derived>` at a shared base `??_G`, e.g.
    0x005508B0 CIVCountedPointeeBase): leave, list (NF520 rule).
  - port_onto_header / header_lane: an engine header for the slot symbol's class exists and does / does not declare the member (a `virtual ~C`
    for deleting dtors). Most of both are rows whose self is a free-function stand-in (`?C<Class>_scalar_deleting_destructor@@YI..`): sub-bucket
    `self_free_function` / `scope_differs`; a same-scope letter / const / ptr->ref / int-width difference is the minority (bucket column).
  - not_respell: same scope, signature beyond R489-3 (50), convention (4), stand-in parameter types (5).
  - unclassified: the self's scope differs and no engine header for the class (231).
  - Text heuristics (header file name from the class, a `member(` grep); read the bucket column before acting.
- HP27's item 3 remainder (TO_COMPILE batches 012-107): not started (context); resume per HP27's NOTES with a fresh tag, derive against
  the 2d9a2b1dff table (the 1,842 SLOT_SELF_SAME lines now read present).

## Combined tracker (all three units; base1 v work/spec_all.json, catalog lines first, 3 HAND adds; evidence/EXPECT_all.txt stated first)
- SPLIT_CLOSED 0x0064F659 / 0x00655B33 / 0x0064D3DA / 0x006542A4 / 0x00655B18; CHANGED 0x00644D0E, 0x00431E30, 0x0046C294, 0x0125A5A4;
  SPLIT_NARROWED 0x004A96F0 (7 -> 6); **0 NEW_SPLIT; agree_pdb 31,996 -> 32,002; agree_std 5,235 -> 5,236**; table_add lines 3; catalog names
  replaced 2 (evidence/trkdiff_all.tsv). As stated.

## Cross-checks after the advisor review
- **Stay-off / claims / holds:** T1_BINDER_RESPELL.tsv names 0x006542A4 only as binder order 1756 (target 0x004A96F0, status `held`, note "HP27
  stay-off"), not one of NF522's nine orders; the drawer unit answers it (the stand-in binding is deleted; the target narrows 7 -> 6).
  COORDINATION_CLAIMS: the coordinator's HP28 line; NF520's line is `done`. HOLDS (2026-11-29_research): the R520-1 line for 0x0064F659 /
  0x00644D0E, which item 1 answers. No T3_PORT_QUEUE line names 0x0064F659, 0x00655B33, 0x00431E30, 0x0046C294, 0x006542A4 or 0x00655B18; nf432
  (line 3554) names 0x0064D3DA in its reason column (T3_PULL.tsv).
- **Units and their list-base rows:** each row is its own UNITS.tsv row (HP26's form), but 0x0064F659 must not land without 0x00655B33, nor
  0x0064D3DA without 0x00655B18 (RHP27-1: the ctors name the list-base ctor spelling only those rows define). Land each unit whole.
- **pk_all on item 2 / 0x00655B33's final object:** evidence/i2/pk_obj_{h2,n2}_*.tsv, evidence/i1/pk_obj_{h1,n1}_00655b33.tsv: `# leaf` lines
  name the selves; item 2 0 copies both sides; 0x00655B33 new 6 NOADDR (allocator pick-anys), 0 EQ / NEQ.
- **Names:** the PDB ctors / members are character-for-character in Ego_r (+ FableWin), GetSizeofClass FableWin only (one PDB),
  `??_7CDrawDamage@NPlayerGui@@6B@` Ego_d carved. The two `_List_base` selves are compiler-derived STLport spellings (no PDB lists STLport):
  agree_std, as 0x00655B4E / 0x0043FCF0, which have no descriptive_names line either; DESCRIPTIVE.tsv is empty.
- **Gained pick-any names v the rec dump** (names / self_leaf of every address): 0 hits for the gained `??0?$list` / `??1?$list` (both element
  types) and `??1?$CIntelligentPointer<CThing>`; the two `??_7` only at their own vftables.
- **hclosure correction:** my work/inc_head mirror has `engine/` as one directory symlink, which os.walk does not descend, so header-to-header
  edges were missed there. Recomputed on the repo include tree (text only): items 1 / 2 closures unchanged (42 / 6 rows: no header includes
  those headers); used for item 5 (below).
- **Freshness (HEAD 96867ccaac at the end):** every UNITS/*/orig file equals the repo (14 of 14); each HEADERS file differs from the repo
  only by my lines (one `-`: the CObjectFamilyDef assert pin); the table changed by 4 lines since 2d9a2b1dff, none naming a unit address;
  apply_table --dry rerun on the current table for all three units: misses 0 each (UNITS/*/apply_table_dry.txt).
- Sandboxes left: base1, i1u2, i2u, i3u2, allu (the failed i3u and the superseded i1u have no status/rec.json; cleaned below).

## Item 5 (coordinator, from NF522): R522-3 and F522-4 header opt-ins (headers only; no row edited, no lock, no compile)
- **R522-3:** engine/CTBaseSingletonNoDefaultAlloc.h `FABLE_RETAIL_SINGLETON_INLINE_DTOR`: `virtual ~CTBaseSingletonNoDefaultAlloc() { }` in
  place of the declared-only `virtual ~CTBaseSingletonNoDefaultAlloc();`, which stays as the #else line (all `+` lines; a body change by
  branch, RHP14-1). Ego_r `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` (one PDB). The 0x0043CB60 respell is the naming lane's.
- **F522-4:** engine/CTCHaste.h line 74 cannot be changed in place add-only: it is the declaration 7 landed rows see under
  FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28 (0x00441800, 0x0043B570, 0x00442960, 0x00443500, 0x00444050, 0x00644644, 0x00647AB4), so an
  in-place edit changes all 7 TUs' text and needs a VC7.1 HEAD v new recompile of each. Instead: `FABLE_RETAIL_CTCHASTE_HP28_GETACTIONSPEEDMULTIPLIER_CONST`
  (inside the PASS28 block) declares `float GetActionSpeedMultiplier() const;` (Ego_r + FableWin `?GetActionSpeedMultiplier@CTCHaste@@QBEMXZ`,
  already table-bound at 0x007FFFB0, witness 0x006655A0), with line 74 as the #else line. The pool line 563 respell then adds one `#define`
  to 0x00647AB4 (its only caller among the 7: the table's QAEMXZ line is witnessed by 0x00647AB4 alone). An in-place edit remains possible
  with that 7-row recompile (RULINGS_NEEDED HR3).
- pin_asserts: 0 moved (CTCHaste's assert is `_AT(56)`; the singleton header has none).
- **equiv_check (item 5):** includer closure on the repo include tree: CTBaseSingletonNoDefaultAlloc.h 15 headers / 427 rows, CTCHaste.h 20 rows,
  444 rows in the union. Real HEAD v new (inc_new3 = repo + all five HP28 headers): **0 differing**. Token tree (a token in each of the five
  headers, inc_tok3): **393 of 444 flag**; the 51 that do not open neither header (noflag_why: 102 of 102 source / test NOT_INCLUDED; the
  hclosure path is conditional, e.g. engine/CPlayerGui.h includes the singleton header only under FABLE_RETAIL_CPLAYERGUI).
  evidence/i5/equiv_{real,tok}.tsv, noflag.txt, noflag_why_*.txt.

## Hand-back status (HEAD 3f768d1f82)
- GATED: UNITS/hp28_questinfo_unit (0x0064F659 + 0x00655B33; lands with HR1 answered), UNITS/hp28_defslots_unit (0x00431E30, 0x0046C294),
  UNITS/hp28_drawer_ctors_unit (0x0064D3DA, 0x006542A4, 0x00655B18). Header diff HEADERS.diff (5 headers; item 5's two opt-ins have no row).
- Freshness at 3f768d1f82: orig/ files of all 7 rows equal the repo; HEADERS differ from the repo by my lines only; apply_table --dry on the
  current table misses 0 for all six files (the three NF522 table lines name no unit address).
- Not taken: the CTemporaryBuffer virtual-dtor hold (coordinator's last message; it waits for the next header agent). Item 4's derive
  remainder (HP27 TO_COMPILE 012-107) not started.
- Locks: all seven released (LOCKS.txt). The coordinator re-claims for the landing.
