# Landing DEF12 (2026-12-06): CThingBaseDef's ctor (tbd) and the ParentDefClassBase `??_G` with the `??1` debt (pdcbG)

| record | rows | kind |
|---|---|---|
| `..._def12_tbd` | 0x006772D0 `??0CThingBaseDef@@QAE@XZ` onto engine/CThingBaseDef.h + new add-only opt-ins CThingComponentSet.h `FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES`, CSmallVector.h `FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE` | port |
| this (pdcbG) | 0x004303F0 `??_GCParentDefClassBase@@UAEPAXI@Z` (thin row of 0x00430370), 0x00430430 `??0CControlsDef@@QAE@XZ`, 0x00431DF0 `??0CFrontEndDef@@QAE@XZ` (+ CFrontEndDef.h `FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL`) | thin row + 2 ports |

Coordinator checks: the three header bases unchanged since the agent's worktree (f1e75861cb); every overlay change sits inside new
`#ifdef`s that nothing in the repo defines (CThingComponentSet.h's two pre-existing asserts become `FABLE_STATIC_ASSERT_AT` with their
old line numbers, so their typedef names stay the same); DEF12's transitive includer proofs 1,440 + 3 + 8 rows, 0 differ. land_check pre PASS
x2 (pdcbG after closing T3 `route4-identity 0x004303F0` by hand: its own row, the only line naming it; saved as T3_CLOSED.tsv). Land 4, 0
held; TABLE_CHANGES deletes 2 (0x009FC550's made-up second name, 0x01230BA0's made-up `PTR__` line); relabel 0x004303F0. Tracker over the
round exactly the 2 expected moves (0x004303F0 rtti_identified -> agree_pdb, 0x009FC550 split_fixable -> agree_pdb; agree_pdb 33,460).
pk: tbd PASS (one NOADDR note); pdcbG see ruling 2; witness OK on both. Slot lines applied: `?GetSizeofClass@CControlsDef@@UAEKXZ` 0x00430470,
`?Copy@CControlsDef@@...` 0x00431E70, `?Transfer@CControlsDef@@...` 0x004330F0. Skipped: the `??_E` lines (weak alias of `??_G`); their
conflicts name two made-up `??_G` stand-ins, queued as `PRIORITY def14` (0x00430480 CControlsDef, 0x00677360 CThingBaseDef).

## Rulings on RULINGS_NEEDED.tsv
1. **0x0067C4D0 (blur) stays held.** Attempt A references an undefined, unbound non-PDB `resize` spelling; the landed owner 0x0067C520
   carrying the same reference is existing debt, not a licence (ruling 9 / the relocation-symbol check). Port the owner TU so both come
   out retail-shaped (attempt B's resize), and settle the two pick-any NEQ attempt B gains in that same unit. NAME_FIXES line 0x0067CDD0
   (std `vector::resize` spelling) goes with that unit once proven.
2. **0x00431DF0's `??_GCCharString` lines are accepted.** pk reads EQ_AMBIG with an equal-length (30-byte) EQ match at nine retail
   addresses (R-WFB1-AMBIG = EQ); the two NEQ lines are 28-byte copies at other addresses. DEF12 also showed the copy identical (symeq)
   to the one the landed Alloc 0x00433080 emits. pk's REPORT_post_pk.md lists the 11 lines.
3. **Yes, pdcbG lands while 0x0067C4D0 and 0x00679560 keep their 1-instruction `??1CParentDefClassBase` copies.** The name is already
   bound at 0x00430300; this unit removes two of the four NEQ copies and adds none. The other two stay on `PRIORITY def13` with blur / orm.
4. **R1 form (0x00430430 / 0x00431DF0): landed as handed back** (declared ctors, byte-identical). Owner R1: follow the PDBs. The next DEF
   agent checks both PDBs' compiler-generated flag for `??0CControlsDef` / `??0CFrontEndDef`; where both mark them implicit, the rows
   become Option S thin rows of the landed Allocs with no ctor declaration (`PRIORITY def14`).

Held: 0x0067C4D0 (blur, ruling 1); 0x00679560 (orm): needs `engine/CReactionFrequencyTraitsArray.h` (granted to the next DEF agent) and a
census of its two `_M_erase` pick-any copies. Not reached: DEF12 scope items 2-4 (HELD.tsv).

Worktree HEAD at hand-back f1e75861cb; landed on 6f6c94b069.
