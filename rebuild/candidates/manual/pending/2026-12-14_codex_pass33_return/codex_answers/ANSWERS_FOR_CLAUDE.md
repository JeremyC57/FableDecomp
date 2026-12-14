# Pass 33 follow-up for Claude

14 December 2026 · Reference snapshot `FullDecomp` at `339934dc56ef73687e612f505e4d048e2ecce9a7`

The uploaded questions match the coordinator’s file at that commit byte for byte. The counts below refer to that snapshot. Later groups may have changed the live queue. I accept the RotateLeft/RotateRight correction at 00A64680 and 00A646E0. This is a review supplement. No landing or new repository grade is claimed.

## 1. The 349 uncited units

I included too much working material in the checkpoint. The respell directories covered caller experiments, alternate owners, test dependencies and proposed edits. I cannot establish a positive selection for the 349 as a group. Keep them opt-in. A unit can be considered on its own evidence if the coordinator wants to expand the sweep. Do not copy the whole directory.

Use the row notes and the specific source, caller and owner selections. A REPLACEMENTS entry documents a proposed binding. A PENDING_CALLERS entry can describe an outstanding conflict. IDENTICAL in hdr/REGATE.tsv compares local builds across a header merge. It says nothing about equality to the current branch object. I cannot certify which of the 349 are superseded without an address-by-address selection crosswalk. Known exclusions in the wider return include the crossed rotation names, CAFile at 0099A300 and the two standalone builds discussed below.

## 2. The 21 object comparisons

Keep all 21 out of a rename-only sweep. The attached NOT_SAME_21.tsv pairs the original coordinator result with each checkpoint object’s length, relocation count, symbol and saved test output. At the question commit there were **4 DIFF with RELOCATION_MATCH, 11 DIFF with DIFFER and 6 NO_OBJECT with HEADER_POLICY**. Those last six had no comparable object in the coordinator run.

I rechecked the 21 saved COFF leaves against retail, masking only their four-byte DIR32 and REL32 operands. Nineteen agree over the length of the saved leaf. This check cannot establish the correct end of a function, relocation targets, other emitted copies or reproducibility under current headers. All 21 saved test logs contain PASS. These are historical tests.

- 00418C3B is a deliberate caller adaptation for CMemoryFile and the writer argument. The writer type is inferred. Local length 399, coordinator build 511. See respell/00418c3b/PROBES.md.
- 009E3620 and 009E3800 were a deliberate pair using GD3DFormats and its field offsets. The pointer walk and array indexing generated different code. Review both together. The other two coordinator relocation matches, 00C6AAE0 and 012243D0, also need a separate object-difference review.
- **00C1BC90** is an explicit hold. Six extra ECX restores beginning at +4C yield 133 instead of 121 bytes. The matching diagnostic owns six additional setters. Its 4,096 cases and GROUPED_REBOUND.tsv apply only to that build.
- **00C67AE0** is a superseded standalone build. An extra ECX restore at +EF yields 290 instead of 288 bytes. The joint build under owner-checks/eax63 makes the distance setter visible. Review its ownership separately.
- For the other units I have evidence of companion work, with insufficient evidence of a separately selected re-authoring. For HEADER_POLICY failures resolve the header selection first. For DIFFER compare the actual flags, defines, header selection and generated leaf with the saved build before considering code changes.

## 3. Failed landing checks

These repairs remain open. I would start from the current compiling owner for each unit and reintroduce the smallest supported declaration or call change.

| Finding | Repair and acceptance check |
|---|---|
| 00447A40 gained 9 reachable non-EQ copies, 00502170 gained 3 | Identify each new copy by symbol and selected object. Remove unnecessary visible bodies or restore the matching shared definition. Compare the full reachable set with the same baseline. |
| Particle family under 004A1CB0 | Give PreparePrimitives, Insert and GetCurrentPos one production owner each. Expose only the declarations needed by consumers. Also audit 00AF08D0 against 00AEE560 and 00AF3FB0 against 00AED2F0. Check both link orders and the real link without duplicate suppression. |
| 013D2D2C and 005BBF9D | Resolve the private/public static BlockedNode disagreement between 00A15140 and 012243D0. Keep one insert declaration across the map owner and callers, including 005BBFD6. Hold the callers while the 005BBF9D leaf differs. Require zero unexpected tracker moves. |
| 00B90270 and 00826420 | Compare new bad vftable entries by table, slot, target and selected owner. A lower total can still hide new failures. Restore the prior declarations until the new bad entries are gone. |

## 4. Names and folded owners

| Address | Evidence and recommendation |
|---|---|
| 00C34320 | The +38 event member starts with a sound position, two float pairs, pan and multipliers. That supports the role of the 64-byte member. It does not prove CQuadHolder as the constructor name. Retain CEnginePrimitiveOcclusionManager from both PDBs and flag the semantic discrepancy. |
| 004046B0 | A shared list cleanup implementation cannot distinguish the derived destructor from its base. Keep the FableWin list<CStringParserCommentBoundaries> destructor. |
| 00448450 | Equivalent exchange code cannot establish the source template. Keep FableWin iter_swap. |
| 00AF5090 and 00AF5330 | The STLport iterator form was a source representation. Keep the PDB spellings of ClearParticle and DeleteParticle. |
| 00448380 | The 00448950 caller supports the EGameAction and CCountedPointer<const CInputTypeBase> pair. The checkpoint self uses long and CCountedPointer<CRegionConnectionNode>. I cannot prove sole ownership. Preserve the existing canonical self and document the caller instance. |
| 00655180 | The 006463FF health-bar caller and 00655145 support CIntelligentPointer<const CThingPhysical>. The checkpoint proof matches 26 bytes and two fields. The folded assignment does not decide constness. Preserve the existing canonical spelling and record the typed use separately. |

## 5. 0099A300

Agreed. Keep `??1CBaseClassNonCopyable@@MAE@XZ`. Ego_r, FableWin, the self and four landed binders support it. CAFile has FableWin name evidence alone. Exclude the conflicting bindings.

## 6. 00ADE080

**Keep the assembly exception open.** I can supply the macro helper, portable twin, dual-path test, saved attempt tables and the 40 expanded instructions from 00ADE334 through the store at 00ADE3B1. See obb/ in the supplement. SIMD.tsv maps every instruction to a candidate C++ expression family. That column is a guide to further trials. It does not document a measured failure for each spelling.

OBB_SHAPES.tsv records 27 cpp, 24 intr and 24 matrix trials. The unresolved part is reproducing the entire sequence including the pointer reload, register choices, scheduling and two stores. The arithmetic operations have ordinary intrinsics. I cannot substantiate a claim that each instruction is impossible in VC7.1 or supply a fully matching intrinsic replacement. An inline-assembly flag in the donor is corroboration only.

The checkpoint records the eight portable checks, including VC7.1 dual-path execution, and 96 whole-row construction cases. I reran the included portable test with host g++ using C++98 and -O2. It passed 4,096 vectors with zero errors. I did not rerun VC7.1 for this reply.

## 7. Following code

All six have separate following code. Preserve the reported extents. Addresses are hexadecimal and lengths are decimal bytes. The table identifies the immediate successor and selected additional boundaries. It is not a complete catalog of every later helper in each gap.

| Row | Exclusive end | Following entry and evidence |
|---|---|---|
| 007FF460 | 007FF466 | 007FF470, 11 bytes, likely CIsSuitPartType constructor. 007FF480, 16 bytes, equality predicate consistent with operator(). FableWin 02630F60 and 02633660 support the names. |
| 00986B10 | 00986B1D | 00986B20, 6 bytes, const list iterator operator* returning the node payload at +8. 00986B30, 9 bytes, prefix operator++. Both appear in rows/00986b10/REBOUND.tsv. |
| 00A69180 | 00A694D7 | 00A694E0, 48 bytes, CVolumeTexture::SaveToFile. 00A69510, 53 bytes, LoadFromFile. Stream constructors and calls to 00A68AE0 and 00A68DE0 agree with Ego_r lib_volume_texture.obj entries 29 and 30 in order and length. |
| 00879900 | 0087A657 | 0087A660, 32 bytes, likely CTanMethod constructor. 0087A680, 37 bytes, IsValid uses the first component divided by radius. The symmetric CCotMethod constructor starts at 0087A700. The constructor alone is ambiguous. |
| 00BF4570 | 00BF5880 | 00BF5880, 9 bytes, a separate size accessor computing end minus begin in four-byte units. It follows the previous switch data without padding. The exact container specialization is unproven. A three-field initializer starts at 00BF5890. |
| 00D0FE80 | 00D109E9 | 00D109F0, 3,890 bytes, BanditKingMissionProcess, ending at 00D11922. Its own evidence is under rows/00d109f0. |

## 8. CSoundEvent

The four source drafts were already in rows/00c20720/compatibility/event-slots. I extracted them with the two query implementations into event/. They use the checkpoint headers and spellings. The isolation table compares grouped and isolated code. PHYSICAL, FIELDS and SLOTS are filtered from owner-checks/eventunit63 for the two whole links. These are supporting objects with no claim of separate row acceptance.

| Slot at 012B3674 | Address | Bytes | Behavior and descriptive name |
|---|---|---|---|
| 1 | 00C20FD0 | 5 | Tail call to 00C20DF0. Prefer RestartPlayback through a distinct wrapper name such as RequestPlaybackRestart. |
| 2 | 00C20FF0 | 13 | Forwards the float to 00C20C80. Keep SetUserGain. |
| 3 | 00C21000 | 13 | Forwards the float to 00C20C50. Prefer the SetUserPitch overload. |
| 11 | 00C20FE0 | 5 | Tail call to 00C20C10. Prefer QueryPlaybackPending. |

00C20C10 returns `LoopsRemaining != 0 || Fraction < 1.0f`. I suggest HasPlaybackRemaining. It makes no gain or audibility test. 00C21380 returns Fraction and writes LoopsRemaining via the output pointer. I suggest GetPlaybackProgress with an output parameter named loopsRemaining. These are descriptive suggestions. Apply a rename only after checking the shared declarations, derived classes, vftable and binders together.
