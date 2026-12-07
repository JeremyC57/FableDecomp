# runs/sd (DEF45's held run, re-gated by DEF46): ~CTCInventoryStats 0x005CD2FE and map<unsigned long,long>'s ~_Rb_tree 0x004518E1

Lands **after runs/cv and runs/cw** (R45-1 is met only once their four rows are in; without cw, see cw/README). Rulings R45-2 (T3 pull) and R45-4 (vftable add) still apply.

The row sources, SELF_SYMBOLS, TABLE_CHANGES, relabel, RESULTS and EXPECTED_MOVES are DEF45's, unchanged. orig/ and head/payload.json were
rebuilt from wt_DEF46 HEAD and `cmp` equal to DEF45's (sv / ic / mc / al landed since; neither row changed).

| row | what | self |
|---|---|---|
| 0x005CD2FE | `CTCInventoryStats::~CTCInventoryStats`, full port onto engine/CTCInventoryStats.h | unchanged (`??1CTCInventoryStats@@UAE@XZ`) |
| 0x004518E1 | `std::_Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::~_Rb_tree` (template structure, plain std: no DESCRIPTIVE line) | placeholder `??1_Rb_tree_T_004518e1@std@@QAE@XZ` -> the STLport spelling |

## Gates (DEF46, stock tools, all with runs/cv's overlay header in place)
- **Grades** (evidence/GRADES.txt): both rows RELOCATION_MATCH PASS under strict headers + strict leaf. At HEAD: 0x005CD2FE HEADER_POLICY,
  0x004518E1 LEAF_MISMATCH.
- **relsym:** 2 objects, 0 problems. **ppcheck:** same against the worktree's and the repo's rebuild/include.
- **pk_all new v HEAD:** no NEQ in either object (evidence/pk_new_*.tsv).
- **vtmi (stock):**
  - On the tracker sandbox holding cv + sd's after-tables: GATE2 OK on all three tables (0x01254ADC 90 slots, 0x01254AC4 4, 0x0123A3E0 4).
    Evidence: VTMI_stock_after_tables.txt.
  - On the worktree before the table change: "retail vftable not found" for the new `??_7` (F45-1). Evidence: VTMI_stock_before_tables.txt.
  - No patched vtmi was used.
- **R41-1 census** (evidence/CENSUS.txt):
  - 221 candidate rows were compiled with VC7.1, with 0 CLFAIL.
  - After cv and cw, every landed definer of the `~_Rb_tree` spelling is symeq-identical to this run's 0x004518E1 leaf: 0x00A90AE0 plus the four cv / cw
    rows.
  - At HEAD those four rows held 66-byte /O2 copies (clear expanded); cv and cw replace them.
  - No landed object gains a NEQ copy. CARRIERS_PK.txt is the pk_all `--addrs` simulation: the tree copies are EQ in all four cv / cw objects.
- **R52-1 link** (evidence/LINK_R52.txt): VC7.1 link.exe over the cv / cw / sd objects plus the landed definers 0x00A90AE0 / 0x0045C79E,
  in both orders: 0 LNK2005. All the tree COMDATs are selection Any.
- **land_check pre (stock):** stops only at the coordinator's DEF46 claim line. lcrest (the rest of pre) PASSes with `REL=nf303,nf334`,
  which simulates the T3 pull.

## To land
1. Land runs/cv and runs/cw first.
2. Pull the two T3 lines in T3_PULL.tsv (no header line; repo lines 709 and 2454 at wt_DEF46, each present once by content).
3. Run pre, then TABLE_CHANGES (3 deletes, 1 add; all three deleted lines are present once at HEAD, witness 005cd2fe), then relabel.
4. Re-run stock vtmi on 0x005CD2FE's object once the tables are in.

EXPECTED_MOVES: 0x005C00A0 split_fixable -> agree_pdb; 0x01254ADC split_unknown -> split_fixable. `trkrun.sh all cv sd` gives exactly
these two moves (cw changes no table); cv alone gives none.

## Not done here
The ctor 0x005CD2A6 (R45-4) is not cheap. Its port binds map<unsigned long,long>::map() at 0x004533C5. That address's self is the
placeholder `?map@map_T_004533c5@std@@QAEPAU12@XZ`, and it has four made-up binders. So the port needs a respell of that row plus an R41-1
census of the `??0?$map@KJ` copies. It is queued in HELD.tsv.
