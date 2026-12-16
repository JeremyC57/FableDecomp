# N4_FIX1: the fixes from the pre-3d orphan sweep

PLAN3 kit (N4, round 1). Every PLAN3 landing before c7b6c3267b (N1_TOOLS3) ran without gate step 3d. The sweep re-ran step 3d's census
on the spellings those 78 landings removed, at the tip. This kit fixes the 5 orphans it found (4 symbols, 4 kits):
- three in-place owner fixes;
- one self_symbols line.

Gate: see the last section. Tracker: 1 move.

## The sweep (read only; lane `$S/tools1/pre3d/`)

1. **Removed symbols.** For each of the 78 `land: ... (PLAN3 kit ...)` commits before c7b6c3267b, self_symbols.tsv and
   reloc_bindings.tsv were diffed parent to commit, using orphan_check's own address reading.
   - 362 (commit, symbol) pairs lost their last address; 361 still have none at f9639fdf2a.
2. **Census.** One `orphan_check.py` run over the 361 symbols, at nice 10 with 2 jobs:
   - 30,929 candidate objects;
   - 29,740 symbol-cache hits and 1,189 compiled;
   - about 40 min.
3. **Cross-check.** Every landed row with a cache entry (36,308 rows) was scanned for the same symbols, with the same result.

| Kit | Removed spelling (old address) | Landed object | Use | Fix here |
|---|---|---|---|---|
| S2_E2X (2edf33cca9) | `?GetChunkInfo@C3DMeshFileEngineMaterialChunk@@UBE?AVCCharString@@XZ` (0x00AC51D0) | 0x00AC56F0 | reference only: vftable slot 2 of its row-local model | the model's slot-2 base and override return `const CCharString`, which is S2_E2X's own pattern for 0x00AC51D0 |
| N1_TCP (619c34ff9a) | `??1CBaseClassNonCopyable@X_006e11f0@@UAE@XZ` (0x0099A300) | 0x006E11F0 | reference only: the stand-in params classes' pick-any destructors | the stand-in `X_006e11f0::CBaseClassNonCopyable` becomes `using ::CBaseClassNonCopyable;` (engine/CBaseClassNonCopyable.h, already included through engine/CTCParamsPhysicsBase.h). The object now names only the PDB `??0CBaseClassNonCopyable@@IAE@XZ` / `??1CBaseClassNonCopyable@@MAE@XZ`, as the leaf already did. This also drops a stand-in `??0` reference that never had a table address. |
| G03 (39e7a1b14f) | `?_M_insert_overflow@?$CResultVector@PAVCThing@@@@QAEXPAPAVCThing@@ABQAV2@ABU__true_type@@K_N@Z` (0x00436AC0) | 0x006C1DD0 | definition: a same-TU stand-in body, called by the leaf where retail calls 0x00436AC0 | G03's port onto engine/CThingSearchTools.h (below) |
| K02 (a9f7f88dde) | `??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z` (0x004A9260) | 0x0049CDD0, 0x004A6E30 | definitions | a table gap, not a code defect (below) |

## 0x006C1DD0: G03's port (one build round, closed)

**The row.** It now follows 0x005ED860, the G03 home: the shared `CThingSearchTools::GetAllThings` body with the opt-ins `ALLTHINGSBODY`,
`_EGOD`, `CTHING_STATTYPEFLAGS`, `CTHING_SCANINCLUSION_ISALIVE` and `CTHINGFILTER_HASTC_OUTOFLINE`, plus an explicit instantiation. These
are the opt-ins with which the landed caller 0x006C0B20 already emits a copy equal to retail 0x006C1DD0.

**The self.** It respells from the made-up
`??$GetAllThings@VCThing@@U?$CResultVector@PAVCThing@@@@V?$CFilter_Bind2@...@@@CThingSearchToolsMethods@@QAEX...@Z` to the two-PDB name
`??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEX...@Z`.
Two sources give that name:
- Ego_r.pdb, at Ego_r 0x006F9EE0;
- FableWin.pdb, in `debug\tc_buyable_house.obj`.

reloc_bindings already lists it at 0x006C1DD0, witnessed by 0x006C0B20.

**The leaf.** It now calls `?PeekClassList@CThingSearchTools@@IBE...` and the STLport
`?_M_insert_overflow@?$vector@PAVCThing@@...@IAEX...I_N@Z`, the self of 0x00436AC0. LEAFEQ passes: 158 bytes, 4 relocations, 3 map lines.

**Results.**
- Regrade: RELOCATION_MATCH, test PASS, under strict headers and strict leaf.
- Step 6b new-self check: 1 identical pick-any copy, 0x006C0B20's.
- Step 3d on the old self: 0 landed objects define or reference it (25,019 candidates, all from the cache).
- Overlap with pending kits: none. No pending kit's FILES.tsv stages engine/CThingSearchTools.h. S2_CST, the last kit that did, landed as
  9d85086425.

## 0x0049CDD0: K02's "orphan" is a missing self line

K02 respelt 0x004A9260 to `??_GCGameNavigatorManagerExternalInterface@@UAEPAXI@Z`. Its RESIDUAL_OK already notes that the old spelling is
"the self of other landed copies at their own addresses". That home is 0x0049CDD0, and it never had a self_symbols line, so the spelling
read as having no address.

Evidence:
- **RTTI:** retail vftable 0x01238B8C is `??_7CNavigatorManagerExternalInterface@@6B@`, the one the census binds for 0x0049CDD0's leaf
  (COL 0x01333298). Its slot 0 is 0x0049CDD0.
- **Census:** the census self of 0x0049CDD0 is `??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z` (RELOCATION_MATCH).
- **Other names:** no other name is recorded for 0x0049CDD0 in self_symbols.tsv (no line at all), the census, or descriptive_names.tsv.
- **PDB name sets:** FableWin.pdb (`debug\world.obj`, S_GPROC32 `CNavigatorManagerExternalInterface::'scalar deleting destructor'`) and
  Ego_d (`ghidra_out/egod_carved_names.tsv`); Ego_r has no record. That is two PDB name sets, so it is **not** a one-PDB name. The
  coordinator asked for a one-PDB mark; Ego_d is not the only source, so no ONE_PDB note is added. No descriptive_names line is needed.
- **The copy:** 0x004A6E30's copy (CWorld::Init emits it) is pick-any and comdat_cmp IDENTICAL to 0x0049CDD0's. Both are selection 2,
  31 B, and their relocations are `??_7CNavigatorManagerExternalInterface@@6B@` and `??3@YAXPAX@Z`.

Fix: one SELF_SYMBOLS.tsv line, `0049cdd0 ??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z RELOCATION_MATCH`.

Tracker move: none. The tracker already read the address from the census self, and the gate's step 8 shows 0 moves for 0x0049CDD0.

**A note for the tools** (not fixed here): self_symbols.tsv holds about 30.6k of the 58.6k landed rows. orphan_check calls a removed spelling
"gone" when neither table gives it an address, so a removed spelling whose real home row has no self line reads as an orphan. That is
this K02 case.

## Gate files

- **OWNERS.tsv:** 0x00AC56F0, 0x006E11F0, 0x006C1DD0, all in place. The two row-local-model rows are in HDR_AS_HEAD.txt; they carry
  their HEAD warnings unchanged.
- **RENAME.tsv:** 3 map lines, for the rename equality of 0x00AC56F0 and 0x006E11F0.
- **LEAFEQ.tsv:** 2 map lines, plus the self respell, for 0x006C1DD0.
- **SELF_SYMBOLS.tsv:** 0x0049CDD0 added; 0x006C1DD0 replaced. RENAMED.tsv lists the old 0x006C1DD0 self.
- **VT_ACCEPT.tsv** and `logs/vt_00ac56f0.expected`: 0x00AC56F0's verdict is HEAD's GATE2 BAD with slot 2 corrected. HEAD named the
  removed `?AV` spelling; the slot now names the 0x00AC51D0 self. Slots 0, 1 and 3-8 are unchanged.
- **EXPECTED_MOVES.tsv:** 0x006C1DD0 moves split_fixable to agree_pdb.
- TABLE_CHANGES and T3_ADD are empty.

## Gate result
`KIT_N4_FIX1_GATES_PASS` at `8c3003d7ca`, after N4_ASM1 (9035d820ec) and S1_SIG3 (d87a36b2b6) landed (`logs/gate.log`, `logs/STEPS.tsv`):

| Step | Result |
|---|---|
| 3 | self_symbols: 1 added, 1 replaced |
| 3d | 1 symbol, the old 0x006C1DD0 self: 0 definers or referencers (25,017 candidates) |
| 4 | regrade 3 / 3 under strict headers and strict leaf |
| 5 | pk_all: 0 NEQ gained; 21 no-home pick-any copies listed (unreached header inlines of 0x006C1DD0's object), 0 stopping |
| 6 | vtgate2: 1 OK, 1 as recorded |
| 6b | 0 clashes; new-self check: 1 identical pick-any copy |
| 7c | OBJEQ_RENAME PASS for 0x00AC56F0 and 0x006E11F0 |
| 7d | LEAFEQ PASS for 0x006C1DD0 |
| 7b | owner link: 0 LNK2005 |
| 8 | 1 move, as expected |

The sweep's lists are in `logs/`:
- `SWEEP_LANDS.txt`: the 78 commits;
- `SWEEP_REMOVED.tsv`: the 362 removed pairs;
- `SWEEP_ORPHANS.tsv`: orphan_check's verdicts;
- `SWEEP_CACHED_ORPHANS.tsv`: the cache cross-check;
- `sweep_tools/`: the lane scripts.

## Includer check (coordinator, after N1_E1C's thin-row include gap)
No landed row includes a source this kit changes. At origin `36a99fe944`, a case-insensitive `git grep` over `rebuild/src`,
`rebuild/tests` and `rebuild/include` was run for:
- the three changed sources:
  - `C3DMeshFileEngineMaterialChunk_C3DMeshFileEngineMaterialChunk_00ac56f0.cpp`;
  - `CTCDParticleEmitter_Create_006e11f0.cpp`;
  - `CThingSearchTools_GetAllThings_006c1dd0.cpp`;
- 0x0049CDD0's source (table-only change);
- any `#include` naming 00ac56f0, 006e11f0, 006c1dd0 or 0049cdd0.

Each search found 0 hits. No source is renamed, deleted or thin-rowed.
