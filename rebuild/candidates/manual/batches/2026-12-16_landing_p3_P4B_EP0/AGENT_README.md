# P4B_EP0: the pool (1) atexit-thunk screen, and five initializer / atexit pairs as Option S units

PLAN4 wave 1, agent B, item B2. Two parts: a no-build screen of the 73 pool (1) datums, and a five-pair gate that proves the route
(ruling R1, R1b) before the P4B_EP1 batch. **Tracker moves: 15** (3 per pair), equal to the gate's step 8.

## 1. The screen (no build: no gate, no tree edit; `logs/EP0_SCREEN.tsv`, `logs/ep0_screen.py`)

Pool (1) = `plan4/EINIT_DATUMS.tsv` lines with `datum_status = split_fixable` and `einit_row_binds_pdb_spelling = y` (73 datums). Each
datum's landed initializer row was compiled once with its own catalog flags (per-entry parser; none of them carries flags), and the `_$E2`
its TU emits was graded against retail at the stand-in thunk row's address: length against the catalog length; bytes with relocation fields
masked; every relocation's retail target (reloc_identity's formula) against the address the tables bind to that symbol; and the
initializer's own leaf `_$E1`, graded by reloc_identity, must map `_$E2` to the thunk address.

| verdict | datums | |
|---|---:|---|
| EQ | 71 | 53 `??1CCharString` 10 B, 15 `??1CWideString` 10 B, 1 `??1CInitBaseClass` 10 B, 2 CCharString arrays 32 B (0x012294A0, 0x01229DF0) |
| NEQ | 0 | |
| missing | 2 | 0x013BD804 `CCharString::NullString`, 0x01437450 `LOCAL_HEAP_...ManagerShadowedSpotLight`: no stand-in thunk row in the table, nothing to pair |

Precheck (`logs/EP0_PRECHECK.tsv`, `logs/precheck.py`; census cache, reloc_bindings, includer and copy grep, pending kits), over the 71:
all 142 rows have a census cache entry at their current text; no landed file includes a thunk row; one initializer file has a landed
includer (0x01224270, included by 0x009F4A30), so that pair stays out; no owner-TU text copy names any of them; no pending kit names them.
For each pair exactly one stand-in spelling has the thunk row as its last binder (`?g_AutoTinyThunkObject_<datum>` or the ReverseLoop
array spelling; table witness = the thunk row), so each pair carries one table delete. The `Invoke_*` destructor stand-ins all keep other
binders (32 to 204), so they move nothing. 0x0122A9F0 has no last-binder spelling (its datum stand-in is witnessed elsewhere).

## 2. The five pairs

| datum | static (PDB) | initializer (unchanged owner) | thunk row (now Option S thin row) | destructor |
|---|---|---|---|---|
| 0x013B7D54 | `?m_strProfileName@CUserProfileManager@@0VCWideString@@A` | 0x01219EC0 | 0x012288C0 | `??1CWideString@@QAE@XZ` 0x0099B510 |
| 0x013B7D5C | `?RelaunchSaveGameName@@3VCWideString@@A` | 0x01219EE0 | 0x01228910 | `??1CWideString@@QAE@XZ` |
| 0x013B85E0 | `?GVersionString@@3VCCharString@@A` | 0x01219F20 | 0x01228920 | `??1CCharString@@QAE@XZ` 0x0099EAE0 |
| 0x013B865C | `?GInputFileName@@3VCWideString@@A` | 0x01219F60 | 0x01228940 | `??1CWideString@@QAE@XZ` |
| 0x013B8660 | `?GEventPackageFileName@@3VCWideString@@A` | 0x01219F80 | 0x01228950 | `??1CWideString@@QAE@XZ` |

Per pair (the NF234 precedent 0x0121A2DC / 0x01228AF1; ruling R1):
- **Thunk row source** (replace, same path; never renamed): an Option S thin row with `// Leaf: _$E2` and no code of its own, which
  `#include`s the initializer's file, so VC7.1 emits `_$E2` itself. The header comment carries the retail bytes, the names and the stand-in
  spellings it replaces. **Test** (replace, same path, same PassPattern): a self-contained behaviour model of the atexit destructor
  (the static destroyed once), replacing the stand-in model that spelled `AutoTinyThunkTarget` / `Invoke_*`.
- **Names:** the oracle name of each thunk row becomes the PDB proc name (`ORACLE_EDITS.tsv`), e.g. `` `dynamic atexit destructor for
  'CUserProfileManager::m_strProfileName'' ``: Ego_r.pdb (release\user_profile_manager.obj proc 291) and FableWin.pdb
  (debug\user_profile_manager.obj proc 971); for all five both PDBs list the proc in objects of the same basename (two PDBs). The old
  oracle names (`AtexitDtor_CCharString_at_<datum>_<thunk>`) also misnamed the CWideString ones. The statics' names were already the PDB
  names in the initializer rows.
- **Tables:** `TABLE_CHANGES.tsv` deletes the five `?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A` lines (each witnessed only by
  its thunk row). Step 3d: 5 symbols leave the tables, 0 landed objects define or reference them.
- **Datum witnesses** (`DATUM_WITNESSES.tsv`, step 4w, P4B_TOOLS_DW / ruling R1b): one line per thunk row, measured by the gate (thin row
  of its initializer, recomputed row_sha1, `_$E2` relocation to the static at the datum address, the table's name there). Without them the
  thunks would stop at standin.
- `OWNERS.tsv`: both rows of each pair (thunk leaf `_$E2`, initializer leaf `_$E1`); `OPTION_S.tsv`: thunk -> initializer;
  `LEAFEQ.tsv`: the thunk leaf against HEAD's stand-in leaf under the map stand-in object -> static, `Invoke_*` -> destructor. ROWS.txt is
  empty (in-place kit). No SELF_SYMBOLS line: `_$E2` is TU-local and would sit at many addresses (step 3c).

## Gate (`logs/gate_P4B_EP0.log`): KIT_P4B_EP0_GATES_PASS

At **25836c59f6** (P4B_TOOLS_DW applied as c936378376; N4_TOOLS3b as 5bb661c791), in agent B's worktree, through the kit's stub
land_check.sh (the shared script, which carries step 4w). 78 s.

| step | result |
|---|---|
| 1 include_gate | 10 changed paths, 0 includer lines, 5 `src/compiled` includes checked, exact case |
| 3 / 3c / 3d | 5 deletes, misses 0; multi-target 44 -> 44, none new; self_symbols at 2+ addresses 1,026 -> 1,026; 5 symbols leave, 0 landed definers or referrers |
| 4 | 10 / 10 MATCH or RELOCATION_MATCH with PASS (strict headers, strict leaf) |
| 4w | datum witnesses: 5 added, 0 refreshed, 0 already present (`logs/DATUM_WITNESS.txt`) |
| 5 | pk_all EQ 5, NOADDR 5 (the TU-local `_$E1` in each thin row object, static, not graded), NEQ 0; no-home copies gained 0 |
| 6 / 6b | no vftable; 0 clashes, 0 new selves, **no OUTSIDE lines** (the 6b definer census replaces the hand check) |
| 7 / 7d / 7b | in-place kit; LEAFEQ PASS x5 (10 bytes, 2 relocations, map 3 lines); owner link 10 objects one per unit: 0 LNK2005, gained 0 |
| 8 | **moves 15, expected 15**; 0 addresses gain a spelling; T3 lines added 0 |

### LNK2005 (static-pair rule, ruling R1; kept apart from LNK1169)

- The gate's owner link (7b) links one object per unit (OPTION_S), so it shows 0 LNK2005 (and 0 LNK1169).
- A per-row link of each pair (thunk object plus initializer object, `logs/pair_link_lnk2005.log`) shows **exactly one LNK2005 per pair**,
  on the static (`m_strProfileName`, `RelaunchSaveGameName`, `GVersionString`, `GInputFileName`, `GEventPackageFileName`); no LNK1169.
  That is the static-pair rule's known clash: the initializer and the atexit destructor of one static, both rows in this landing.
- No other landed object defines any of the five statics (`orphan_check.py --symbols` definer census, `logs/datum_definers.tsv`: each is
  defined only by its initializer; the other hits are references). Nothing new is accepted (R1: "accept if mapped" under the existing rule).
- For NAME_FIXES_QUEUE the static-pair rule books the pair as DEBT until the TU-emitter rule removes the second definition; the coordinator
  records it at landing as for 0x0121A2DC / 0x01228AF1.

### Tracker moves (EXPECTED_MOVES = the gate's step 8)

| kind | moves |
|---|---:|
| datum split_fixable -> agree_pdb | 5 |
| initializer row standin -> agree_std | 5 |
| thunk row split_unknown -> agree_std | 5 |
| **total** | **15** |

Passed / failed / unopened, by kind: pairs 5 passed of 5 attempted (all three addresses each), 0 failed; the 66 other EQ pairs are unopened
here (P4B_EP1). Multi-target unchanged (44); step 3c unchanged (1,026). N1_TOOLS3 lines: NEQ 0, no bookings, no listed copies.

## T3

Every row and datum address was grepped in T3_PORT_QUEUE.tsv: none of the 15 is named, so no line is fixed or struck; no line is added.

## For P4B_EP1

The screen sizes EP1 at up to 68 single-shape pairs (71 EQ minus 0x0122A9F0's includer case and, until shown, the two 32 B array pairs).
Build tools: `logs/ep_build.py` (kit writer), `logs/ep0_screen.py`, `logs/precheck.py`.

## Landing block

- Queue subject: `land: P4B_EP0, five static initializer / atexit pairs as Option S units (the thunk row includes the initializer's TU), 15 tracker moves`
- Body: `PLAN4 ruling R1 / R1b. The stand-in atexit thunks 0x012288C0, 0x01228910, 0x01228920, 0x01228940, 0x01228950 become Option S thin rows of their initializers 0x01219EC0, 0x01219EE0, 0x01219F20, 0x01219F60, 0x01219F80, so VC7.1 emits _$E2 for the PDB-named statics; oracle names take the PDB atexit procs; five stand-in datum spellings leave reloc_bindings; five datum witness lines (step 4w). Per pair: datum split_fixable -> agree_pdb, initializer standin -> agree_std, thunk split_unknown -> agree_std. Static-pair LNK2005 per pair in a per-row link (one per static), 0 in the unit link.`
