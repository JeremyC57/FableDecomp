# HP8 item 1: header health (draft, kept current)

## Method
- **Sweep (`tools/alone.py`):** every `engine/*.h` (2,787 files) as a one-line TU. It defines the header's base opt-in when the header
  states one (`#ifndef X` + `#error ... before including it`), then includes the header.
  - Compiler: VC7.1 `cl /Zs` with the catalog defaults (`/O2 /Oy /W3` + `/D_USE_ANSI_CPP`). One cl process per TU, 60 s cap.
  - Wine cl hangs on a hit `#error` (GOTCHAS line 2), so a clang `-E` pre-pass runs first. A TU whose pre-pass errors is not given
    to cl and counts as `CONTRACT_OPTIN`.
- **Stated-contract pass (`ALONE_ITER=1`):** a header whose `#error` says "define X [and Y] first / before including it" gets X / Y
  added, up to 4 rounds. "Needs another opt-in" and "cannot be combined" errors are not followed.
- **HP7's probes (`tools/tucheck.py`):** gen_port's own 69 HEADER_ALONE_FAILS layout probes, compiled under clang (gen_port's gate)
  and VC7.1. Each probe is the declaration's branch opt-ins, prerequisite includes, the header, and `sizeof`.

## Before (HEAD, `work/inc_head` = the repo tree at start)
| Pass | Headers | PASS | FAIL |
|---|---:|---:|---:|
| base opt-in | 2,787 | 2,229 | 558 |
| + stated contract | 2,787 | 2,353 | 434 |
| HP7 probes, clang | 69 | 0 | 69 |
| HP7 probes, VC7.1 | 69 | 0 | 69 |

Failure reasons, first error (base pass; the stated-contract pass in brackets):
| Reason | Base | After contract |
|---|---:|---:|
| CONTRACT_OPTIN (the header's own `#error`) | 221 | 11 |
| UNDECLARED_TYPE (a type the header neither declares nor includes) | 239 | 300 |
| STATIC_ASSERT (a size / offset assert fails alone) | 58 | 80 |
| C2226 (`unexpected type`: the class name is a macro / typedef clash) | 31 | 32 |
| REDEFINITION | 3 | 3 |
| other | 6 | 8 |

clang and VC7.1 agree on every one of HP7's 69 probes. Grouped by root cause:
- 35 are static asserts;
- 10 are the C3DMeshFile*Chunk `CChunkedFileSaver` family;
- the rest are missing types or members of a branch.

## After (`work/inc_new`: 43 headers edited add-only)
| Pass | Headers | PASS | FAIL |
|---|---:|---:|---:|
| base opt-in | 2,787 | 2,237 | 550 |
| HP7 probes, clang (as compiled by HP7, stale prerequisite includes) | 69 | 38 | 31 |
| HP7 probes, clang (bare: branch macros + header + sizeof) | 69 | 41 | 28 |
| gen_port's own probe (rerun over the 69 rows) | 69 | 50 | 19 |

- **Base sweep.** 8 headers flip FAIL -> PASS (the chunk headers, CScriptDefinitionManager, CTCEmoteIcon) and none flip back.
  The sweep barely moves because most blocks are gated on the branch macros that HP7's probes define.
- **gen_port, past its probe:** 26 OK, 18 ROW_CLANG_FAIL, 6 FIELD_NO_EXACT_MAP. After every gate, **18 rows are ready**
  (`UNITS/haf_port`).
- **Not yet checked:** the probes have not been compiled under VC7.1 on the new tree. The 18 unit rows are VC7.1-graded.

## Ranking: failing headers by rows blocked (HP7 HEADER_ALONE_FAILS rows + DEBT_BY_CLASS / HP7 DEBT lines of the class)
| Header | HAF rows | debt lines | gen_port OK after | ready |
|---|---:|---:|---:|---:|
| engine/CPlayerGui.h | 1 | 16 | 0 | 0 |
| engine/CScriptGameResourceObjectScriptedThingBase.h | 4 | 8 | 0 | 0 |
| engine/C3DAnimFileSequenceChunk.h | 3 | 6 | 3 | 1 |
| engine/CTCInventoryAbilities.h | 3 | 6 | 2 | 0 |
| engine/C3DMeshFileBoneChunk.h | 2 | 4 | 1 | 1 |
| engine/C3DMeshFileMapChunk.h | 2 | 4 | 1 | 1 |
| engine/CAnimComponentSetCreatureMode.h | 2 | 4 | 1 | 1 |
| engine/CTCCreatureGroupBoastingCrowd.h | 2 | 4 | 0 | 0 |
| engine/CTCPhysicalShieldSpell.h | 2 | 4 | 0 | 0 |
| engine/CTCTurncoat.h | 2 | 4 | 0 | 0 |
| engine/CThingCreatureBase.h | 2 | 4 | 1 | 1 |
| engine/C3DAnimFileObjectChunk.h | 1 | 2 | 1 | 1 |
| engine/C3DAnimation2.h | 1 | 2 | 1 | 1 |
| engine/C3DAnimationInfo.h | 1 | 2 | 1 | 1 |
| engine/C3DMeshFileConvexVolumeChunk.h | 1 | 2 | 1 | 1 |
| engine/C3DMeshFileDummyObjectChunk.h | 1 | 2 | 0 | 0 |
| engine/C3DMeshFileEngineMaterialChunk.h | 1 | 2 | 0 | 0 |
| engine/C3DMeshFileMaterialChunk.h | 1 | 2 | 0 | 0 |
| engine/C3DMeshFileUniqueVerticesChunk.h | 1 | 2 | 1 | 1 |
| engine/C3DMeshFileXAnimatedPrimitiveBlockChunk.h | 1 | 2 | 1 | 1 |
| engine/CAIStateGroup_GazeAtHome.h | 1 | 2 | 0 | 0 |
| engine/CAIStateGroup_LightHomeCandle.h | 1 | 2 | 0 | 0 |
| engine/CAIStateGroup_LightWorkCandle.h | 1 | 2 | 0 | 0 |
| engine/CAIStateGroup_MinionWander.h | 1 | 2 | 0 | 0 |
| engine/CAnimComponentCombatRecoil.h | 1 | 2 | 0 | 0 |
| engine/CAnimComponentDelayTime.h | 1 | 2 | 0 | 0 |
| engine/CAnimComponentFollowingOnAnim.h | 1 | 2 | 0 | 0 |
| engine/CAnimComponentFollowingOnAnimFilter.h | 1 | 2 | 0 | 0 |
| engine/CAnimComponentTransitionInTime.h | 1 | 2 | 0 | 0 |
| engine/CCoinGameObstacleDef.h | 1 | 2 | 1 | 0 |

The remaining 19 HEADER_ALONE_FAILS need includer-supplied models, not a contract macro (DEBT.tsv): CScriptGameResourceObjectScriptedThingBase (4,
the includer's CCountedPointer<T>), CIntelligentPointer static_cast (2, CThing complete), CMouse (std::list model), CDisplayManager (HWND /
D3D types), CPlayerGui (EEngine2DLayer, defined in 3 headers), CTCTurncoat / CAIStateGroup_MinionWander / CEngineCamera asserts, CTCLightningOrb,
CEnginePrimitiveHandle, CRenderManagerCore, CNavNavigableLeafNode, CEngineInternalPrimitiveMeshBase.
