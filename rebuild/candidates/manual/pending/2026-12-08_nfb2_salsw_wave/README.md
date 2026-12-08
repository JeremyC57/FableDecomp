# NFB2 hand-back (2026-12-08, held whole): the SalSw stand-in respell wave

Agent NFB2 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB2.md`) landed nothing. Before porting, it rebuilt the wave's one-name closure by
address from retail's code references and the relocations of all 116 CODAApi.lib Release objects (`AGENT_CLOSURE.tsv`, 50 lines). The wave is at
least ~40 landed rows, not NFB1's ~20 (`runs/buf/README.md`, `runs/buf/evidence/RETAIL_REFS_BY_FUNCTION.txt`), and it crosses the brief's header
set at engine/CSalBaseVoice.h, the folded destructor 0x00C3E4C0 and CSalOpenALVoice::Update 0x00C73050. The closure lists B's 0x00C5B7C0 as a user
only; it stays B's.

Staged and held (not landed):
- `held/bufstage`: 0x00C5CF00 Add, 0x00C5CF20 Remove, 0x00C5CFD0 ZeroChannel, 0x00C5CEA0 Invalidate on engine/CSalSwBuffer.h; MATCH, test PASS,
  strict and non-strict, existing opt-ins only; their deletes in `TABLE_CHANGES_STAGED.tsv`.
- `held/voice`: 0x00C5AF50 `?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z` RELOCATION_MATCH PASS strict (needs FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23),
  with exactly the alias warnings option (b) would bind.

## Rulings (coordinator)
1. **R-NFB2-1: (a), the whole closure as one unit.** Stacked staged runs on a cumulative overlay, nothing landed until the closure is whole,
   with the header set widened to engine/CSalBaseVoice.h (add-only; H-NFB2-1 granted: a default-ctor declaration for 0x00C59BA0) and the
   CSalOpenALVoice header. Not (b): its alias lines put a second spelling on 0x00C5CF00, 0x0143BF68 and the rest, the multi-name state R-NFB1-1
   rejected; an exception to one-address-one-name is the owner's to grant. Not (a0) on the coordinator's authority: EXTRA_RULES' accepted
   RELOC_NAME case is a wrong propagated label on a vendor callee, not landed stand-in selves.
   - **Early unblock check (bounded):** the next agent first tests whether the three voice rows grade strict MATCH / PASS as CSalSwBaseVoice
     members while referencing only spellings landed today (no alias line, no RELOC_NAME). Their addresses have no landed caller or binding.
     If that needs new row-local stand-in models or fails the strict gate, it stops, and the (b) question goes to the owner.
2. **R-NFB2-2: accept the forced self flips; no friend opt-in.** The access letter is part of the SDK symbol (`m_ProcessBuffer` private `0`,
   `m_FormatBuffer` protected `1`). The four static-storage rows are re-authored as the SDK static definitions.
3. **R-NFB2-3: deferred, not blocking.** 0x00C3E4C0's spelling waits for the owning class of each non-buffer unwind (01215208 / 01216168 /
   012161f8); then the ICF precedent applies (one self, binders). Staged bindings of `??1CSalSwBuffer@@UAE@XZ` to the fold are fine meanwhile.
4. **Gates added for the wave:** vtgate2 / vtmi on the voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B8AE0 / 0x012B5D70 first (to size the closure),
   and a read-only regrade of B's 0x00C5B7C0 draft against the cumulative overlay at the end. Every header change stays add-only.

B's 0x00C5B7C0: 4 of 7 RELOC_NAME warnings remain (ProcessSamples 0x00C5B480, SetNextPlayBuffer 0x00C5B300, ProcessSilence 0x00C5AF50, and the
GetDesc alias at 0x00C3C4A0 that B already accepted).
