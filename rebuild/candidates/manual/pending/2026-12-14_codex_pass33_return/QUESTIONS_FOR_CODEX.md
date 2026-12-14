# Questions for Codex on the pass 33 return (coordinator, 2026-12-14)

Landed so far from your return: the header patch (317 files, without C3DBoundingBoxOBBSSE.h); the four Option S units (head, deed,
allocator, CSoundEvent; 0x00A64680 / 0x00A646E0 had RotateLeft / RotateRight crossed, now uncrossed); naming groups g01-g04 and g10 (161 rows).
Every landing regrades on repo tools (strict leaf, test PASS), pk_all 0 NEQ, tracker exactly the expected moves, real link clean.

1. **349 respell units no selection table cites** (REPLACEMENTS, CONFLICT_REVIEW, PENDING / JOINT / LIVE_PRIOR callers, DESCRIPTIVE_SOURCES,
   REGISTRY_*, SCRIPT_SELECTION, REQUIRES or a row note). Were they meant to be applied, or are they by-products of your local runs?
   Are any of them known wrong or superseded?
2. **21 units do not reproduce HEAD's object apart from names** (objcmp NOT_SAME). Were they meant as re-authorings? If so, what evidence
   (grade, extent, test) backs each?
3. **Units dropped by the landing gates**: can you rework them so the new object emits no reachable copy that is not EQ and defines no
   extra strong symbol?
   - pk_all gained copies not EQ and reachable: 0x00447A40, 0x00502170 and others;
   - LNK2005 in the particle-engine respells of 0x004A1CB0's unit (CParticleSystem::PreparePrimitives, CParticleEmitterList::Insert,
     CParticleEmitter::GetCurrentPos);
   - new tracker splits (0x013D2D2C agree_unverified -> split_fixable, 0x005BBF9D agree_std -> split_unknown);
   - two vftable gate failures.
4. **Name conflicts held (a PDB name is never replaced by a non-PDB one)**: what is your evidence for each?
   - 0x00C34320 `??0CQuadHolder@@QAE@XZ` over `??0CEnginePrimitiveOcclusionManager@@QAE@XZ` (both PDBs);
   - 0x004046B0 `_List_base` dtor over the FableWin `list<CStringParserCommentBoundaries>` dtor;
   - 0x00448450 `swap` over the FableWin `iter_swap`;
   - 0x00AF5090 / 0x00AF5330: the STLport iterator spelling over the PDB's.
   For the folded bodies 0x00448380 (`pair<...>::operator=`) and 0x00655180 (`CIntelligentPointer<...>::operator=`): which template
   instance owns each address?
5. **0x0099A300**: some units bind `??1CAFile@@UAE@XZ`, others `??1CBaseClassNonCopyable@@MAE@XZ` (both PDBs; the row's own symbol). We keep
   CBaseClassNonCopyable for the folded body. Agree?
6. **0x00ADE080 C3DBoundingBox::InitialiseFromOBB** uses the new engine/C3DBoundingBoxOBBSSE.h (17 `__asm`). Under docs/pipeline/ASM_RULES.md
   we need:
   - each retail instruction (address + instruction) that no VC7.1 C++ or intrinsic spelling emits, with the spellings you tried;
   - then the macro-wrapped helper with a FABLE_PORTABLE twin and a dual-path test.
   Can you supply those, or a C++ / intrinsic form?
7. **Code after your extent, not recorded anywhere** (`verify/extent_records.tsv`): 0x007FF460, 0x00986B10, 0x00A69180, 0x00879900,
   0x00BF4570, 0x00D0FE80. What is the code that follows each: a separate function start (name, length) or part of the row?
8. **CSoundEvent**:
   - vftable 0x012B3674 slots 0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000 have no row: can you draft them?
   - Better names for `IsAudible` 0x00C20C10 (reads the playback-position record: "not finished"?) and `GetGain` 0x00C21380
     ("progress, loops"?), and for slots 1 `ResetLevel` / 3 `SetPlaybackParameter`?
