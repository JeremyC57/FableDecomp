# run ares (agent NFB21, 2026-12-09): the CAudioResources respells of unit sndown (R-NFB20-2 (b), F-NFB20-1; sub-run 1 of 2)

9 rows, all ACCEPT.
- Non-strict: all RELOCATION_MATCH + test PASS.
- Strict: 0x00C1C230 / 0x00C1BED0 go LEAF_MISMATCH -> RELOCATION_MATCH PASS; 0x00C135B0 loses its STANDIN_LEAF warning. 0x00C13470 stays
  HEADER_POLICY, exactly as at HEAD (local CSoundEventManager / CSoundEventSet; sub-run 2 `sndown` fixes it). The funclets stay RELOCATION_MATCH.
- Base: wt_BEH69 at 5318520e78. Every file the run reads (the 9 sources, the 4 libpk headers, reloc_bindings / descriptive_names) is identical
  in the main checkout. Main's self_symbols.tsv differs as a file, but not on any line naming the closure.
- Lands alone. Run `sndown` stacks on it.

## Names
| address | old | new | basis |
|---|---|---|---|
| 0x00C1C230 | ??1CTripleResource_00c1c230@@QAE@XZ | ??1CAudioResources@@QAE@XZ | Its vptr store is 0x012B3290, the vtable the landed ctor 0x00C1C700 `??0CAudioResources@@QAE@PAX0@Z` stores. ~CSoundEventManager 0x00C13470 calls it on the +0x7BC resources (0x00C11D00 builds them with that ctor) right before operator delete. Not virtual: 0x012B3290 has one slot. `style` line (libpk class, as 0x00C1C700). |
| 0x00C135B0 | ?VecDel@T@@QAEPAXI@Z | ??_GCAudioResources@@QAEPAXI@Z | Unreferenced (evidence/XREFS.txt); its one callee is 0x00C1C230. It is the pick-any ??_G that `delete` of a non-virtual-dtor class emits (0x00C09810 precedent, same forcing-function row form). `style` line. |
| 0x00C1BED0 | ?Add@CTarget_00c10b30@@QAEXPAX@Z | ?SetHeadroomBits@CAudioResources@@QAEXI@Z | Its only caller is CSoundEventManager::SetHeadroomBits 0x00C10B30 (LHA::CEngine slot 0, R-NFB20-1), which passes the bits to it on its +0x7BC CAudioResources. `this` is dead; under the lock 0x0143BAFC it forwards the bits to 0x00C336F0. Named by position in the headroom chain (F-NFB20-1); `style` line. |

The callee 0x00C336F0 keeps its landed spelling `?AudioSystem_SetListenerTarget@@YGXPAX@Z` (a pointer parameter). The bits pass through a
`reinterpret_cast<void*>`, with the same bytes. Its name is suspect (FLAGS F-NFB21-3).

## Rows
| row | change |
|---|---|
| 0x00C1C230 | On libpk/CAudioResources.h (opt-in FABLE_RETAIL_CAUDIORESOURCES_DTOR); the members are the header's m_pBuffer +10 / m_pVoice +0C / m_pStream +08. It was a local class. Release callees unchanged. |
| 0x00C135B0 | `delete` through the header class in a forcing function (the 0x00C09810 form); was a `T::VecDel` stand-in. |
| 0x00C1BED0 | On the header (opt-in FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS); was a local class. |
| 0x00C10B30 | Binder port: `Resources->SetHeadroomBits(bits)` (was a CTarget_00c10b30 view of the +0x7BC pointer). Self unchanged. |
| 0x00C13470 | Binder port: the +0x7BC part is the header's CAudioResources (was the local CTripleResource_00c1c230); its `delete` now emits ??_GCAudioResources. |
| 0x01211452, 0x0121180A / 15 / 23 | Funclets, sources unchanged (each includes its parent), regraded. |

Tests: all unchanged (standalone fixtures). passchk: every HEAD test prints its catalog PassPattern.

## Header (HEADERS/libpk/CAudioResources.h = $W's + 12 lines, add-only)
- FABLE_RETAIL_CAUDIORESOURCES_DTOR: `~CAudioResources();` (0x00C1C230), declaration only.
- FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS: `void SetHeadroomBits(unsigned int bits);` (0x00C1BED0), declaration only.
- ppid (HEADERS/logs/ppid.txt): all 22 transitive includers preprocess the same. Positive control: 5 rows DIFF, the 4 funclets same. No landed
  file defines either macro.
- hdrcheck2 (evidence/HDRCHECK2.txt): default=same; each new macro DIFF only. The size assert was already pinned (FABLE_STATIC_ASSERT_AT(27)).

## Cut (closed under one name, R-NFB4-2)
- **Retail references** (evidence/XREFS.txt):
  - 0x00C1C230 <- 0x00C134F5 (0x00C13470), 0x00C135B3 (0x00C135B0);
  - 0x00C1BED0 <- 0x00C10B6C (0x00C10B30);
  - 0x00C135B0: none.
  All referencing rows are in the run.
- **reloc_bindings lines naming the three targets or witnessed by them:** every one is either in TABLE_CHANGES or kept and reproduced (the
  witness control is 10 of 10).
  - Kept: the three release callees of 0x00C1C230, and 0x00C1BED0's `?AudioSystem_SetListenerTarget@@YGXPAX@Z 00c336f0`.
  - The vtable 0x012B3290: the row-local `??_7CTripleResource_00c1c230@@6B@` line is deleted. `??_7CAudioResources@@6B@ 012b3290 00c1c700` already
    exists, so there is no add.
- **UNMATCHED_ROWS / T3_PORT_QUEUE:** no line names any of the 9 rows or the three targets.

## Tables
- **SELF_SYMBOLS:** 3 (replace): 00c1c230, 00c135b0, 00c1bed0.
- **TABLE_CHANGES:** 3 delete + 2 add.
  - delete `??_7CTripleResource_00c1c230@@6B@ 012b3290 00c1c230`
  - delete `??1CTripleResource_00c1c230@@QAE@XZ 00c1c230 00c13470`
  - delete `?Add@CTarget_00c10b30@@QAEXPAX@Z 00c1bed0 00c10b30`
  - add `??1CAudioResources@@QAE@XZ 00c1c230 00c13470` (derive; 0x00C135B0 also calls it: one line per (symbol, target))
  - add `?SetHeadroomBits@CAudioResources@@QAEXI@Z 00c1bed0 00c10b30` (derive)
  - No added pair exists at HEAD.
- **Other tables:** HAND_TABLE_CHANGES none. relabel 3. DESCRIPTIVE_NAMES 3 (`style`, ADDED: no line for these addresses at HEAD).
  CATALOG_CHANGES / T3_PULL none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt. After = the rows at their landed paths + the after tables: 9/9 RELOCATION_MATCH PASS
  non-strict; strict 8/9 + 0x00C13470 HEADER_POLICY (as at HEAD).
- **relsym:** 6 problems at HEAD, 5 now (RELSYM_HEAD.txt / RELSYM.txt).
  - Gone: `?Dtor_00c1c230@T@@QAEXXZ`.
  - `?v00@CTripleResource_00c1c230@@UAEXXZ` became `?Tick@CAudioResources@@UAEXXZ`: the vtable slot 0x00C1C110, whose landed self is the
    made-up `?Shutdown@CAIStateGroup_JackOfBladesBase_00c1c110@@QAEXXZ`. The ctor 0x00C1C700 already emits the same UNDEF (FLAGS F-NFB21-2).
  - 0 vftables are unbound at the retail address.
- **pk** (PK_MAIN_RUN.txt, against main's tables + this run's selves and adds): no NEQ anywhere.
  - The gained `??_GCAudioResources@@QAEPAXI@Z` in 0x00C13470 is EQ at 00c135b0. The rest is the same NOADDR set as HEAD.
  - 0x00C135B0 gains its forcing function `?Kill_00c135b0@@YAXPAUCAudioResources@@@Z` (NOADDR, as 0x00C09810's).
  - 0x00C10B30 / 0x00C13470 gain only renamed `$L` labels.
- **symeq** (SYMEQ.txt): `??_GCAudioResources@@QAEPAXI@Z` v retail 0x00C135B0 EQ (30 bytes, 2 relocs masked), in both objects. The two
  copies are objdump-identical.
- **Witness** (on the after sandbox): control 10 of 10 table lines reproduced; derive 0 missing pairs, 0 slot pairs.
- **Tracker** (TRACKER_MOVES.txt), exactly EXPECTED_MOVES.tsv:
  - 00c1c230 / 00c135b0 / 00c1bed0: standin -> agree_descriptive;
  - 012b3290: split_unknown -> agree_std.
- **purity:** 9 genuine / genuine. **passchk:** 9 unchanged tests.
- **land_check:**
  - pre stops only at the claim stage (claim NFB21 open).
  - lcrest PASS: holds, results, stale (orig == HEAD, head payload fresh).
- **Unchanged other-spelling pairs** (outside the run): 0x00C13470 -> 0x00C25C20 `??1CPartA_00c13470` (CTimerHost) and -> 0x00C25E90
  `??1CMember7D8_00c13470` (~CFader: run sndown); 0x00C1C230 -> 0x00C334F0 `?ReleaseC_00c334f0`.
