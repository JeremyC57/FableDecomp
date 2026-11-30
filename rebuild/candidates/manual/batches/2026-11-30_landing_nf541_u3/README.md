# NF541 landing (2026-11-30): the particle-emitter resize unit, 0x00BB6B50's own respell, 0x005502E0 plain inline, 21 P6 rows and a thin row

The hand-back is in `pending/2026-11-30_nf541_handback/`, and rulings NF541-1..3 are in BRIEF_NF_BATCH.md. The batches are `_u3/` (this
one) and `../2026-11-30_landing_nf541_{i3,p6a,p6b,p6s,r2}/`.
- **Result:** 27 rows (26 source edits and the Option S thin row 0x0084B600). agree_pdb 32,306 -> 32,329 (23 moves, plus 0x00657037
  split_unknown -> split_fixable).
- The coordinator wrote the landing marker by hand before any pre-landing step. P6S's, R2's and U3's pk stops were checked by hand.

## The runs
- **U3 (3 rows, one unit, NF541-1):** 0x00657037 moves to `std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize`
  in STLport's spelling, on `stlport/fable_containers.h`.
  - It defines the two-argument `resize` pick-any (`FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE`, 84 landed users). The landing's pk reads it
    EQ at 0x00656F6D (62 B) and `??_G` EQ at 0x006548A5 (28 B), so the CDraw ctors 0x0064E1E4 / 0x0064E24F bind a spelling a landed object
    defines (NF536-3).
  - The `optimize("y")` pragmas are gone.
  - The copy's own callee `_M_fill_insert` enters no table line (NF541-1).
  - pk stops on the 5-byte `??1` jmp thunk, NEQ at the fold address 0x00A01C10. It is byte- and relocation-identical to the copy in the
    landed 0x00645F8D: NF540-6's debt.
  - Table changes: an add and a replace for the two `resize` spellings; the stand-in `??_7` line deleted; one HAND rewitness of
    CRetailEmitterVector::Resize (witness 0x00651A7E).
  - Closes HOLDS line 150 (NF536-3).
- **R2 (1 row):** 0x00BB6B50's own self respell, with `ERenderPassType` from `engine/CEngineRenderEnums.h`, on HEAD's body (NF540-4's
  remainder). It keeps HEAD's leaf-referenced strong NEQ AddWeatherMask stand-in; the coordinator's objdump compare reads it identical
  HEAD against new apart from the self's name (HP31-1). 0x00B50C80 stays with the header opt-in.
- **I3 (1 row, no move):** 0x005502E0 takes plain `inline` for its CEnginePrimitive2DAnimatingMesh ctor copy, as 0x0064E978 does. The
  object is identical to the noinline form, and the copy reads EQ at 0x00550A70.
- **P6A / P6B / P6S (22 rows):** P6 self respells from NF541's screen, split by the coordinator into three runs.
  - P6A and P6B are split by unit: the agent's single P6 payload was 449 KB, over the screen's 400 KB limit.
  - P6S holds 0x006B4900, whose pk stop (HEAD's NEQ `_M_insert_overflow@CPriorityStackArray` copy) is HP31-1; the compare reads it
    identical apart from the self's name.
  - 0x008430B0 lands with its Option S thin row 0x0084B600 (the `??_G`).
  - 0x00B849F0 narrows from 4 spellings to 3.
  - Each row's line-1 comment was corrected to the new signature after the gates (F541-12). The objects were unchanged, re-checked by the
    agent.
  - NF541-3: three relocation pairs no table line records (0x008430B0 -> 0x00693B30 / 0x006924B0, 0x00865940 -> 0x006924B0) are other
    spellings. They stay unapplied with a DEBT line, and P6A / P6B each read one missing pair in the re-witness.

## Before landing
- `t3_mentions()` finds no line naming any row.
- **Census, by source text, not by compile:** the outside hits are copy constructors (0x0084BD40, 0x008E4F90) or declarations
  (0x008DF3A0).
- **pk evidence:** leaf-referenced NEQ only on 0x006B4900 and 0x00BB6B50, as stated.
- **Cross-check against NF542:** no NF541 row names a spelling NF542 changed.

## Checks
- **land_all.sh:** pre OK on all six runs; land 1 + 11 + 10 + 1 + 1 + 3, 0 held; multi-target 21 -> 21; HAND rewitness applied; relabel 1.
- **Tracker:** against NF542's post rec dump. Exactly the 24 expected moves, giving agree_pdb 32,329.
- **Re-witness:** 0 missing pairs in P6S, R2 and U3. One each in I3 (0x005502E0's `C3DAnimationBlendState` default-ctor binding, known debt)
  and in P6A / P6B (NF541-3). The controls reproduce in full: 4, 7, 11, 11, 2 and 6.
