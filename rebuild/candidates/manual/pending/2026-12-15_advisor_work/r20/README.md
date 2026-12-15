# Advisor work kit r20: 0x005B9641 CTCInventoryClothing::DrawPreparePrimitivesForRendering, with the CCountedPointer<C3DSkeletalMorph> identities fixed (Codex Q2, 2026-12-15)

Codex's Q2 answer (`pending/2026-12-15_codex_answers/`) asked that the identity of 0x005BA0CC / 0x005BA0F8 / 0x005BA4E5 / 0x005BA4F1 be settled
before the row lands. It is settled here from retail call sites, the PDB layout and the landed precedent pairs: **the table was wrong.**
The 44-byte bodies are ReleaseData and the 5-byte jumps are the destructors. So the row takes the pass 33 text, which keeps the TU's
FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA define, and not Codex's 2026-12-15 text, which drops it. The kit also respells the table and
the four tracker items Codex lists. Staged and gated, nothing landed. Gated by `land_check.sh` on origin/FullDecomp c3a9511678 (no local base);
the last line of a passing run is `ADV_R20_GATES_PASS` (`logs/land_check.log`).

## Identity (`logs/IDENTITY.txt`)
- **0x007874C0** (CTCSkeletalMorph's scalar deleting destructor) destroys its member PSkeletalMorph with `call 0x005BA4F1` at 0x007874CC.
  Ego_r gives the member as a plain `CCountedPointer<C3DSkeletalMorph>`. Member destruction calls the destructor, so **0x005BA4F1 is
  `??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ`**. It is `jmp 0x005BA0F8`, so the 44-byte 0x005BA0F8 is ReleaseData.
- **Precedent:** the landed table binds the three pairs engine/CCountedPointer.h cites the same way: ReleaseData is the 44-byte body and
  `??1` the 5-byte jmp (CComponent 0x004291DE / 0x00429C53, CAction 0x00429160 / 0x00429B72, CMeshDataBank 0x0042918C / 0x00429BF9).
  The header's own pass 33 scaffolding blocks already say the same (owner 005ba0f8 = ReleaseData, owner 005ba4f1 = destructor).
- **Const v mutable:** 0x005B9641 calls 0x005BA0CC at 0x005B9901 on the temporary that the converting constructor 0x005BA124 builds
  (a `CCountedPointer<const C3DSkeletalMorph>`), and 0x005BA0F8 at 0x005B9909 on GetPSkeletalMorph's mutable result. 0x005BA4E5 is
  `jmp 0x005BA0CC`.
- **Callers:** only those three sites call any of the four (a scan of every E8 / E9 and every dword). Bytes alone cannot decide:
  both texts zero Data before Info.
- **Names:** FableWin.pdb has all four (`??1` and `?ReleaseData@` for both T); Ego_r keeps none (one PDB set: used as proven, no
  descriptive line).
- **The two 0x005B9641 texts** (compiled here):
  - The pass 33 text binds `?ReleaseData@` at +2C1 / +2C9 and emits ReleaseData copies of 44 bytes and `??1` copies of 5 bytes, as retail.
  - Codex's text binds `??1` there and emits 44-byte `??1` copies. That fits the table's wrong 2026-12-14 spelling.
- **The jumps at 0x005BA4E5 / 0x005BA4F1** are the two destructors: `{ ReleaseData(); }` compiled as a tail jump. 0x005BA4E5 sat in the
  manifest gap after 0x005BA48A and becomes a new 5-byte row.

## Rows
| address | change | symbol now (was) |
|---|---|---|
| 0x005B9641 | new row, 1,455 B, /Gr /Os; pass 33 text + header comment | `?DrawPreparePrimitivesForRendering@CTCInventoryClothing@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` |
| 0x005BA4E5 | new row, 5 B, /Gr /Os (manifest + boundary-starts line) | `??1?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@XZ` |
| 0x005BA0CC | owner respell, renamed file | `?ReleaseData@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAEXXZ` (was `??1` const) |
| 0x005BA0F8 | owner respell, renamed file | `?ReleaseData@?$CCountedPointer@VC3DSkeletalMorph@@@@QAEXXZ` (was `??1`) |
| 0x005BA4F1 | owner port onto the header, renamed file, flags /Gr /Os | `??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ` (was the local `?_Dest_val@@YIXPAUAlloc@@PAUCountedPtr@@@Z`) |
| 0x007874C0 | binder port: member on engine/CCountedPointer.h | binds `??1?$CCountedPointer@VC3DSkeletalMorph@@@@QAE@XZ` (was the stand-in `??1CCountedPointerSkeletalMorph@@QAE@XZ`) |
| 0x005BA765 / 0x005BA778 | self ports, renamed files, /Gr /Os | the two `std::find_if` instances (was stand-ins `_FableUmove_005ba76x@4`) |
| 0x005BC2D7 | self port, renamed file, /Gr /Os | `??1?$vector@U?$pair@VCMeshInfo@...@std@@QAE@XZ` (was the stand-in `OnReadFinished(AutoTinyActiveFile*)`) |
| 0x005BBFD6 / 0x005BBF9D | self ports, /Gr /Os | the four-parameter STLport `map<long, CEnginePrimitiveHandle>` operator[] / insert (was a local three-parameter map) |
| 0x005BC1B0 | Option S thin row of 0x005B9641, flags /Gr /Os | unchanged spelling (the morph-mesh constructor) |

Notes per row:
- **0x005BA0CC / 0x005BA0F8 / 0x005BA4F1 / 0x005BA4E5** are explicit instantiations on engine/CCountedPointer.h with
  FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, the form of the landed 0x004291DE / 0x00429C53. 0x005BA4F1's catalog flags become /Gr /Os.
  Retail's 0x005BA4F1 is not 16-aligned (an /Os COMDAT of the clothing TU). Its HEAD object was /O2 (16-byte section alignment), so step 7d's
  section-characteristics check is replaced by `logs/LEAFCMP_005ba4f1.txt`: both are 5 bytes, equal to retail, and have one relocation
  (`Alloc_destroy` before, `ReleaseData` now).
- **0x007874C0** uses FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY, the 2026-11-20 rule's declaration-only route. This TU is /O2:
  - With the body visible it emits speed-mode `??1` / ReleaseData copies of 53 bytes each. pk_all measured them NEQ against 0x005BA4F1 /
    0x005BA0F8.
  - The leaf is the same either way (it calls the destructor).
  - Its local CTCBase / CArray models predate the kit (HEADER_POLICY at HEAD too, so `HDR_AS_HEAD.txt`). The Leaf line is now the full
    symbol.
- **0x005BA765 / 0x005BA778 / 0x005BC2D7 / 0x005BBFD6 / 0x005BBF9D:**
  - Text: the Codex pass 33 respell units (`rows/005b9641/respell/<addr>`), read as text, on engine/NGraphicAppearance_CMeshInfo.h
    (FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33), stlport/fable_algorithm.h, stlport/fable_map.h and engine/CEnginePrimitiveHandle.h.
  - Each leaf was 0-diff against retail before staging, and step 7d proves each graded COMDAT equals HEAD's under the callee map.
  - Their earlier failure (test LINK_FAIL) is fixed: the find_if tests include the unit and compile the header's STLport __find_if body
    (FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY); the vector and insert tests are Codex's and link the row object.
- **0x005BC1B0's** retail address lies inside the clothing object: between that TU's COMDATs 0x005BC0D3 and 0x005BC277 / 0x005BC29E /
  0x005BC2D7, all EQ to the 0x005B9641 object's copies. Its row-local model defined the constructor strongly. With the new row emitting
  the header's pick-any copy, that was a new LNK2005 in the real link (first run). As a thin row (`OPTION_S.tsv`) it is the parent's unit:
  one definition, leaf equal to HEAD's (step 7d).
- **Tests:**
  - Every respelt counted-pointer row and 0x007874C0 now has a test that includes the row's unit.
  - 0x005B9641 keeps the pass 33 host-model test (as the pass 33 packet).
  - 0x005BBFD6 keeps its landed self-contained test. Codex's needs a grouped link of other owners; that is test debt (`FINDINGS.tsv`).

## Tables
- **`TABLE_CHANGES.tsv`, 8 replace lines.** Each takes a stand-in or wrong spelling off an address:
  - `Alloc_destroy` -> ReleaseData @0x005BA0F8;
  - `??1CCountedPointerSkeletalMorph` -> `??1` @0x005BA4F1;
  - map insert, _M_lower_bound and insert_unique to their STLport spellings @0x005BBF9D / 0x005BAC98 / 0x005BBE32;
  - `FableUmove_construct` -> `__find_if` @0x005BA23A / 0x005BA2A3;
  - `AutoTinyFinishRead` -> `__destroy_aux` @0x005BC29E.
- **12 add lines:** 0x005B9641's leaf bindings that verify_and_land's record_bindings would add at landing (`?ReleaseData@` const
  @0x005BA0CC among them). They are added here so that the tracker gate sees them.
- **Self lines:** 11 lines of `SELF_SYMBOLS.tsv`, plus `RENAMED.tsv` for the respelt selves.
- **Residual-binder census:** 0 residual. `RESIDUAL_OK.tsv` records that the `OnReadFinished` text hits are comments in other rows about
  their own former stand-in.
- **Changes reloc_bindings.tsv.**

## Gates (`logs/land_check.log`, origin/FullDecomp c3a9511678)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 12 / 12 RELOCATION_MATCH, test PASS (0x007874C0 with plain headers: HDR_AS_HEAD, HEADER_POLICY at HEAD) |
| pk_all | EQ 97, NOADDR 365, 0 gained NEQ (one owner NEQ copy HEAD's object also has) |
| vtgate2 | 4 objects with a vftable, 4 OK |
| real VC7.1 link (7, full logs) | 2 row objects + 135 definers: 13 v 13 LNK2005 symbols, 0 new |
| owner link (7b, full logs) | 10 new owner objects + 91 definers v HEAD's owners: 0 gained |
| 7d leaf equality | 9 / 9 PASS (0x005BA4F1: see above) |
| tracker | 10 moves = `EXPECTED_MOVES.tsv`, all to agree_*; no address gains a spelling |
| header equivalence | no header change |

**Definer census** (`logs/DEFINER_CENSUS_*.tsv`):
- Candidates:
  - the landed rows whose self symbol is one the kit's objects define;
  - the rows naming C3DSkeletalMorph, CTCInventoryClothing, the predicate classes, map<long, CEnginePrimitiveHandle> or CEngineTextureMorphSet.
- Compiling those (282 rows for the new rows, 270 for the owners) gave 130 and 85 definers.
- The first real link showed 3 "new" LNK2005 symbols. Two were HEAD debt the census had missed:
  - `ConvertVector` (owner 0x0052E580, strong) is also emitted pick-any by landed 0x006224C0, 0x0060EEB0, 0x00531EC0 and 0x0061E6D0;
  - the C3DAnimationInterpolator two-state constructor (owner 0x00550A20, strong) is also emitted by 0x0064E978 and 0x005502E0.
- Those six HEAD emitters are in both definer lists, so HEAD's link carries its own clash: the g52 HEAD_DUPLICATES reading.
- The third (the morph-mesh constructor v 0x005BC1B0) was real; the thin row fixes it.

## Left for later (`FINDINGS.tsv`)
- The two HEAD clashes above need r16-style owner ports to the pick-any form: 0x0052E580 onto
  NUISystem_CUIScreenUnitConverter.h's inline ConvertVector, and 0x00550A20 onto C3DAnimationInterpolator.h's two-state constructor.
- 0x005BBFD6's test is a self-contained host model (test debt).
- Kit r21 (0x0070E2A0) depends on this kit's table.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r20. Land before r21. Changes reloc_bindings.tsv (8 replace,
12 add). Independent of r22 to r25.
