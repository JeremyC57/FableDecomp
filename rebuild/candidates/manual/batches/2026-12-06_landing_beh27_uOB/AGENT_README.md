# runs/uOB (agent BEH27, 2026-12-06): the CThingObject ctor unit (0x007031C0 with OnCreate, IsCover, IsOfType, ~CThingObject, ??_G)

Worktree HEAD a97a0180b1 (BEH26 landed). Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/` (src/ mirrors rows/ via
syncsrc.sh, so the thin rows' `#include` of the ctor row reads the run's version). `logs/vland_new.log`: 6 rows, 6 RELOCATION_MATCH, every test PASS
under its registered PassPattern (four tests rewritten in tests/: 0x00703780, 0x0087C420, 0x007042A0, 0x00704280; the last keeps `VDD_PARITY_OK`),
0 RELOC_IDENTITY. HEAD's `/Oa` flag on 0x007042A0 is dropped (noflags.txt: the thin row compiles with the ctor row's flags). WARNs: STANDIN_LEAF on 0x007042A0 and RELOC_NAME on 0x00704280 (both the catalog `_unattributed::~CSharedOwner_007042a0`, expected to clear with
relabel.tsv: the WARNs are expected to clear once the coordinator relabels, not regraded after it) and STANDIN_LEAF on the thin ??_G 0x00704280 (catalog `scalar_deleting_destructor`, as BEH24-26's thin rows; no relabel).

**READY pending HEADER_REQUESTS 1** (engine/COccupiableDef.h is agent DEF's: one add-only `FABLE_RETAIL_COCCUPIABLEDEF_STATGETTYPENAME`, needed by
0x0087C420 only; without it IsOfType cannot be ported, IsCover cannot bind 0x0087C420's self, and ruling 2 keeps the ctor from landing).

| address | role | old self | new self | grade | vtgate2 |
|---|---|---|---|---|---|
| 0x007031C0 | ctor (port) | `??0CThingObject@@QAE@XZ` | same (Ego_r + FableWin; Leaf line was truncated) | RELOCATION_MATCH | OK |
| 0x007032F0 | slot 8 (respell + port) | made-up `?OnCreate@CThingObject@@QAE_NXZ` | `?OnCreate@CThingObject@@MAE_NXZ` (Ego_r + FableWin) | RELOCATION_MATCH | - |
| 0x00703780 | slot 64 (respell + port) | stand-in `?vfunc_64@CThingObject@@UAE_NXZ` | `?IsCover@CThingObject@@UBE_NXZ` (Ego_r + FableWin) | RELOCATION_MATCH | - |
| 0x0087C420 | IsCover's callee (respell + port) | `?IsOfType@CTCSinglePersonOccupiable@@QAE_NK@Z` | `?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z` (Ego_r + FableWin) | RELOCATION_MATCH | - |
| 0x007042A0 | thin ??1 of 0x007031C0 (respell) | made-up `??1CSharedOwner_007042a0@@QAE@XZ` | `??1CThingObject@@UAE@XZ` (FableWin, one PDB set) | RELOCATION_MATCH | OK |
| 0x00704280 | thin ??_G of 0x007031C0 (respell) | made-up `?CThingObject_scalar_deleting_destructor@@YIPAXPAVCThingObject@@HI@Z` | `??_GCThingObject@@UAEPAXI@Z` (FableWin, one PDB set) | RELOCATION_MATCH | OK |

Why six rows (landing beh25_uTN ruling 2; landing beh26 ruling 1): the ctor on the shared headers emits `??_7CThingObject` (retail 0x01264DCC, 71
slots); slots 8 (OnCreate) and 64 (IsCover) had made-up / stand-in selves, respelt here (22 / 40 went in beh26_uOBs). IsCover binds the PDB IsOfType, so
0x0087C420 is respelt with it (NAME_FIXES landing beh26 line 1). R1: both PDB type records mark ~CThingObject `public virtual compiler-generated`,
so no destructor is declared; the ctor TU emits retail's 28-byte ??_G (call form) and the implicit ??1CThingObject out of line (the CDefPointer PDef
release, 41 bytes, tail `jmp ~CThingGameObject`), so 0x00704280 / 0x007042A0 become thin rows of the ctor row (retail's TU: 0x00702CC0..0x007042C9).

Ports:
- 0x007032F0 OnCreate: `if (Dead) return false;` ... `appearance->SetMainGraphic(PeekDefinition().Graphic); appearance->SetScale(Scale);`,
  `CThingGameObject::OnCreate()` / `ValidateInitialisation()`, the def's DieOffTimer, and the sprite rotation through
  `GetTCOfLeafType(&sprite)` (FableWin ??$GetTCOfLeafType@VCTCGraphicAppearanceSprite@NGraphicAppearance@@@CThing@@..., 0x01D87B00, one PDB set) with
  `1.0f / (CMainGameComponent::GetConstantFPS() * PeekDefinition().RotationTime)`. EQ 380 on the first trial. ValidateInitialisation is declared by the
  existing FABLE_RETAIL_CREATURE_ONCREATE_PASS27 opt-in in CThingPhysical.h (declarations only there; reused, no CThingPhysical.h edit).
- 0x00703780 IsCover: `const CTCSinglePersonOccupiable* tc; if (PeekTC(&tc)) return tc->IsOfType(OCCUPY_TYPE_COVER); return false;` EQ 69.
- 0x0087C420 IsOfType: `CDefPointer<const COccupiableDef> def; if (GetParentThing().PeekBaseDef().GetSubDef(&def) && (def->TypeFlags & type))
  return true; return false;` with the shared CDefClassBase_GetSubDef.h body kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, the
  0x0066BC10 precedent): retail's TU holds IsOfType and the GetSubDef<COccupiableDef> COMDAT together (0x0087C420 / 0x0087C490), and the visible
  body gives retail's zero store after the push and the in-place `dec [ecx+4]` release (an external GetSubDef DIFFs under all four release
  forms: SELFDELETING, COUNTREF and default 95 bytes, POINTEE 119). The TU's GetSubDef<COccupiableDef> copy is EQ 182 against 0x0087C490 (pk EQ).

Checks:
- vtgate2 with `VTG_EXTRA=SELF_SYMBOLS.tsv` (`logs/vtgate2.txt`): GATE2 OK on the ctor and both thin objects (??_7CThingObject 71 slots,
  ??_7CThingGameObject 71, CIntelligentPointer 1), 0 notes.
- pk_all on the six objects (`PK_post.tsv`): 0 NEQ.
- Relocation symbols (`logs/relocs.txt`, objdump -dr, leaf functions): ctor ??0CThingPhysical@@QAE@K@Z, ??_7CThingGameObject, ??0CBaseIntelligentPointer,
  the CIntelligentPointer vftable, ??_7CThingObject; OnCreate ?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z, ?OnCreate@CThingGameObject@@MAE_NXZ,
  ?ValidateInitialisation@CThingPhysical@@IAE_NXZ, ?DELTA_NOTIONAL_ZERO@@3MB, the non-const LowerBound, ??0CCharString@@QAE@PBDJ@Z,
  ?Compare@?$CBasicString@D@@KIJPBD0@Z, ??1CCharString@@QAE@XZ, ?ConstantFPS@CMainGameComponent@@1JA, ?SetRotationAngle@...@@QAEXM@Z; IsCover the const
  LowerBound and the PDB IsOfType; IsOfType ??$GetSubDef@VCOccupiableDef@@@...QBE_N...; ??1 ??1CThingGameObject@@UAE@XZ; ??_G ??1CThingObject@@UAE@XZ,
  ??3CThing@@KIXPAX@Z. Every one is its address's self / landed leaf or a PDB spelling.
- NF532-4 identity: none of the six selves is a self, a bound spelling or a `// Leaf:` at another address (binds.py).
- land_check pre: the claim copy stops only on the claim line (no `BEH27` claim line); the no-claim copy PASS (screen, holds, results 6, stale, HEAD graded + pk_head on all 6; HEAD had 2 NEQ, in 0x007031C0 and 0x0087C420, both cured), `logs/land_check_pre*.log`, `logs/REPORT_pre_noclaim.md`.
- holds.py: no T3 line, live lock or open claim names any of the six rows.

Headers (`logs/<h>.diff`, add-only apart from static-assert pins; hdrcheck2 `logs/hdrcheck2.txt`: default and every pre-existing macro `=same`;
_CTOR and _ISOFTYPE DIFF by design; _STATGETTYPENAME and the sprite _ROTATION nest inside _VIRTUAL_MODEL / _PASS22, so hdrcheck2 alone shows them
=same, and _VIRTUAL_MODEL preprocesses with an error on its own (`same[26](cpp-err)`): that configuration is covered by the includer proof, whose
three _VIRTUAL_MODEL includers 0x004D4E78 / 0x004DE8B2 / 0x004E0D33 are SAME; includer proof (incproof.sh: every landed row / test including any run header, direct or through rebuild/include, preprocessed
with and without the overlay) `logs/ppid.txt`: 248 includers, 248 SAME, 0 DIFF, 0 ERR):
- engine/CThingObject.h (mine): new `FABLE_RETAIL_CTHINGOBJECT_CTOR` (the public default ctor).
- engine/CTCSinglePersonOccupiable.h (mine): new `FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE` (IsOfType QBE, includes EOccupyType.h).
- engine/EOccupyType.h (NEW): the Ego_r.pdb LF_ENUM 0x2795B (OCCUPY_TYPE_NONE 0, _COVER 1, _SLEEP_POINT 2, _PREFERRED_FIRE_POINT 4).
- engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h (not in my set, not in BRIEF_DEF21's set): new `FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ROTATION`
  inside the _PASS22 class (StatGetInterfaceType / StatGetClassTypeName inline, FableWin one PDB set; SetRotationAngle, Ego_r + FableWin); its size
  assert pinned `FABLE_STATIC_ASSERT_AT(18, ...)`.
- engine/COccupiableDef.h (agent DEF's: HEADER_REQUESTS 1): new `FABLE_RETAIL_COCCUPIABLEDEF_STATGETTYPENAME` inside the _VIRTUAL_MODEL class
  (FableWin ?StatGetTypeName@COccupiableDef@@SI?AVCCharString@@XZ, one PDB set); its three virtual-model asserts pinned AT(29) / AT(30) / AT(31).

Tables: TABLE_CHANGES.tsv deletes four made-up / stand-in binder lines whose witnesses are run rows (`?HasProperty@CTCBase@@QAE_NK@Z` 0x0087C420 w
0x00703780; `?Free@CThingObject@@QAEXXZ` 0x004C73B0 w 0x00704280; `??1CThingGameObject@@QAE@XZ` 0x00838A00 w 0x007042A0;
`?GetSubDef@CDefClassBase@@QAE_NPAUCDefPointer_CSubDef@@@Z` 0x0087C490 w 0x0087C420; none in any PDB set). Other emitters checked: no other landed
row source declares these four forms (the other `~CThingGameObject()` local models, 0x0083D6D0 / 0x00835B10, declare it virtual: UAE). SLOT_TABLE_CHANGES_ok.tsv: 20 slotscreen-kept
`??_7CThingObject` lines (slots 3, 4, 11, 19, 22, 25, 27, 36, 40, 41, 44, 48, 49, 54-58, 65, 70; witness 0x007031C0), each target's manifest name the
slot's method (checked); slots 8 / 64 are the run's own selves; ??_G skipped. relabel.tsv: 0x00703780 CThingObject IsCover (was vfunc_64),
0x007042A0 CThingObject ~CThingObject (was _unattributed ~CSharedOwner_007042a0).

EXPECTED_MOVES.tsv (trksim2: rows, SELF_SYMBOLS, TABLE_CHANGES, the slot lines and relabel.tsv applied): 7 moves: 0x007032F0 / 0x00703780 / 0x00704280
agree_unverified -> agree_pdb, 0x007042A0 standin -> agree_pdb, 0x00838A00 and 0x0087C490 split_fixable -> agree_pdb (their made-up binders deleted),
0x0087C420 split_unknown -> split_fixable: two other landed binders still use other spellings (0x006A89E0 `QBE_NK`, 0x006A8930 `QAE_NW4EOccupyType`;
NAME_FIXES 1-2, not in this run).

T3: none (holds.py; no T3 line names any of the six rows).
