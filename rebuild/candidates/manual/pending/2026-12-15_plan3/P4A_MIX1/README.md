# PLAN4 kit P4A_MIX1: two E1 thin deleting destructors, two GetCameraManager pairs, PeekGlobalAmbientColour and GetMeshEffect move onto their RTTI / PDB spellings (8 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 7: the mixed kit the round-6 handback named. It holds the two thin-row candidates of P4A_E1U,
the unseen E3 rows (the CGameCameraManager::GetCameraManager pair, CIEngine::PeekGlobalAmbientColour, CEngineInternalPrimitiveMeshBase::GetMeshEffect)
and the base pair CAIGameCameraBase::GetCameraManager (T3 nf324), added with the coordinator's agreement.

- Gated on origin tip 70f1f0ce9f (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_MIX1_GATES_PASS` (run 1).

**Tracker moves: 8**, all rtti_identified -> agree_pdb. EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run
(`logs/TRACKER_DRY.txt`). No address gains a spelling.

| tracker moves | count |
|---|---:|
| per kit (P4A_MIX1) | 8 |

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| E1 thin deleting destructors (P4A_E1U NOHOME_EQ + vtgate2 OK) | 2 | 2 | 0 | 0 |
| E3 member stand-ins (0x0069E1D0 / 0x0069E1E0 / 0x00B28B60 / 0x00BA8070) | 4 | 4 | 0 | 0 |
| nf324 free stand-ins (0x006970B0 / 0x006970C0) | 2 | 2 | 0 | 0 |
| owner changed in place (0x00BDD6B0, the emitter of 0x00BDF740) | 1 | 1 | 0 | 0 |

## Rows (9 owners in place; no source renamed; one shared header gains a guarded declaration)
| row | new self | was | model | leaf |
|---|---|---|---|---|
| 0x0098C390 | `??_GCShaderConstantRange@@UAEPAXI@Z` (slot 0 of 0x0129A04C) | `?ScalarDeletingDestructor@CShaderConstantRange@@QAEPAXI@Z` | Option S thin row of 0x00987D50 (the constructor TU) | EQ 30 B |
| 0x00BDF740 | `??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z` (slot 0 of 0x012A7D94) | `?ScalarDeletingDestructor@CLocalDetailObjectCollectionType@@QAEPAXI@Z` | Option S thin row of 0x00BDD6B0 | EQ 30 B |
| 0x00BDD6B0 (owner) | `??0CLocalDetailObjectCollectionType@@QAE@XZ` (unchanged) | - | engine/CBaseClassNonCopyable.h replaces the local base model; no user-declared destructor | EQ 29 B |
| 0x0069E1D0 | `?GetCameraManager@CGameCameraManager@@UBE_NPAPBV1@@Z` (slot 10 of 0x0125C754) | `?GetCameraManager@CGameCameraManager@@QAE_NPAPAX@Z` | engine/CGameCameraManager.h, FULL (the 0x006976F0 preamble) | EQ 11 B |
| 0x0069E1E0 | `?GetCameraManager@CGameCameraManager@@UAE_NPAPAV1@@Z` (slot 9) | same stand-in spelling | same | EQ 11 B |
| 0x006970B0 | `?GetCameraManager@CAIGameCameraBase@@UBE_NPAPBVCGameCameraManager@@@Z` (slot 10 of 0x0125C1F4) | `?CAIGameCameraBase_GetCameraManager@@YI_NPAXHH@Z` | engine/CAIGameCameraBase.h retail branch | EQ 5 B |
| 0x006970C0 | `?GetCameraManager@CAIGameCameraBase@@UAE_NPAPAVCGameCameraManager@@@Z` (slot 9) | same stand-in spelling | same | EQ 5 B |
| 0x00B28B60 | `?PeekGlobalAmbientColour@CIEngine@@UBE?BVCRGBFloatColour@@XZ` (slot 84 of 0x012A0D24) | `?PeekGlobalAmbientColour@CIEngine@@QAE?AUCRGBAColour_00b28b60@@XZ` | engine/CIEngine.h (the 0x00B28B40 preamble) + engine/CRGBFloatColour.h | EQ 23 B |
| 0x00BA8070 | `?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z` (slot 26 of the mesh primitives' vftables) | `?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@QAE_NAAUCIVCountedPointer@@@Z` | engine/CEngineInternalPrimitiveMeshBase.h (new GETMESHEFFECT opt-in) + engine/CIVCountedPointer.h (counted copy + ASSIGN) | EQ 54 B |

Evidence and checks:
- **Thin rows:** RTTI slot 0 of the one-slot vftables 0x0129A04C / 0x012A7D94; the bodies are scalar (`test byte ptr [esp+4],1`), so the kind is
  ??_G (NF424). Ego_d (egod_carved_names.tsv) has both `??_G` spellings, and FableWin has the `??_E` slot aliases. Two sources each.
  - 0x0098C390: the landed constructor 0x00987D50 emits the implicit destructor's ??_G, which calls ~CBaseClass 0x0099A2E0 as retail does.
  - 0x00BDF740: HEAD's 0x00BDD6B0 model declared `virtual ~CLocalDetailObjectCollectionType();` out of line, so its ??_G called a
    `??1CLocalDetailObjectCollectionType@@UAE@XZ` that retail does not have. Retail's ??_G calls ~CBaseClassNonCopyable 0x0099A300 directly,
    with no vptr store. Measured in one build round:
    - out-of-line declaration: wrong callee;
    - a declared `virtual ~X() { }`: 36 B, with the vptr store;
    - no user-declared destructor: EQ 30 B, callee `??1CBaseClassNonCopyable@@MAE@XZ` (bound at 0x0099A300).
    The owner also takes engine/CBaseClassNonCopyable.h in place of its local base model. Its constructor leaf is unchanged (LEAFEQ 29 B).
- **GetCameraManager pairs:** FableWin.pdb lists each pair const first, then non-const:
  - CGameCameraManager: 0x021FC9F0 / 0x021FCA10;
  - CAIGameCameraBase: 0x021FC870 / 0x021FC890.
  Retail's bodies keep that order: 0x0069E1D0 / 0x0069E1E0 and 0x006970B0 / 0x006970C0. The vftable slots agree: VC7.1 lays an overload group
  out in reverse declaration order, so the const overload is slot 10 and the non-const one slot 9, as engine/CAIGameCameraBase.h records.
  Two sources (PDB object order + RTTI slot). Ego_r.pdb also has the CGameCameraManager UAE spelling.
- **0x00B28B60:** RTTI slot 84 of CIEngine's vftable, as CIEngine.h declares (slot 83 is the landed PeekGlobalDiffuseColour 0x00B28B40). The
  spelling is in the FableWin name set (one PDB name set; the RTTI slot is the second source).
- **0x00BA8070:** RTTI slot 26 of CEngineInternalPrimitiveMeshBase's vftable 0x012A41D4 and its 9 derived mesh classes (rtti-vtables-full.tsv).
  The spelling is in the FableWin name set. The inlined assignment is the FableWin `??4?$CIVCountedPointer@..@@QAEAAV0@ABV0@@Z` shape
  (CIVCountedPointer.h's ASSIGN opt-in).
- **Tests:**
  - The CAIGameCameraBase tests spelled the stand-in function. They are rewritten as standalone models of the virtual (HDR_GATE notes, not a stop).
  - The other rows' tests are standalone and link no row: unchanged.
- **Includers:** one, 0x00BDF740 includes 0x00BDD6B0. Both are kit rows (include_gate: 0 not carried).
- **Pending overlap:** no pending kit names any row or the header.
- **Verbatim TU copies (R5):** none.
- **descriptive_names:** no line on any old spelling.

## Shared header (claimed with the coordinator, granted)
- engine/CEngineInternalPrimitiveMeshBase.h gains one guarded, add-only block. It declares the override
  `virtual bool GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>&)const;` under `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETMESHEFFECT`.
  There is no layout change, and the size assert is already pinned (`FABLE_STATIC_ASSERT_AT(54, ...)`).
- Step 4b: 64 includers, 1 differs, and it is the kit's own row (0x00BA8070).

## Tables
- reloc_bindings, 2 adds (witness = the emitter that stores the vftable):
  - `??_GCShaderConstantRange@@UAEPAXI@Z` -> 0x0098C390 (witness 0x00987D50);
  - `??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z` -> 0x00BDF740 (witness 0x00BDD6B0).
  Multi-target 44 -> 44.
- self_symbols: 8 respelt in place (SELF_SYMBOLS.tsv). Step 3c 1,023 -> 1,021: the two stand-in spellings that each sat at two addresses are gone.

## Gates (`logs/land_check.log`, run 1)
- **1:** include_gate 11 paths, 1 includer line, 0 not carried. 1e: 0 gained warnings, 2 notes (the test models). Step 2 flags bad 0.
- **3:** 2 adds, 0 already present. **3c:** 1,023 -> 1,021, widened or new 0; 8 respelt selves, 0 descriptive lines on an old spelling.
- **3d:** 6 symbols leave the tables; 0 are still a live self. 3b: 0 residual binders.
- **4:** 9 / 9 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; HDR_AS_HEAD empty). 4b as above.
- **5:** pk_all EQ 1, NOADDR 7, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 5 listed, unreached (`logs/NOHOME_gained.txt`):
  - 0x00B28B60's inline `??0CRGBFloatColour@@QAE@MMMM@Z`;
  - 0x00BA8070's inline CIVCountedPointer / CIVCountedPointeeBase helpers (`??4`, `Release` x2, `AddRef`). HEAD's object emitted the same
    helpers under its local model's names.
  All are inlined into the leaf.
- **6:** vtgate2: 3 objects with a vftable (0x0098C390, 0x00BDF740, 0x00BDD6B0), 3 OK, 0 VT_ACCEPT lines.
- **6b:** strong-definition 0 clashes, 0 HEAD debt. New-self check: 8 new selves; 10 objects define a self, 9 of them identical pick-any copies.
  **OUTSIDE: 1 listed, not a stop** (`logs/OUTSIDE_COPIES.txt`). 0x0098D490's object has its own `??_GCShaderConstantRange@@UAEPAXI@Z`
  copy, DIFFERENT from the home and IDENTICAL to its own HEAD copy (pre-existing; this kit does not change it).
- **7d:** LEAFEQ PASS 9 / 9. **7b owner link:** kit LNK2005 / LNK1169 0. HEAD owner objects: 3 lines (rc 145). Gained 0.
- **8:** moves 8 == expected 8; 0 addresses gain a spelling. 8b: 0 T3 lines added.
- **N1_TOOLS3 lines:**
  - NEQ 0;
  - bookings 0;
  - reached no-home copies stopping 0, listed 5;
  - outside copies listed 1 (0x0098D490);
  - 3d uncleared 0.
- Multi-target 44 -> 44; step 3c 1,023 -> 1,021. LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## T3
- Added: none.
- To strike after landing (coordinator): `nf324 0x006970B0` and `nf324 0x006970C0`, both closed by this kit.
- No other T3 line names a kit row (grep of every row address).

## Landing block
Queue subject: `land: two E1 thin deleting destructors, both GetCameraManager pairs, PeekGlobalAmbientColour and GetMeshEffect move onto their RTTI / PDB spellings (PLAN4 kit P4A_MIX1)`

Body: 8 rows respelt in place (rtti_identified -> agree_pdb): 8 tracker moves.
- The deleting destructors of CShaderConstantRange 0x0098C390 and CLocalDetailObjectCollectionType 0x00BDF740 become Option S thin rows of
  their constructor TUs. The 0x00BDD6B0 owner drops its out-of-line destructor declaration (retail inlines the implicit one) and takes
  engine/CBaseClassNonCopyable.h.
- CGameCameraManager / CAIGameCameraBase::GetCameraManager are placed const / non-const by FableWin object order and the reversed overload slots.
- CIEngine::PeekGlobalAmbientColour and CEngineInternalPrimitiveMeshBase::GetMeshEffect move onto the shared headers. The mesh-base header gains
  one guarded declaration opt-in.

Two reloc_bindings adds; step 3c 1,023 -> 1,021. No source renamed. Strike nf324 0x006970B0 / 0x006970C0 after the landing.
