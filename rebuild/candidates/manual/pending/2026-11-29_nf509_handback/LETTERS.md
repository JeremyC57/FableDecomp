# NF509 letters: the CLoadingMemoryFailureHandler destructor unit (D8S, F508-3; R507-2, R508-3, R508-4)

**Verdict: every gate passes; HOLD on ruling R509-3 (the ctor row 0x009D5EB0's own stand-in table).**

## D8S: Option S unit owned by the dtor row 0x009D5EE0, the ??_G row 0x009D8140 its thin row (batches/D8S)
- Rows: 0x009D5EE0 (owner; self `??1CLoadingMemoryFailureHandler@@QAE@XZ` -> `??1CLoadingMemoryFailureHandler@@UAE@XZ`, Ego_r + FableWin)
  and 0x009D8140 (thin; self `??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z` unchanged, Ego_r + FableWin). Catalog blocks of the two rows
  carry no CompilerFlags / Compiler field (equal): no CATALOG_FIELDS line.
- Owner text: NF508's D8_hold edit (orig/ checked equal to HEAD): the slot-0 `virtual void v00()` stand-ins of the class and of its
  inline-dtor base become `virtual ~CLoadingMemoryFailureHandler();` / `virtual ~CFailedAllocationHandler() { }`, plus slot 1 (R508-3):
  `virtual bool HandleFailedAllocation(unsigned long) = 0;` in the base and `virtual bool HandleFailedAllocation(unsigned long);` in the
  class (0x009D5F10, both PDB sets; its landed row's Leaf is that name and the row is in the definer link). Comment lines only besides.
- Thin text: the HEAD description line, `// Leaf: ??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z`, the Option S note and
  `#include "../src/compiled/00/9d/CLoadingMemoryFailureHandler_CLoadingMemoryFailureHandler_009d5ee0.cpp"`; it keeps its standalone test
  (the test models the class itself; it does not include or bind the row).
- The thin row compiles the NEW owner through FABLE_HDR_OVERLAY=work/ovlD8S/include (tools/chainD8S_509.sh). Proof: the new 009d8140 object
  equals the new 009d5ee0 object section for section (evidence/THIN_V_OWNER.txt: OTHER_SAME, symdelta 0).
- Gates:
  - vland HEAD = new RELOCATION_MATCH PASS on both rows; strict-leaf (LANDVERIFY_STRICT_LEAF=1) PASS on both, each at its own Leaf.
  - r449d strict: owner HEADER_POLICY both sides (row-local CFailedAllocationHandler model; SHARED_HEADER_AVAILABLE, debt by class,
    RHP6-1); the thin row HEAD HEADER_POLICY (its own local models) -> new PASS. R500-3: the owner's verdict is the gate (not worse).
  - leaf RAW_EQUAL on both (owner under the two renames; the thin row's ??_G section v HEAD's).
  - clang record layout (R484-1) HEAD v new SAME: CFailedAllocationHandler size 4, CLoadingMemoryFailureHandler size 0x28, Banks +4,
    CriticalSection +0x10, base at 0 (evidence/layout/lay509_{H,N}.txt; layout505 cannot dump this row, as for NF508, so lay509 is a
    direct `-fdump-record-layouts-simple` of the row text with two sizeof uses appended).
  - objgate NOT_EQ exactly by D-a (base dtor letter), D-b (both tables: slot-0 relocation and slot 1 added) and D-c (the two ??_G
    COMDATs), as NF508; the replacement gates (R507-2):
    - probe tables (vt508, evidence/PROBE_TABLE.txt): `??_7CLoadingMemoryFailureHandler@@6B@` HEAD [?v00 DIFF, MISSING] -> new [??_G
      RETAIL, HandleFailedAllocation RETAIL]; `??_7CFailedAllocationHandler@@6B@` HEAD [?v00 DIFF, MISSING] -> new [??_G RETAIL,
      __purecall RETAIL]: ALL_RETAIL with slot 0 flipped. Control (batches/D8S/evidence/control/D8Sctl, compiled as batch D8Sctl: the class's slot-1 override dropped, compiled):
      slot 1 turns DIFF (`__purecall`), NOT_RETAIL (evidence/PROBE_TABLE_CONTROL.txt).
    - added ??_G copies, pk503 at the RTTI slot-0 addresses (evidence/pk503_gcopies.txt): `??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z`
      EQ at 0x009D8140, `??_GCFailedAllocationHandler@@UAEPAXI@Z` EQ at 0x009D5140; the dtor itself EQ at 0x009D5EE0; relocation targets
      equal retail's (the two vftables, DeleteCriticalSection, free, operator delete).
  - pk_all `--leaf` (`# leaf` lines name each row's self): owner 2 -> 4 copies, 0 NEQ; thin 13 -> 4 copies, 0 NEQ.
  - name_gate NO_WORSE: owner 6 -> 5 (the agree_unverified self FAIL gone); thin 5 -> 2 (its local-model FAILs go with its text).
  - rgate507: callee differential + absolute PASS on both (4 / 5 pairs, 1 DEBT each, 0 NEW_BAD); the owner's ??_7 / ??_G definer set
    grows by the two ??_G copies (the D-c delta; graded by the pk503 gate above), the thin row's is unchanged; control FLAGS on both.
  - s_unit_check (the repo tool + overlay, `--objdir work/wd_D8Sn`): 241 -> 242 units, 0 failed; the new unit OK, the ??_G member
    implicit (DEF ok).
  - **definer link (RHP8-6 / R508-4), expectation stated first (evidence/deflink_expect.txt, deflink_set.txt):** HEAD = the two HEAD unit
    objects + the 52 landed rows outside the unit whose text names CLoadingMemoryFailureHandler or CFailedAllocationHandler (NF508's 51
    + 0x00BE8E60 / 0x00BFBD80, compiled read-only: each models `virtual ~CFailedAllocationHandler(){}` inline); new = the owner object
    (one per TU) + the same 52. HEAD 3 duplicates, named on today's tree: `??1CResource@@UAE@XZ` and `??1CResourceList@@UAE@XZ`
    (009fc690 / 009fc700), `??1CEngineSurfaceCompositionManager@@UAE@XZ` (00b2d1b0 / 00b2f5d0) -> new the same 3 (0 over HEAD);
    planted copy of the owner object: 4 (+1 `??1CLoadingMemoryFailureHandler@@UAE@XZ`, as stated). Old QAE: RESOLVED_TO_GONE (no binder).
    Unresolved stand-in slots `?v00@CFailedAllocationHandler` / `?v00@CLoadingMemoryFailureHandler` fall 3 / 2 -> 2 / 1 (other rows'
    HEAD debt; the unit removes its own).
  - The batch linkgate / linkv (both unit objects in one link) read 0 -> 1 duplicate: that is the owner and thin objects being ONE TU
    (Option S: one object per TU), not a real duplicate; the definer link above is the gate. xrcheck "BAD -> none" on the two ??1
    renames is the inlined destructors having no relocation to check, as NF508's D8_hold.
  - census: old `??1CLoadingMemoryFailureHandler@@QAE@XZ` / new UAE over the 11 text-namer rows (ref_scan505): NONE / NONE. R508-2 sound
    census of the class (evidence/census_expect.txt, stated before compiling: 538-row class set -> sound list 177 = 20 own-text
    namers + 156 class-present closure rows + 1 ABSENT representative of 362): all 177 compiled (0 not compiled; 12 re-keyed after the
    coordinator's 6e175a3cd2 header change, recompiled); HEAD objects name `??1...QAE` only in 0x009D5EE0 and `??1...UAE` / `??_G...` only
    in 0x009D8140 (the unit's own rows); `??_7CLoadingMemoryFailureHandler@@6B@` is defined by 0x009D5EB0 (the ctor), 0x009D5EE0 and
    0x009D8140: no binder or definer outside the unit except the ctor's own stand-in table (R509-3, F509-4) (evidence/CENSUS_REFS.tsv).
  - Table: no reloc_bindings line is witnessed by either row, none names the old QAE spelling or targets 0x009D5EE0; the rows' leaf pairs
    are sidecar pairs (TABLE_DERIVED.tsv). No hash-keyed list names either row. No T3 line names either row.
