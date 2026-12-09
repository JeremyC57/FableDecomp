# run sndsys (agent NFB17, 2026-12-09): ~CSoundEventManager is not virtual (R-NFB17-1, accepted); F-NFB16-8 0x00C09380 binder port

13 rows, all ACCEPT. One table line is respelt and one header gets an add-only opt-in.

## Ruling basis (evidence/RETAIL.txt, vc71_nonvirtual_delete_probe.*)
- Vtable 0x012B2748 has 37 slots and no deleting-destructor slot.
- Retail calls 0x00C13470 from exactly two sites:
  - 0x00C09418, in ~CSoundSystem: a direct call, then operator delete;
  - 0x00C09813, inside the unreferenced 30-byte ??_G 0x00C09810.
- VC7.1 reproduces both for a delete through a non-virtual destructor.

## Rows
| row | self old -> new | change |
|---|---|---|
| 0x00C13470 | ??1CSoundEventManager@@UAE@XZ -> ??1CSoundEventManager@@QAE@XZ | Local model: `virtual ~CSoundEventManager()` becomes the non-virtual dtor plus slot 0 `virtual void AddToWorld(void*)` (the header's spelling), so the vptr store stays. Body and funclet block are byte-identical to HEAD (objdump diff: only compiler label numbers). The object no longer emits ??_G...UAEPAXI@Z. |
| 0x0121180A / 0x01211815 / 0x01211823 | UAE -> QAE (SELF_SYMBOLS) | The funclets of 0x00C13470 (one name). Each source only #includes the parent; the comment now names the parent correctly (was C3DMesh2). |
| 0x00C11D00 | ??0 unchanged | Same local-model change. The census found its vftable COMDAT was the only other UAE reference (through its emitted ??_G...UAE). The ??0 body and funclet block are unchanged (coffeq: only ??_7 / ??_G / .sxdata differ). |
| 0x0121162E / 39 / 47 / 52 / 5D / 68 | ??0 unchanged | The constructor's funclets. Source unchanged; regraded with the parent. |
| 0x00C09810 | ?CSoundEventManager_scalar_deleting_destructor@@YIPAXPAUCSoundEventManager@@HI@Z -> ??_GCSoundEventManager@@QAEPAXI@Z | The genuine pick-any ??_G: the header with the opt-in, plus the `Kill_<addr>` emitter form of 0x008413F0. 30 bytes EQ v retail (2 relocs). relabel: CSoundEventManager / `scalar deleting destructor'. |
| 0x00C09380 | ??1CSoundSystem@@UAE@XZ unchanged | F-NFB16-8 binder port. The +0x38 manager is libpk/CSoundEventManager.h with the opt-in (was a local `struct CSoundEventManager { char[4]; ~X(); }`). Object byte-identical to HEAD (coffeq EQUAL). It already called QAE and already emitted the QAE ??_G (census). |

The tests are unchanged (standalone behaviour models), so the run has no tests/ dir.

## Header (HEADERS/libpk/CSoundEventManager.h, add-only)
- Opt-in `FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR` declares the non-virtual `~CSoundEventManager();` (0x00C13470) in both branches: the default opaque branch and the STREAMED_PASS23 polymorphic branch. Declaration only.
- Users: 0x00C09380 and 0x00C09810 (default branch).
- ppid (HEADERS/logs/ppid.txt = evidence/PPID_includers.txt):
  - all 45 transitive includers (sources and tests) preprocess the same;
  - positive control: 2 DIFF (0x00C09380, 0x00C09810), 11 same.

## Census of the UAE spelling (evidence/CENSUS.txt)
- Scope: the 165 landed sources that name CSoundEventManager or transitively include libpk/CSoundEventManager.h, compiled with catalog flags; 0 CLFAIL.
- `??1CSoundEventManager@@UAE@XZ` / `??_G...UAEPAXI@Z` appear only in these objects:
  - 0x00C13470 and its 3 funclets;
  - 0x00C11D00 and its 6 funclets.
- 0x00C09380 references QAE and defines the QAE ??_G.
- The oracle tables hold the UAE spelling only in the reloc_bindings line and the 3 funclet self_symbols lines.
- After the run, no object in the after sandbox references a UAE spelling or the old stand-in (evidence/POST_SIM_after.txt).

## Tables
- TABLE_CHANGES:
  - delete `??1CSoundEventManager@@UAE@XZ 00c13470 00c09380`;
  - add `??1CSoundEventManager@@QAE@XZ 00c13470 00c09380`. Same target and same witness; the witness control reproduces.
  - These are the only reloc_bindings lines deleted or respelt.
- SELF_SYMBOLS: 0x0121180A / 0x01211815 / 0x01211823 -> QAE. 0x00C13470 and 0x00C09810 have no self_symbols line at HEAD; their `// Leaf:` carries the name.
- relabel: 00c09810.
- HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: none.

## Grades (evidence/GRADE_*.txt)
| grade | ns | st |
|---|---|---|
| HEAD | all 13 RELOCATION_MATCH PASS | funclets RELOCATION_MATCH; 0x00C13470 / 0x00C11D00 / 0x00C09810 / 0x00C09380 HEADER_POLICY |
| new | all 13 RELOCATION_MATCH PASS | as HEAD, except 0x00C09810 HEADER_POLICY -> RELOCATION_MATCH |
| after tables | all 13 RELOCATION_MATCH | same as new |

- Strict for 0x00C13470 / 0x00C11D00 / 0x00C09380 stays HEADER_POLICY, exactly as at HEAD: other local models remain (FLAGS F-NFB17-2). R-NFB11-3 applies to 0x00C09380.
- 0x00C09810 shows WARN STANDIN_LEAF on the catalog name; relabel.tsv fixes it.

## Gates
- **relsym**: 23 problems at HEAD, 21 new (RELSYM_HEAD.txt / RELSYM.txt).
  - Gone: 0x00C09380 `??1...QAE` UNDEF, 0x00C09810 `?CSoundEventManager_dtor@@YIX...`, and the 0x00C13470 / 0x00C11D00 `??_G...UAE`.
  - New: `?AddToWorld@CSoundEventManager@@UAEXPAX@Z` UNDEF in 0x00C13470 / 0x00C11D00, the slot-0 reference in the place of ??_G...UAE.
  - No slot binding exists at 0x00C10B30, so there is no slot conflict and no table add (FLAGS F-NFB17-1).
  - 0 vftables unbound at the retail address.
- **pk**:
  - 0x00C13470 drops 1 NOADDR (??_G UAE); 0x00C11D00 drops 1.
  - 0x00C09810 gains the NOADDR emitter helper `?Kill_00c09810@@YAXPAUCSoundEventManager@@@Z`.
  - The other rows are the same as HEAD apart from compiler `$L` labels. No new NEQ.
- **POST_SIM**: 0 holds.
  - Its leaf-line BAD on the 3 dtor funclets is an artefact of the new/ grade, which builds a funclet on the HEAD parent through its #include.
  - In the after sandbox the 3 funclets show `# leaf ??1CSoundEventManager@@QAE@XZ` (POST_SIM_after.txt).
- **witness** (evidence/witness, on the after sandbox):
  - 4 RELOCATION_MATCH + 9 SKIP_FUNCLET; 0 rows missing a pair; 0 add lines; 0 slot rows missing.
  - The 8 R499-2 other-spelling pairs are pre-existing binders of 0x00C09380 / 0x00C11D00 / 0x00C13470.
- **vtgate2**: BAD at HEAD and new alike, every one "retail vftable not found" (libpk has no RTTI).
- ppcheck: 13 same. purity: 13 genuine / genuine.
- **land_check**:
  - pre stops only at the claim stage (claim NFB17 still open).
  - The rest passes; the rows are named only by this agent's own claim.
- **SYMEQ** (evidence/SYMEQ.txt): the QAE ??_G is one hash (01de0d1249ee, 11 insns) in 0x00C09380 (HEAD / new / after) and 0x00C09810 (new / after), and equals retail 0x00C09810 (cmpsym EQ 30).

## Expected moves
- 00c09810: agree_unverified -> agree_std.
- 0x00C13470: no tracker move.
