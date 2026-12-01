# Unit wh2c_f568_1 = F568-1 via RWH1A-1's _BODY route (wfh2 header-port agent WH2C; HEAD cce341f68e)

## STATUS: HELD. Read this first
- **Hold (NF559-1):** the new object gains a pick-any `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` that reads
  **NEQ at its table address 0x004292C0** (pk: our copy 54 bytes, catalog length 44; leafref n, reach n). NF559-1: a gained pick-any copy
  that reads NEQ at a table address is a hold whatever its reach. Mitigation for the ruling (RWH2C-1): the copy is instruction- and
  relocation-identical to the Any copy each of the four landed instance rows 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360 already
  defines, so the unit does not make it a sole definer (NF540-1's precedent reads such a copy as debt). land_check's pk stage will still
  raise it.
- **Probe budget overrun (RWH2C-3):** the item allows two probes; five compiles were spent (P1, P2, P2b, P2c, P3; evidence/probes/PROBES.md).
  P3 is the unit's form. The obvious next step (one row-level define of the repo's 0x004292C0 size-owner `_M_increment` block) was NOT
  tried: the coordinator's call (RWH2C-1).
- **Scope (RWH2C-2):** the item names one header (CTCCombat.h); the form needs six: CTCCombat.h, stlport/fable_map.h (closure 6,909 rows)
  and the four CCombatAbilityBlock*AttackDef.h. All add-only, new opt-ins.
- **Gates NOT RUN** (stopped at the hold; nothing below reads as passed): definer link, token equiv_check over the closures, includer objeq
  sample, table re-derive + apply_table --dry, name_gate HEAD v new, tracker dry run (so no EXPECTED_MOVES.tsv), callee pairs via
  reloc_identity (vland's reloc_identity is silent), land_check pre, row_sha1 hash-list replacement check (by address: 0 lines). Stated
  expectations: evidence/EXPECT.txt.

## Row
- **0x00734320 -> `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`** (Ego_r 0x0074B8B0 / FableWin 0x02503EC0). Was the made-up free
  `?Dest_val_allocator@@YIXPAX@Z` (catalog `_global::Dtor_ResetBlockPercentageChance_CCoBase_00734320`) calling four extern "C" __fastcall stubs.
- The row is WH1A's held port plus the _BODY: the TU defines the non-template member and, through
  `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY`, instantiates the four `ResetBlockPercentageChance<T>` itself (as the retail TU
  did), so VC7.1 emits no `/alternatename` line (RWH1A-1's hold). Test: WH1A's self-contained model (tests/00734320_test.cpp, PASS
  string DESTVAL_OK unchanged). The four instance rows are NOT edited.

## Headers (HEADERS/, HEADERS_wh2c_f568_1.diff; add-only: 0 removed lines, 101 added; started from cce341f68e; base sha1s in evidence/)
- engine/CTCCombat.h: `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE` (WH1A's declaration hunk, re-applied) and the new
  `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY` after the class (the member template's body, from the four instance rows).
- stlport/fable_map.h: new `FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE` (`__declspec(noinline)` on the default `_Rb_tree::lower_bound`,
  the in-file MINSERT_NOINLINE / CREATE_NODE_NOINLINE device): retail calls 0x00738D10 out of line and expands upper_bound.
- engine/CCombatAbilityBlock{Unarmed,LightWeapon,HeavyWeapon,ProjectileWeapon}AttackDef.h: new `..._STATGETTYPENAME` opt-ins, FableWin.pdb
  `?StatGetTypeName@CCombatAbilityBlock<X>AttackDef@@SI?AVCCharString@@XZ` (all four in fablewin_pdb_names.tsv; one PDB set, used as proven),
  inline: the class-name literal the shared GetSubDef body (`FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE`) looks up.
- Why GetSubDef<T> and lower_bound must be visible: declared-only GetSubDef<T> gains four `/alternatename` lines of its own (P1), declared
  explicit specializations hit C1001 (P2 / P2c), and an opaque callee changes the instances' register use (P2b).
- pin_asserts: 0 to pin in all six (evidence/pin/). Includer closures (hclosure.py, text superset; evidence/includers/): CTCCombat.h 80,
  fable_map.h 6,909, each AttackDef header 4. Token equiv over the closures: NOT RUN.

## Gates run (evidence/)
- **vland** (repo vland.py --recheck-landed; overlay on the new side only; vland/): HEAD and new, non-strict and strict: RELOCATION_MATCH
  PASS, 0 WARN each. Graded symbol HEAD `?Dest_val_allocator@@YIXPAX@Z`, new `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`.
- **objects** (obj/objcmp_{ns,st}.txt): leaf raw-equal 30 / 30 (masked equal too), both modes. Defined: the self swap, 77 gained pick-any
  definitions (73 code, all 73 in pk, and 4 class-name string literals). Undefined: the four stub spellings leave; `??0CCharString@@QAE@PBDJ@Z`,
  `??1CCharString@@QAE@XZ`, `?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z` arrive (GetSubDef's body).
  The self is identical to WH1A's new self (instructions + relocation symbols; obj/copies_vs_head.txt).
- **.drectve: EQUAL** both modes (drectve/): `/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"` each side. The RWH1A-1 lines are gone.
- **pk** (repo pk_all --leaf=<self> --tsv --merge-anon --fold-eg --addrs=pk/addrs.tsv; pk/pk_new.tsv, HEAD pk/pk_head.tsv): 10 EQ, 1 NEQ,
  62 NOADDR (all leafref n / reach n).
  - EQ, reach y: the four instances at 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360 (262 v 262, leafref y; sources a + o),
    `GetSubDef<T>` x4 at 0x007380D0 / 0x007381F0 / 0x007382B0 / 0x00738370 (182 v 182), the tree's lower_bound at 0x00738D10 (44 v 44).
  - EQ, n/n: `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` at 0x0041C830.
  - **NEQ, n/n: `_M_increment` at 0x004292C0** (the hold above).
  - The four instances are also instruction- and relocation-identical to the instance row objects WH1A compiled at 53ae959c97 (obj/copies_vs_head.txt).
- **Layout:** not applicable (HEAD's self is `void*`; no row-local model is swapped; the headers add bodies / declarations only).
- **Old-spelling census** (grep): `Dest_val_allocator` / `sub_A_00739030` / `sub_B_00739140` / `sub_C_00739250` / `sub_D` only in this row's
  HEAD source and test; the table's four lines naming them are WH1A's 4 replace lines (not re-derived here: TABLE_CHANGES.tsv is empty).
- **T3** (T3_PULL.tsv): nf308 line 1111 (column 3 names binder 0x00734320). Nothing closed while held.
- **Hash-keyed lists:** 0 lines name 00734320 in datum_witnesses / einit_anchors / einit_thunks.

## Locks
00734320 taken by WH2C at 11:19:50 UTC with the marker absent; released at hand-back (../../LOCKS.txt). orig/ cmp-equal to the repo at hand-back.
