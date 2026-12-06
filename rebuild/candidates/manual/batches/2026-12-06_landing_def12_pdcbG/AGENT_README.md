# runs/pdcbG (agent DEF12, 2026-12-06): 0x004303F0 ??_GCParentDefClassBase thin row + the ??1CParentDefClassBase debt (PRIORITY def13), one unit

land_scripted run dir, 3 rows (0x0067C4D0 moved to runs/blur, HELD), worktree wt_DEF12 f1e75861cb. Lands AFTER runs/tbd (0x006772D0 port). `--release-t3 route4-identity`.

- **0x004303F0 (DEF10's thin row, unchanged; DEF11's README evidence still holds):** `??_GCParentDefClassBase@@UAEPAXI@Z` (FableWin.pdb, one PDB set:
  proven; slot 0 of ??_7CParentDefClassBase@@6B@), Option S thin row of the landed owner 0x00430370. RESULTS.tsv old / new are bare symbols now
  (DEF11's copy had prose in `old`). TABLE_CHANGES: the two deletes (?BaseDestructor@CMemoryBlockOverlay 0x009FC550, ?PTR__vector_deleting_destructor__01230ba0
  0x01230BA0; this row is each line's only witness). relabel.tsv / CATALOG.tsv: the catalog name (the grade's one WARN STANDIN_LEAF reads it).
- **The ??1 debt (ruling 2 of def11_b1: settle in this unit):** 0x00430430 CControlsDef and 0x00431DF0 CFrontEndDef ctors ported (R522-7 PORT) from row-local `__declspec(novtable)` chains (CVectorMap without a destructor -> a 1-instruction ??1CParentDefClassBase copy) onto
  the shared CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE (R1): CControlsDef declared in the row over the shared base (no engine header;
  Ego_r members at retail offsets, its Transfer / Copy / GetSizeofClass with PDB spellings); CFrontEndDef.h with the landed Alloc 0x00433080's opt-ins
  plus the new add-only `FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL`. Both default ctors are compiler-generated in
  both PDBs; each address is that implicit ctor's COMDAT, defined through the declaration the HEAD rows already had; the landed
  CFrontEndDef::Alloc 0x00433080's object already emits ??0CFrontEndDef@@QAE@XZ symeq-identical (f71e01d6001a), so an Option S thin row (no declaration) is the
  R1 form: RULINGS_NEEDED 4.
  0x0067C4D0 is runs/blur (HELD: two forms, each fails one gate) and 0x00679560 runs/orm (HELD: HEADER_REQUESTS 1).
- **NF532-4 census (evidence/COMDAT_G.txt, symeq.py):** the 657 HEAD sources naming CParentDefClassBase or defining _CTORS (regenerated at this HEAD), with
  runs/tbd and four rows substituted (this run's three + 0x0067C4D0's attempt A, now runs/blur), overlay HEADERS: ??_G 29 emitters, all 954b80ceb747 (= owner = retail); ??1 39 x f476d3e250ae (= 0x00430300)
  + 1 x 9a04bca94800 (0x00679560); with 0x0067C4D0 held, its HEAD object keeps a second 9a04bca94800 copy (DEF11's census). The 7-insn copies of 0x00434540 / 0x00F29FA0 are gone (pdcbE).
- **Checks (evidence/):** HEAD strict: 004303f0 LEAF_MISMATCH (grade_head_st.txt), the two ports HEADER_POLICY -> new strict (headers + leaf) RELOCATION_MATCH PASS x3 (one WARN
  STANDIN_LEAF on 004303f0: the catalog name relabel.tsv fixes); HEAD tests unchanged (self-contained) PASS; pk_all: 004303f0 / 00430430 0 NEQ;
  00431df0 2 EQ_AMBIG-NEQ lines on the pick-any ??_GCCharString@@QAEPAXI@Z (0x004509F8 / 0x00CD22A4): the copy is symeq-identical (341322033130) to the
  landed CFrontEndDef::Alloc 0x00433080's, so no new variant (RULINGS_NEEDED 2); vtgate 3 objects, 0 unbound; relsym 0 problems; hdrcheck2 CFrontEndDef.h
  default=same and every pre-existing macro =same; transitive includer proof 8 rows 0 differ; stale same; tracker sandbox = EXPECTED_MOVES (2 moves);
  land_check pre stops only at the claim stage, gen/lcrest.py (REL=route4-identity) ran the rest: PASS.
- **Landing:** after runs/tbd. HEADERS/ (engine/CFrontEndDef.h) first, relabel.tsv, the TABLE_CHANGES deletes, then the three rows, --release-t3 route4-identity.
  After it, 0x009FC550 has one table line (??1CResource): the nf303 line may close. PRIORITY def13 `(debt)` line: 2 of 4 settled; 0x0067C4D0 (runs/blur) and 0x00679560 (runs/orm) remain.
