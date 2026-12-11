# C32X run p1: CScriptDefinitionManager::PClass, the initializer / atexit pair 0x01224CD0 / 0x0122AEB0 + Codex row 0x00CD3F40 Set (in place)

In-place run on three landed rows. The repo paths stay as they are (`rows/<addr>.cpp` replaces each):

| row | repo file | was | now (leaf) |
|---|---|---|---|
| 0x01224CD0 | `01/22/staticinit_gCStatic0122aeb00122aeb0_01224cd0.cpp` | stand-in CStatic_0122aeb0 (catalog `_static_init::g_CStatic_0122aeb0_0122aeb0`) | `_$E1`, CScriptDefinitionManager::`dynamic initializer for 'PClass'` |
| 0x0122AEB0 | `01/22/global_Release0143e920_0122aeb0.cpp` | stand-in `?Release_0143e920@@YAXXZ` over a local CCountedPointerStatic g_pointer_0143e920 | `_$E2`, CScriptDefinitionManager::`dynamic atexit destructor for 'PClass'` |
| 0x00CD3F40 | `00/cd/global_operatornewvariant_00cd3f40.cpp` | Set over a cast of the absolute address 0x0143E920 | Set, unchanged leaf, reaching PClass as the class's protected static (Codex pass 32's spelling) |

## Identity
- **The pair:** FableWin.pdb names it `dynamic initializer / dynamic atexit destructor for 'CScriptDefinitionManager::PClass'`. Ego_r.pdb names the same pair in script_definition_manager.obj, with an initializer of 12 bytes as in retail. Ego_d also has it.
- **The static:** the data spelling `?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A` is Ego_d PUB32, one PDB set. engine/CScriptDefinitionManager.h already declares it under FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS.
- **Precedent:** the landed CStartupDefinitionManager::PClass pair 0x0121A2DC / 0x01228AF1. Both rows compile the same TU (`CCountedPointer<CScriptDefinitionManager> CScriptDefinitionManager::PClass;`), and VC7.1 emits `_$E1` / `_$E2` from it.
- **Difference from the precedent:** here retail expands ~CCountedPointer inline (57 bytes). The header's default destructor matched on the first compile.

## Gates
| row | plain (head / new) | strict (head / new) | test |
|---|---|---|---|
| 0x01224CD0 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH(`_$E1`) / RELOCATION_MATCH | PASS |
| 0x0122AEB0 | RELOCATION_MATCH / RELOCATION_MATCH | LEAF_MISMATCH(`?Release_0143e920@@YAXXZ`) / RELOCATION_MATCH | PASS |
| 0x00CD3F40 | RELOCATION_MATCH / RELOCATION_MATCH | RELOCATION_MATCH / RELOCATION_MATCH | PASS |

- **Purity:** genuine for every source and test. 0x00CD3F40's test keeps a model of the callee Reset 0x00CD43A0 (R-HOSTMODEL line in DEBT.tsv). No banned text. own_split none. PDB sets: 0x00CD3F40 egor, fablewin. The pair's leaves are compiler-local `_$E1` / `_$E2`.
- **pk:** no NEQ. 0x0122AEB0 is 1 EQ, 2 NOADDR; 0x01224CD0 is 3 NOADDR; 0x00CD3F40 has no other function.
- **Warnings:** RELOC_CONFLICT / RELOC_NAME on 0x01224CD0's `_$E2` relocation. These come from the table's old file-local `_$E2` lines of other rows, and the precedent shows them too. No `_$E2` table line is added.
- **objcheck9:** no U: or VT: issues. It reports `leaf:_$E1` / `leaf:_$E2` because it requires a PDB-name leaf, which a compiler-local `_$E` name never is. 0x01224CD0's leaf was already `_$E1` at HEAD, and the precedent is the same (evidence/OBJCHECK9.txt).
- **Not a table line:** GATES.tsv lists `new_table 2` for 0x0122AEB0. The second pair is PClass with addend +4 (the Info field), which the pair tool reports as target 0x0143E924. It is deliberately not a table line: the symbol has one target, 0x0143E920.
- **Link:** linking the three new objects gives the pair's PClass LNK2005 only, the same static-pair debt as the precedent (DEBT.tsv, evidence/LINK_p1.txt).

## Tests (runs/p1/tests/)
- **0x01224CD0 / 0x0122AEB0 (new, written by C32X):** both link the row object and only declare PClass.
  - They check that PClass is zero when main starts. main then gives PClass the last reference to a block.
  - At exit, the row's own `_$E2`, registered by the row's `_$E1`, calls the block's DeleteFunc. The callback checks the count and the argument, then prints the result.
  - PASS can only come from the row's code, because the test never destroys PClass itself. PClass is reached through a derived class's static member.
- **0x00CD3F40:** Codex's test with one line added (`#define FABLE_TEST_LINK_SUBJECT`), so it links the row's Set instead of compiling its own. It specialises the out-of-line Reset 0x00CD43A0 to record the call.
  - Catalog change: the PassPattern of the 0x00CD3F40 entry in rebuild/build_candidates.ps1 changes from `PASS_OPERATOR_NEW_VARIANT` to `00cd3f40_TEST PASS` (CATALOG_CHANGES.tsv).

## Landing files
- **TABLE_CHANGES.tsv:** one `replace`, `?g_pointer_0143e920@@3UCCountedPointerStatic@@A -> ?PClass@...@@A`, target 0x0143E920, witness 0x00CD3F40. No other source uses g_pointer_0143e920.
- **SELF_SYMBOLS.tsv:** 0x0122AEB0 `?Release_0143e920@@YAXXZ` -> `_$E2`. 0x01224CD0 is already `_$E1`.
- **relabel.tsv:** the manifest module / name of all three. 0x00CD3F40 is still `CEngineSubPrimitiveBase::operator_new` in functions.tsv.
- **CATALOG_CHANGES.tsv:**
  - auto-re-candidates names for 0x01224CD0 / 0x0122AEB0, in the precedent's style.
  - The 0x00CD3F40 PassPattern.
- **DATUM_WITNESSES_ADD.tsv:** one line to append to rebuild/oracles/datum_witnesses.tsv: 0x0122AEB0 binds PClass, keyed by the sha1 of rows/0122aeb0.cpp (R501-1, as 0x01228AF1).
- **EINIT_THUNKS_ADD.tsv:** one line to append to rebuild/oracles/einit_thunks.tsv: 0x01224CD0 -> 0x0122AEB0, keyed by the sha1 of rows/01224cd0.cpp (NF502, as 0x0121A2DC).
  - Both hashes are over the raw row files. Land the rows byte-for-byte as given; any edit to a row opens its line again.
- **DESCRIPTIVE_CHANGES:** none (no descriptive_names line exists for these names).
- **Optional:** rename the three files to the precedent's style. The hashes are over file bytes, not paths.
  - `01/22/CScriptDefinitionManager_dynamicinitializerforPClass_01224cd0.cpp`
  - `..._dynamicatexitdestructorforPClass_0122aeb0.cpp`
  - `00/cd/CScriptDefinitionManager_Set_00cd3f40.cpp`

## Tracker
evidence/TRACKER_SIM.tsv shows the result with the respell, the self symbol, the table replace, the catalog names and both sidecar lines applied:

| address | old | new |
|---|---|---|
| 0x01224CD0 | standin | agree_std |
| 0x0122AEB0 | standin | agree_std |
| 0x0143E920 | standin | agree_pdb |

Without the two sidecar lines, the pair stays standin and only 0x0143E920 moves. EXPECTED_MOVES.tsv holds the three moves.

## Base
- orig/ is the worktree (3c1bb11b98). No landed run of mine touches these addresses or 0x0143E920.

## T3_PORT_QUEUE lines settled
- **nf366 (0x0143E920 identity):** PClass now has its data spelling (Ego_d PUB32), and the landed code spells it.
- **nf415, the 0x00CD3F40 part:** the baked .data address 0x0143E920 is gone. The line already marks 0x00CD3F40 answered (wfb1).

## Codex rows
0x00CD3F40 (Codex pass 32, bucket A, HELD on TRK:0143e920) is cleared and packaged here. It is an in-place re-author: the landed row's text with Codex's PClass spelling (not Codex's file verbatim; same leaf and body), and Codex's test ported.

## Landing order
Independent of other open runs. Land it as one unit, with all three rows, the table, the catalog and both sidecar lines together.
