# run dereg (agent DEF73, 2026-12-09): 0x009F03B0 is `CCodeSectionManager::DeregisterSection` (was the descriptive RemoveSection in a made-up namespace); caller 0x00CB5B90 respelt

HAND_TABLE_CHANGES is empty. One header changed (2 new opt-in macros). No test or catalog-flag change. relabel.tsv: 1 line. 2 tracker moves. No T3 pull. Base wt_T1B2 at 67fc937ca2.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line; claims: done NF204 / NF205 lines only): 009f03b0 00cb5b90.

| row | self old -> new | change |
|---|---|---|
| 0x009F03B0 | `?RemoveSection@CCodeSectionManager@CodeSections@@QAEXVCCharString@@@Z` -> `?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z` | the class is engine/CCodeSectionManager.h's (global scope); `GetSection(i)->active / ->name` become `GetSectionDesc(i).Loaded / .LongName` |
| 0x00CB5B90 | `??1CScriptInfoManager@@QAE@XZ` (unchanged) | one call and one macro: RemoveSection -> DeregisterSection |

**The name is better than the brief asked for**: DEF72 took RemoveSection as a descriptive name "in neither PDB". Both PDBs hold `?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z`
(evidence/PDB_names.txt). The other void(CCharString) members a PDB holds are LoadSectionLongName (landed, 0x004AF000) and UnloadSectionLongName (one PDB; a two-call wrapper
by its Load twin). Only DeregisterSection fits a body that erases the short name, the long name and the descriptor, and ~CScriptInfoManager calls it for each section name it
registered. INFERRED from the body's behaviour and the signature; no address-level PDB match is possible in retail. So this is a PDB name on both sets, not a namespace fix only.

## Header (HEADERS/engine/CCodeSectionManager.h, add-only, default off; logs/ppid.txt: 3 includers same, the 2 run rows the only DIFF)
- `FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION`: declares `void DeregisterSection(CCharString short_name);`.
- `FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC`: CSectionDesc becomes a struct (the PDB mangling `UCSectionDesc@CCodeSectionManager@@`; default keeps `class ... public:`), and
  declares the private `CSectionDesc& GetSectionDesc(unsigned long handle);` (0x009F0240, `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z`, both PDBs).
- `FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION` (DEF72) now has no user: left in place (add-only rule); the coordinator may delete the block.

## Table (TABLE_CHANGES, 4 lines; census in evidence/CENSUS_only_binder.txt)
- delete `?RemoveSection@CCodeSectionManager@@QAEXVCCharString@@@Z` -> 009f03b0 (witness 00cb5b90, only binder); add `?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z` -> 009f03b0 (witness 00cb5b90).
- delete `?GetSection@CCodeSectionManager@CodeSections@@QAEPAUCCodeSection@2@I@Z` -> 009f0240 (witness 009f03b0, only binder); add `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z` -> 009f0240 (witness 009f03b0).

## Debt left (not a full re-port)
- The three maps are still walked through the row-local tree views in namespace CodeSections (casts of the header's std::map members), so five made-up table lines stay,
  unchanged, witness 009f03b0: `_Rb_tree_rebalance_for_erase@CodeSections` -> 0042a34e, `erase@CSectionIndexMap` -> 009f0e80, `erase@CStringSectionMap` -> 009f0e30,
  `find@CSectionIndexMap` -> 009f0d90, `find@CStringSectionMap` -> 009d2dd0. A port onto stlport/fable_map.h instances was not tried.
- 0x009F0240: its self is `?GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z` and 0x009F02C0 binds `...QAEAAUCSectionDesc@@K@Z`; the PDB spelling is the one this run adds (NAME_FIXES).
- pk: 1 NEQ `vector<CCharString>::clear` 00485fe8 in 00cb5b90, the same at HEAD (DEF72 DEBT). Tests unchanged, not shipped.

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS head, new, after. Strict: 009f03b0 head = SHARED_HEADER_AVAILABLE warning only (no grade); new and after RELOCATION_MATCH PASS. 00cb5b90 PASS throughout.
  (new-grade STANDIN_LEAF / RELOC_NAME warnings name the old catalog label; the relabel line clears them.)
- relsym 0 problems; pk new = head for both rows (no gained copy); postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness 7 table lines + 7 leaves reproduced.
- land_check pre PASS, rest PASS (after the claim check). Tracker (main, fresh before): 009f03b0 split_unknown -> agree_pdb; 009f0240 split_unknown -> split_fixable.
