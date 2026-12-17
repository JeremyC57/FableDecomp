# P5C_EP_3: two hand-thunk initializer pairs take their real static types, CGameJoystickManager::PClass and CTCCreatureModeManager::RegisteredModes (agent C, PLAN5 round 3), 6 tracker moves

Two `_$E1` / `_$E2` pairs were modelled with stand-in `CStatic_<addr>` types. Their atexit thunks were hand rows with stand-in names:
`?Release_013b89a0@@YAXXZ` and `?DisplayProgress@@YIXXZ`, binding the stand-in datums `g_pointer_013b89a0` and `g_AutoTinyOptionalObject_013bad44`.
- **Ruling R2 route, one probe per pair:** each initializer TU now defines the real static.
- **The probe:** the EP0 screen at the tip gives EQ for both. The TU's compiled `_$E2` matches its thunk in bytes and relocation targets.
- **The thunk rows** become Option S thin rows of their initializers (P5C_EP_1 form, `ep_build_c.py`), with a DATUM_WITNESSES line each.

| datum | name (Ego_d, exact) | initializer / thunk | binders respelt (2V -> 0V) |
|---|---|---|---|
| 0x013B89A0 | `?PClass@CGameJoystickManager@@0V?$CCountedPointer@VCGameJoystickManager@@@@A` | 0x0121A3B0 / 0x01228BF0 | 0x0049BB90 CGameJoystickManager::Get |
| 0x013BAD44 | `?RegisteredModes@CTCCreatureModeManager@@0V?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@A` | 0x0121ED70 / 0x01229A20 | 0x0073B130 RegisterModes, 0x0073A8E0 AllocateMode, 0x0073AE10 AddMode |

- **Access:** Ego_d has both statics private (`0V`); the landed binders spelt them public (`2V`).
  - `engine/CGameJoystickManager.h` gets a guarded opt-in, `FABLE_RETAIL_CGAMEJOYSTICKMANAGER_PCLASS`: a forward declaration of the CCountedPointer template and a private static declaration. There is no layout change, and the asserts are already pinned.
  - In `engine/CTCCreatureModeManager.h`, the REGISTRY opt-in block declares RegisteredModes private.
  - 0x0049BB90 (its local model) marks PClass private.
  - Every binder is a member function, so they all compile unchanged and are proven by objeq_rename with one map line each.
- **Init TUs:** 0x0121A3B0 includes engine/CCountedPointer.h and CGameJoystickManager.h. 0x0121ED70 uses 0x0073B130's define / include prelude, which the REGISTRY opt-in needs.
  - Both `_$E1` stay 12 bytes: the constructors fold to static zero data.
  - They are proven by LEAFEQ (`_$E1` equal) and regrade MATCH.
  - The datum adds are witnessed by these initializers, which define the datums (the HEAP_1 precedent). That is what closes them (R498-2).
- **DECISIONS.tsv:** 2 PDB names (basis empty), 2 `_$E2` (basis compiler). decisions_check `--pending --rows`: all pass.
- **TABLE_CHANGES:** 4 deletes (the 2V spellings and the two stand-in datum spellings) and 2 adds (0V, witnessed by the initializers).
- **RESIDUAL_OK:** two text hits that are not binders: the host test of 0x0049BB90, with its own model, and a comment in 0x0121ED60.
- **HDR_AS_HEAD:** 0x0049BB90, whose HEAD text already fails strict headers.
- **ORACLE_EDITS:** the two thunks take the PDB proc names `dynamic atexit destructor for '...'`.

**Tracker moves: 6** (EXPECTED_MOVES = dry run):
- 0x013B89A0, 0x013BAD44: split_unknown -> agree_pdb;
- 0x01228BF0, 0x01229A20: split_unknown -> agree_std;
- 0x0121A3B0, 0x0121ED70: standin -> agree_std.

Per kind: EP hand pairs: 2 passed. EP ClearCachedDefs thunks: 0 passed, 6 failed (T3, below).

## Gate

Gated at e06eb499d9 (tenth gate): **KIT_P5C_EP_3_GATES_PASS** (`logs/land_check.log`). The earlier gates stopped on:
- census residuals;
- strict-header owners;
- 4b includers 0x0073A8E0 / 0x0073AE10;
- the heap thin rows' gained `??_G` copies;
- objeq on the init rows;
- LEAFEQ leaf names.

All are fixed above, or the rows were dropped (the heap thunks).

| Step | Result |
|---|---|
| 1 | include_gate: 7 changed paths, 2 includer lines; placeholder_gate 0 new; header policy 0 gained warnings |
| 3 | 6 table lines; multi-target 44 -> 44; 4 symbols lose their last address; residual binders 0 |
| 4 / 4b | regrade **8 / 8** (strict headers + strict leaf); header equivalence: 514 includers, 5 differ, all kit rows |
| 5 | pk_all EQ 19, NOADDR 85, NEQ 0 gained; no-home copies 0 stopping (42 listed) |
| 6 / 6b | vtgate2: 1 object with a vftable, OK; strong-definition 0 clashes (1 HEAD debt) |
| 7c / 7d / 7b | objeq_rename 4 PASS; LEAFEQ 4 owners; owner link LNK2005 / LNK1169 lines 2 on both sides, 0 gained |
| 8 | moves **6**, expected 6; T3_PORT_QUEUE +2 |

## LEFT / T3 (T3_ADD.tsv)

- **0x0122AC70 / 0x0122AC90 / 0x0122ACB0** (the LOCAL_HEAP thunks of 0x012244F0 / 0x01224540 / 0x01224590): the EP0 screen is EQ.
  - As thin rows, though, the objects gain the init TU's `??_G?$CDynamicObjectHeap<...>`, reached through vftable slot 0. The slot's home rows 0x00AF8A40 / 0x00AF8A70 / 0x00AF8CA0 bind `??_E`.
  - Gate step 5 stops on that. These need the `??_E` / `??_G` identity of those rows first.
  - With them in, the dry run gave 0x0122AC70 -> agree_std and the other two -> standin.
- **0x0122AD00 / 0x0122AD20 / 0x0122AD40** (lighting heaps, initializers 0x012246E0 / 0x01224730 / 0x01224780): screen NEQ.
  - The init TUs emit a 10-byte `_$E2`; retail's thunk is 30 bytes.
- Still open from round 1: 0121a040 / 0121a360 / 0121ed80 (CStatic stand-ins), 0121e260 (a type change), and the deferred 0122a680 / 01229ba8.

## Known

- Units CGameJoystickManager and CTCCreatureModeManager are lane C (OWNER_UNITS). No row is RESERVED or in SHARED_ROWS, and no pending kit holds these rows or headers.

## Landing block

- Queue subject: `land: P5C_EP_3, CGameJoystickManager::PClass and CTCCreatureModeManager::RegisteredModes take their real types and private Ego_d names, their atexit thunks become thin rows, 8 rows, 6 tracker moves`
- Body: `PLAN5 EP route R2: the stand-in CStatic initializers 0x0121A3B0 / 0x0121ED70 define the real statics (EP0 screen EQ), the hand thunks 0x01228BF0 / 0x01229A20 become Option S thin rows, and the binders 0x0049BB90 / 0x0073B130 / 0x0073A8E0 / 0x0073AE10 take the private 0V spellings (guarded header opt-ins). The LOCAL_HEAP ClearCachedDefs thunks go to T3 (??_G copies against the ??_E homes; lighting _$E2 length). Gated at e06eb499d9: 6 moves = expected.`
