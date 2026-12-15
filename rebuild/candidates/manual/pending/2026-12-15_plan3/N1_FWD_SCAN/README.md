# N1_FWD_SCAN: retail's unlisted 5-byte jmp bodies, and the forwarder-bucket placement checks for 0x0099A300 (findings, no kit)

PLAN3 N1 round 3. These are evidence tables for the forwarder buckets that the coordinator held, under the ruling in EXTRA_RULES
241ec75f52 ("A forwarder with its own retail body is a row"). Nothing here changes the tree.

## The image scan (`JMP_BODIES.tsv`, `tools/jmpscan.py` + `tools/refcount.py` + `tools/nbr.py`)
- **What the scan reads.** Every 16-byte-aligned `E9 rel32` in retail .text that is followed by int3 padding to the next 16 bytes is a
  5-byte body. The scan found **1,290** of them; **1,060** have no line in `rebuild/manifest/functions.tsv` (all of them inside manifest gaps).
- **References.** Over the whole image (E8 / E9 rel32 and any 4-byte pointer), **1,057 of the 1,060 are unreferenced**. Retail kept these
  bodies (/OPT:NOREF), as with the six `~CLevelScriptBase<T>` thunks. 3 are referenced by one pointer each (`calls jmps ptrs` columns).
- **Targets.** **773** jump to a landed self (`target_self` column). The largest groups:

  | target | bodies |
  |---|---|
  | `??1CCombatActionBase@@UAE@XZ` | 171 |
  | `?GetPItem@CBaseIntelligentPointer@@...` | 77 |
  | `??1CCharString@@QAE@XZ` | 59 |
  | the `SortTreeRecursively` stand-in | 54 |
  | `??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300) | 35 |
  | `??1CCreatureActionBase@@UAE@XZ` | 32 |
  | `??1CBaseClass@@UAE@XZ` | 17 |

- **Placement.** The `manifest_neighbours` column gives the manifest functions on each side. The typical placement is between a class's
  constructor and its `??_G` (for example 0x0069EEB0 / 0x0069EEC0 between CTCParamsBase::CTCParamsBase 0x0069EE90 and its `??_G`
  0x0069EED0). That is the out-of-line copy of an inline (virtual) destructor in the unit that constructs the class, the VC7.1 emission
  the o05 probe measured.
- **What it means for naming.** These bodies are the retail homes of names that landed callers now bind at the base destructor (the
  inlined chain). Each is a candidate new row under the derived destructor's PDB name.

## Forwarder buckets at 0x0099A300 (one FableWin placement check per destructor): candidates, not decided
All 35 bodies that jump to 0x0099A300 are byte-identical, so each name is an **order-only** identity case. Ego_r has no proc for ~CAFile,
~CTCParamsBase, ~CTCParamsPhysicsBase or ~CActionBase, so only FableWin's order speaks, and the identity rule needs both PDBs. The
"reading" column below is therefore a candidate for a ruling.

Open checks before any kit:
1. Is each destructor implicit? A bare `jmp` is the implicit-destructor shape (FOLD_NOTE's `~CLevelScriptBase<T>`); a user-written
   `virtual ~X() {}` keeps its vtable store, as 0x00993B10 does. Check the PDB's compiler-generated mark and run a two-class cc.py probe.
2. A copy census of the `??1` COMDATs.
3. A compile of the reconstructed unit, to see whether VC7.1 emits the copies at these positions (the second witness).
| name (binders at 0x0099A300) | FableWin | Ego_r | retail body | reading |
|---|---|---|---|---|
| `??1CAFile@@UAE@XZ` (8 rows: 0x00402510 0x00409730 0x0049DD50 0x004FBDE0 0x00506D40 0x006F92A0 0x009B08C0 0x00A3A410) | main.obj #63, 19 B, calls ~CBaseClassNonCopyable; between CDiskFileWin32's members (#60 ~CDiskFileWin32, #61-62 CAFile::IsIOFinished / GetAlignment, header inlines) | no proc | **0x00401620** `jmp 0x0099A300`, unreferenced, just before ~CDiskFileWin32 0x00401630 | candidate only. FableWin's order disagrees: #60 ~CDiskFileWin32 comes before #63 ~CAFile, but retail's jmp 0x00401620 comes before ~CDiskFileWin32 0x00401630 |
| `??1CTCParamsBase@@UAE@XZ` / `??1CTCParamsPhysicsBase@@UAE@XZ` (4 rows: 0x0083B7F0 0x0083BBF0 0x0083C5D0 0x0083DBE0, plus 0x006AC910 and 0x006E11F0 through stand-ins) | tcd_particle_emitter.obj #13 CTCParamsBase ctor / #14 ~CTCParamsBase / #15 ~CTCParamsPhysicsBase / #16 ??_G CTCParamsBase, 19 B each (PhysicsBase calls ~CTCParamsBase) | no proc | **0x0069EEB0** and **0x0069EEC0**, two `jmp 0x0099A300`, unreferenced, between CTCParamsBase::CTCParamsBase 0x0069EE90 and its ??_G 0x0069EED0 (FableWin order) | the cleanest candidate: retail ctor / jmp / jmp / ??_G = FableWin procs 13-16 (FableWin only; Ego_r has no proc) |
| `??1CActionBase@CTCScriptedControl@@UAE@XZ` (3 rows: 0x00719120 0x0071A430 0x00905440) | tc_scripted_control.obj #46 (after #43 OnAdd, #44 OnCleanup, #45 ??_G), 19 B | no proc | **0x00712030** `jmp 0x0099A300`, unreferenced, after OnCleanup 0x00712000 and two one-byte getters | candidate (FableWin order only) |
| `??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ` (0x00719120) | tc_scripted_control.obj #144, 19 B | no proc | not placed: 0x007120A0 is another unreferenced `jmp 0x0099A300` in the same run, but its neighbours (0x00712080 a static reset, 0x007120B0 / C0 `jmp 0x00693EF0`) do not tie it to #144 | **held**: the two sources do not agree on a position |
| 0x00995DF0 `??1CBaseClassNonCopyable@@QAE@XZ` (letters only) | ~CCompressedMemoryDataInputStream lib_data_stream.obj #101 -> ~CDataInputStream (tc_in_game_menu.obj #80, header inline) -> ~CDataStream (lib_data_stream.obj #3) | ~CDataStream lib_data_stream.obj #2, out of line (11 B) | ~CDataStream is **0x00993B10** (landed; `mov [ecx],0x0129A69C ; jmp 0x0099A300`) | ~CDataStream is a .cpp definition in the same unit as 0x00995DF0, inlined there (as N1_IDD). 0x00993B10 is already a landed strong `??1CDataStream@@UAE@XZ` (binder 0x009FF590), so a second definition would be an LNK2005: one of the two rows must become the thin row of the other's unit, and that needs deciding first. The call is then spelt MAE |

## Scan limits
The scan sees only 16-byte-aligned bodies padded with 11 int3 bytes. It misses jmp bodies in packed, unaligned regions (the
0x0041C965-style runs).

## Not done here
- The kits for these buckets.
- The other ~1,000 unlisted bodies: a new family outside the N1 work order. The coordinator rules on it; at most the CTCParamsBase pair is a pilot.
