# runs/pdcbE (agent DEF11, 2026-12-06): the ??_GCParentDefClassBase emitter fixes (pdcbG's NF532-4 blockers), 4 rows

land_scripted run dir, worktree wt_DEF11 d8bf7d44df. No name, table line or catalog line changes; one add-only header opt-in.

- **Why:** ruling 2 (DEF10 sheatheG record) lands pdcbG (0x004303F0 `??_GCParentDefClassBase@@UAEPAXI@Z`) only when no landed object keeps a
  different copy of that COMDAT. DEF10 scanned the 74 rows that define FABLE_RETAIL_DEF_CLASS_BASE_CTORS or a CParentDefClassBase ctor. DEF11
  compiled **all 657 landed sources that name CParentDefClassBase or define FABLE_RETAIL_DEF_CLASS_BASE_CTORS** (NF532-4) and hashed the copy
  with `$S/w23/tools/symeq.py` (runs/pdcbG/evidence/COMDAT_G.txt): 25 emitters, 20 identical to the owner 0x00430370's (954b80ceb747, 19
  insns = retail), and five that differ: the CUIDef ctors 0x0062FE60 / 0x006303C0 (54e2a59560ff, 11), the Allocs 0x00434540 / 0x00F29FA0
  (c6fe44f496ab, 14: row-local inline ~CParentDefClassBase) and the CThingBaseDef ctor 0x006772D0 (fd539db3b0c2, 20: row-local user dtor
  storing ??_7CParentDefClassBase). This run fixes the first four; 0x006772D0 needs a BEH-set header (HEADER_REQUESTS.tsv), so pdcbG stays held.
- **0x0062FE60 / 0x006303C0 (ruling 2):** one line `#define FABLE_RETAIL_CPARENTDEFCLASSBASE` (the existing R1 implicit-dtor opt-in); own bytes
  identical (symeq of the leaf, HEAD v new); ??_G now 954b80ceb747 and the new implicit ??1CParentDefClassBase COMDAT = 0x00430300's
  (f476d3e250ae; pk EQ at 0x00430300). HEAD tests unchanged and PASS.
- **0x00434540 CEngineVideoOptionsDef::Alloc / 0x00F29FA0 CRegionScriptDef::Alloc (ports, R522-7):** the row-local hierarchy replaced by the shared
  headers in the landed CFrontEndDef::Alloc 0x00433080 form (`return new X;`, implicit ctor: both PDBs mark ctor / copy ctor / operator= / virtual dtor
  compiler-generated). CRegionScriptDef.h unchanged (existing IMPLICIT_ASSIGN opt-in); CEngineVideoOptionsDef.h gains the add-only
  FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PARENT_OVERRIDES in its _PASS22_FIELDS (CParentDefClassBase) branch: Alloc / Transfer / Copy / GetSizeofClass
  declarations (Ego_r + FableWin). HEAD strict was HEADER_POLICY for both; new strict RELOCATION_MATCH PASS. HEAD tests unchanged.
- **Checks (evidence/):** strict (headers + leaf) RELOCATION_MATCH PASS x4, no WARN; pk_all HEAD v new: 0 new NEQ (0x006303C0 keeps its two HEAD
  pick-any NEQ, the STLport _Rb_tree<ulong,ulong> `_M_erase` / `clear` at 0x0042FE07 / 0x00430046, unchanged); relsym 0 problems; vtgate 4 objects x 4
  vftables, 85 slots, 0 unbound; hdrcheck2 CHANGED engine/CEngineVideoOptionsDef.h default=same and every macro =same; preprocess compare: 67 landed
  source includers + 6 test includers of the header identical with the overlay; ppcheck rows same against the worktree and the repo include trees;
  tracker (sandbox): no status move (EXPECTED_MOVES.tsv empty).
- **Landing:** HEADERS/ overlay first (engine/CEngineVideoOptionsDef.h), then the four rows; independent of every other run (but see RULINGS_NEEDED 3: ruling 2 named a unit). Its landing removes four
  of pdcbG's five blockers.
