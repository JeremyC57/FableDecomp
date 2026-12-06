# runs/uSW (agent BEH26, 2026-12-06): the CThingSwitch ctor unit (0x00529B00 binds ??0CThingPhysical@@QAE@K@Z)

Worktree HEAD 6c95006ba3. Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/` (src/ mirrors rows/ via syncsrc.sh, so the
thin ??_G row's `#include` of the ctor row reads the run's version). `logs/vland_new.log`: 7 rows, 4 RELOCATION_MATCH + 3 MATCH, every test PASS
(HEAD's tests and registered PassPatterns, unchanged), 0 RELOC_IDENTITY / RELOC_NAME. One WARN: STANDIN_LEAF on the thin ??_G 0x00529BA0 (catalog
`scalar_deleting_destructor`, as BEH24 / BEH25's thin rows).

| address | role | old self | new self | grade | vtgate2 |
|---|---|---|---|---|---|
| 0x00529B00 | ctor (port) | `??0CThingSwitch@@QAE@XZ` | same (FableWin, one PDB set; Leaf line was truncated) | RELOCATION_MATCH | OK |
| 0x00529BA0 | thin ??_G of 0x00529B00 (port) | `??_GCThingSwitch@@UAEPAXI@Z` | same (FableWin, one PDB set) | RELOCATION_MATCH | OK |
| 0x0083C230 | slot 3 (respell + port) | made-up `?SerialiseGameState@CThingSwitch@@QAE_NPAVCPersistContext@@@Z` | `?SerialiseGameState@CThingSwitch@@MAE_NAAVCPersistContext@@@Z` | RELOCATION_MATCH | OK |
| 0x0083CD70 | slot 19 (respell + port) | made-up `?WorldUpdate@CThingSwitch@@QAEEXZ` | `?WorldUpdate@CThingSwitch@@UAE_NXZ` | RELOCATION_MATCH | OK |
| 0x0083BE40 | slot 25 (respell) | made-up `?DrawGetEditDrawInfo@CThingSwitch@@QAE_NHH@Z` | `?DrawGetEditDrawInfo@CThingSwitch@@UBE_NMPAVCEditEngineDrawInfo@@@Z` | MATCH | OK |
| 0x0083BE30 | slot 36 (respell) | made-up `?DrawPreparePrimitivesForRendering@CThingSwitch@@QAE_NH@Z` | `?DrawPreparePrimitivesForRendering@CThingSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` | MATCH | OK |
| 0x00529B60 | slot 59 (respell) | made-up `?ModifyHealth@CThingSwitch@@QAEXHH@Z` | `?ModifyHealth@CThingSwitch@@UAEXM_N@Z` (FableWin, one PDB set) | MATCH | OK |

Why seven rows (landing beh25_uTN ruling 2): the ctor on the shared headers emits `??_7CThingSwitch` (retail 0x012453FC, 72 slots); slots 3 / 19 / 25 /
36 / 59 had made-up non-virtual landed selves, respelt here. Unlike uTN there is no Option S: both PDBs' type records mark ~CThingSwitch `public virtual
compiler-generated` (and the default ctor user-declared public), and retail's ??_G 0x00529BA0 stores no vptr: the implicit-dtor form. The ctor TU's
own ??_GCThingSwitch is byte-equal to retail (vtgate2 `??_G bytes EQ (52)`), so 0x00529BA0 (HEAD: local models, HEADER_POLICY under strict headers,
a truncated Leaf) becomes a thin row of the ctor row, as retail's TU holds the ctor and the ??_G together (0x00529B00..0x00529BD3).

WorldUpdate 0x0083CD70: `CThingGameObject::WorldUpdate() == true` (as the landed 0x0083D700), `(PeekWorld().GetFrame() + GetUniqueID()) % 5`, and
`switch (PeekDefinition()->TriggerType)` with the def temporary in the condition. CThingSwitchDef has no engine header (engine/_quarantine only): the row
declares it on the shared CThingBaseDef (Ego_r.pdb: sole base CThingBaseDef, TriggerType at PDB +0x74 = retail +0x70 after the 0x70-byte retail
CThingBaseDef) with the ESwitchTriggerType enum (enumerators from the Ego_r.pdb LF_ENUM 0x1513F; the HEAD row's three made-up enumerator names corrected). Release form: FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE +
CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES (the class's landed PeekDefinition / IsUsingTriggerRadius set; _RELEASE_COUNTREF gives the same bytes,
both trials EQ 220 including the jump table).

Checks:
- vtgate2 with `VTG_EXTRA=SELF_SYMBOLS.tsv` (`logs/vtgate2.txt`): GATE2 OK x7 (??_7CThingSwitch 72 slots, slot 0 ??_G EQ 52; ??_7CThingGameObject 71
  slots, slot 0 EQ 28; CIntelligentPointer slot 0 EQ 30), 0 NOTE.
- pk_all on the seven objects (`PK_post.tsv`): 0 NEQ. HEAD's seven objects (land_check pre, pk_head): 2 NEQ (`??1CThingGameObject@@QAE@XZ` in
  0x00529B00's, `??0CThingSwitch@@QAE@XZ` in 0x00529BA0's): the port cures both.
- Relocation symbols (`logs/relocs.txt`, objdump -dr of the regraded objects, leaf sections): the ctor's first call is `??0CThingPhysical@@QAE@K@Z`
  (DISP32 at +0x7, retail `call 0x005296B0`), then ??_7CThingGameObject, ??0CBaseIntelligentPointer, the CIntelligentPointer vftable, ??_7CThingSwitch,
  ??0CCharString x2; no row of the run binds `??0CThing@@QAE@J@Z`. WorldUpdate: ?WorldUpdate@CThingGameObject@@UAE_NXZ, ?PeekWorld@CThing@@IBEABVCWorld@@XZ,
  ?GetFrame@CWorld@@SIJXZ, __aullrem, ?PeekDefinition@CThingSwitch@@IBE?AV?$CDefPointer@$$CBVCThingSwitchDef@@@@XZ and the five ?<handler>@CThingSwitch@@IAEXXZ.
  SerialiseGameState: ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z, ??$Transfer@M@... x2, ??$Transfer@VCCharString@@@... x2.
  Every one is its address's self or a PDB spelling (Ego_r + FableWin, checked per name).
- NF532-4 identity: none of the seven selves is a self, a bound spelling or a `// Leaf:` at another address (self_symbols, reloc_bindings, landed rows).
- land_check pre: the claim copy stops only on the claim line (no `BEH26` claim line); the no-claim copy PASS (screen, holds, results 7, stale, HEAD
  graded + pk_head on all 7), `logs/land_check_pre*.log`, `logs/REPORT_pre_noclaim.md`.
- No landed row outside the run `#include`s any of the seven HEAD files.

Headers: engine/CThingSwitch.h only (`logs/CThingSwitch.h.diff`, add-only): new `FABLE_RETAIL_CTHINGSWITCH_CTOR` (the public default ctor),
`_TRIGGERS` (the five protected IAEXXZ handlers) and `_OVERRIDES` (slots 3 MAE, 19, 25, 27, 36, 59, the new slot 71 OnThingWithScriptNameApplied; slots
2 / 4 / 8 / 22 / 61-63 under `#ifndef` of the older _SAVE / _LEVELSCRIPT_PASS26 / _ONCREATE / _VSLOTS / _VSLOTS2 opt-ins). No destructor declared (R1).
hdrcheck2 (`logs/hdrcheck2.txt`): default and every pre-existing macro `=same` (the three new macros DIFF by design). Includer proof (ppid.py, direct + one
header level, `logs/ppid.txt`): 18 files, 0 differ. Not in BRIEF_DEF21's set.

Tables: TABLE_CHANGES.tsv deletes the made-up binders `?SerialiseGameState@CThingPhysical@@QAE_NPAVCPersistContext@@@Z` 0x006A5AF0 (witness 0x0083C230)
and `??3CThingGameObject@@SIXPAX@Z` 0x004C73B0 (witness 0x00529BA0; in no PDB set). SLOT_TABLE_CHANGES_ok.tsv: 9 slotscreen-kept `??_7CThingSwitch`
lines (slots 2, 4, 8, 22, 27, 61, 62, 63, 71; witness 0x00529B00), each target's manifest name the slot's method (checked). No relabel.

EXPECTED_MOVES.tsv (trksim2: rows, SELF_SYMBOLS, TABLE_CHANGES and the slot lines applied): 6 moves to agree_pdb (0x00529B60, 0x0083BE30, 0x0083BE40,
0x0083C230, 0x0083CD70 agree_unverified; 0x006A5AF0 split_fixable, its made-up binder deleted).

T3: 0x0083C230 is a binder on T3 nf310 line 1021 (0x006A5AF0): it now binds the PDB virtual and its made-up binder line is deleted. The line stays open
for 0x0083D940 (CThingPhysicalSwitch::SerialiseGameState, still a non-virtual CPersistContext* self); the holds stage passes without T3PORT (the line
names the binders only in its reason column).
