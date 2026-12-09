# run objctor (agent NFB24, 2026-12-09): SalSw wave prerequisite -- CCodaObject constructor 0x00C4CF20 with seven callers (F-NFB24-2)

Base: wt_BEH69 = main at 8474f9f4e0 (runs initp / createp / initq landed). Stacks on nothing else; shares no row and no header
with those runs. It is the prerequisite of the Release / destructor / ctor unit (HELD.tsv): ??0CSalBaseVoice 0x00C59BA0 on the
shared header calls ??0CCodaObject.

8 rows, all ACCEPT; orig/ and head/payload.json equal 8474f9f4e0.

| row | self | change | grade (ns / strict) |
|---|---|---|---|
| 0x00C4CF20 | `??0CBase_00c4cf20@@QAE@XZ` -> `??0CCodaObject@@QAE@XZ` | respelt onto engine/CCodaObject.h | RELOCATION_MATCH PASS / PASS |
| 0x00C3C590 | `??0CVtable_012b5860@@QAE@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C3CE50 | `??0CMorphAction_00c3dcd0@@QAE@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS |
| 0x00C3CEA0 | `??0CVtable_012b5a84@@QAE@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C3DCD0 | `?CreateCharacterMorphAction@CTCHeroStats_00c3dcd0@@QAEPAUCAction_00c3dcd0@@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C3DDE0 | `?CreateListenerState@CAudioSystem@@QAEPAVCListenerState@@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS |
| 0x00C42D60 | `??0CAIStateGroup_CreatureUseCoverBase_00c42d60@@QAE@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C59BA0 | `??0CCodaVoice@@QAE@XZ` | binder port, calls only | RELOCATION_MATCH PASS / PASS |

- **Name and SDK body comparison (evidence/SDKCMP.txt):** SDK 2.10 CODAApi.lib Release Object.obj defines `??0CCodaObject@@QAE@XZ`;
  its COMDAT is 17 bytes / 6 instructions with no structural and no layout difference from retail 0x00C4CF20 (one vftable
  relocation): `one-source:gamecoda-sdk`. The vftable it stores, 0x012B8778, is already tabled `??_7CCodaObject@@6B@`.
- **Header (HEADERS/engine/CCodaObject.h, add-only):** `FABLE_RETAIL_CCODAOBJECT_CTOR` declares `CCodaObject();` and, in a TU that
  defines it, drops the nine stand-in `Is*` virtuals of the default branch (retail's CCodaObject table has the destructor slot
  only; with them every derived vftable a ported constructor emits carried nine unbound slots). The default branch is unchanged
  and no landed file defines the macro (logs/ppid.txt).
- **Sources:** the seven callers replace their row-local base (`CPooledNode`, in three layouts) by engine/CCodaObject.h; the padding
  the local bases carried moves into the derived stand-in class; `virtual void v00()` becomes a declared virtual destructor (the
  header's slot 0). The two factories 0x00C3DCD0 / 0x00C3DDE0 lose their row-local `operator new`: the class allocates through the
  inline `CCodaObjectBase::operator new` (calls `_CodaMalloc` 0x00C3C360, bound). 0x00C3DDE0 keeps the pool's landed parameter
  spelling `CPooledNode*` through a forward declaration (0x00C3C9A0 / 0x00C3C9B0 are not in this cut). 0x00C4CF20 also defines
  `FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR` so the base vftable copy its TU emits carries retail's `??_GCCodaObjectBase` (EQ).
  No self but 0x00C4CF20's changes; five rows now carry their full self on the Leaf line.
- **Cut (R-NFB4-2):** 0x00C4CF20 has eight call sites. Seven are rows of this run. The eighth, 0x00C596A0, is NOT ported: it is
  under coordinator hold T3 nf370 and land_check reported it as a row that would be held; it has no table line for 0x00C4CF20
  (it spells a namespace-local `N_00c4cf20::CIndexBuffer`), so the table is closed: one bound name after the run. F-NFB24-6 has
  its identity (`??0CSalVoice@@QAE@XZ`, SDK COMDAT byte-identical) and R-NFB24-5 asks whether a held row may take a calls-only
  port (a graded one is kept in stage/objctor_00c596a0/). All eight rows are A's landed rows: none in UNMATCHED_ROWS.tsv; the
  only acctB batch hit for any of them is a pickany.log mention of 00c59ba0 in 2026-11-24_landing_acctB_b26 (a log, not a row).
- **Tables:** SELF_SYMBOLS 1; relabel 1; TABLE_CHANGES 5 deletes + 1 add (both stand-in spellings of 0x00C4CF20, the stand-in
  vftable spelling `??_7CBase_00c4cf20@@6B@`, the two row-local `operator new` lines; add the SDK self, witness 00c3c590).
  HAND_TABLE_CHANGES 1 delete: the stale `??0C3DAnimationBlendState@@QAE@XZ 00c59ba0` (witness 00c72600, not a row here).
- **T3_PULL:** 1 line, nf348x 0x00C59BA0 (the stale line above; lcrest passes with REL=nf348x).
- **DESCRIPTIVE_NAMES:** 1 line (00c4cf20).
- **EXPECTED_MOVES:** 3 (00c4cf20 and 012b8778 split_unknown -> agree_descriptive; 00c59ba0 split_fixable -> agree_unverified);
  evidence/TRACKER_MOVES.txt shows exactly these.
- **Gates (evidence/):** grades head / new / after, ns + strict; relsym 17 problems, all UNDEF symbols outside the bindings of the kind HEAD has for the same rows (HEAD 14: `?v00@...`,
  stand-in destructors, the two error globals; new: the declared stand-in destructors / `??_G` that replace `v00`, the same two
  globals, and `??_GCCodaObject` / `??_GCCodaObjectBase`, which pk grades EQ), 0 vftables unbound; pk against main 0 NEQ (4 EQ, NOADDR header inlines); witness
  control 16 of 17 reproduced, the one miss is pre-existing and not this run's (F-NFB24-7: `??_7CMorphAction_00c3dde0@@6B@`);
  the derive step's suggested adds (evidence/HAND_TABLE_CHANGES_1.tsv) are pre-existing unbound data / vftable symbols of the
  ported rows and are NOT taken (two would give a second name to an address); purity genuine; passchk OK; land_check pre stops
  at the claim stage only; lcrest PASS with the nf348x release.
- **Dependent rows (evidence/DEPENDENT_FUNCLETS.txt):** three landed EH funclet rows #include a run row's source (0x01215020 <-
  00c3dcd0, 0x01215040 <- 00c3dde0, 0x012152F0 <- 00c42d60). Regraded on the run's sources in the after sandbox: RELOCATION_MATCH
  PASS non-strict and strict, as at HEAD. They need no change and no table line has them as witness. Their objects were read: the
  allocation relocates to `_CodaMalloc`; the factories' funclets now reference `??3CCodaObjectBase@@SAXPAX@Z` (retail calls
  0x00C33100 = `jmp _CodaFree`, that inline's out-of-line copy; F-NFB24-10), where HEAD spelt the global `??3@YAXPAX@Z`.
- **Retired spellings:** evidence in ../../evidence/OLD_SPELLING_SWEEP.txt (objctor section): no TU outside the run emits
  `??0CBase_00c4cf20`, `??_7CBase_00c4cf20@@6B@` or the two row-local `operator new` symbols; other rows keep row-local
  `CPooledNode` class models (declarations only; none of them can call 0x00C4CF20).
