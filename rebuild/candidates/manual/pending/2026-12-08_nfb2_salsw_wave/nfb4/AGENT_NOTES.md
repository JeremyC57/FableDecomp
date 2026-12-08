# Agent NFB4 (2026-12-08): the SalSw wave, R-NFB2-1 (a), for B's 0x00C5B7C0 (FABLE_ROOT wt_BEH69 at 2c631f2517, read-only)

## Count: 3 rows handed back for landing (runs/voice0: 0x00C5AF50 / 0x00C5B300 / 0x00C5B480 self respells, RELOCATION_MATCH PASS strict + non-strict, no table / header change); wave: 4 rows staged and regraded (stage/01_bufdef, MATCH PASS strict), rest held

## Landing order
1. runs/voice0 alone, now: frees B's 0x00C5B7C0 (its strict regrade goes from 4 RELOC_NAME to 1, the accepted GetDesc alias at 0x00C3C4A0).
   It adds no alias line, no table line and no header change; it is independent of the wave. B's row then lands without binding
   ?m_ProcessBuffer at 0x0143BF68 (F-NFB4-2).
2. The wave (CLOSURE.tsv, 98 address lines / 92 landed rows: a lower bound, see R-NFB4-2) after rulings R-NFB4-1..4, in NFB2's order (stage/README.md). voice0's three
   rows are re-ported onto the SDK callee spellings inside the wave (they stay users of the stand-ins until then).

## Step 0 (voice0): PASSED
Ported as CSalSwBaseVoice members on engine/CSalSwBaseVoice.h (existing opt-ins), bodies referencing only today's landed spellings through
declarations taken from each row's own landed source. JUDGMENT (unconfirmed by the coordinator): "new row-local stand-in models" read as
"a type not already declared in a landed row". No type is new under that reading, but three are used in a new way: 0x00C5B480's SResampler
and SBufferDesc are reinterpret_cast views over the header members m_uiSrcRate / m_BufferDesc (they were members of the landed stand-in
`this`), and its CSoftwareVoice is a one-method reduction of the landed class (Resample only); 0x00C5B300 casts CCodaSource* to CAudioObject*.
0x00C5B480 needed a second try (first DIFFER 813v831: the converter pair was CSE'd; the SResampler view reloads it as retail does).
One RELOC_NAME remains, inherited from HEAD (GetDesc -> 0x00C3C4A0 on 0x00C5B300). Run since the first write-up: purity (genuine x3),
tracker (no status move; EXPECTED_MOVES header-only; descriptive lines REPLACE the three libpk style lines), land_check pre (stops at the
claim stage, the coordinator's) + rest PASS, include grep (none), orig/ = main checkout, head v new undefined sets identical.
Detail: runs/voice0/README.md.

## Step 1 (closure sizing): vtable gate
- The retail voice vftables have no RTTI. Slots tabulated (evidence/OVERRIDE_PATTERN.txt): 0x012B5C10 CSalBaseVoice (19), 0x012B5C60
  CSalSwBaseVoice (28), 0x012B5CD0 CSalSwVoice (ctor 0x00C3F600), 0x012B5D70 CSalSw2DVoice (ctor 0x00C3F760), 0x012B8AE0 CSalSw3DVoice
  (ctor 0x00C555E0, dtor 0x00C55130). Their override pattern equals the SDK classes' (2D: Create, InitPlay, InitParams, MixReverbInput,
  MixChannel; 3D: Create, Is3D, InitParams, Mix, MixReverbInput, MixChannel, StartRunOut); SDK function sizes = retail lengths for most slots.
- Landed vftable emitters today (evidence/VT_CENSUS.txt, 237 sources compiled): only 1-2-slot stand-in models (??_7CSoftwareVoice,
  ??_7CVtable_012b5c60, ??_7CVtable_012B5C10, ??_7CCodaVoice, ??_7CLandscapeBackgroundTreeNode(_00c555e0), ??_7CAudioRingBuffer, ...).
- A header port emits the full vftables (probe x/probe/vtp.cpp; evidence/VTGATE_HEADER.txt): every slot except EAXSet differs from the
  landed selves / bindings, so the ctor / dtor ports pull every slot function of 0x012B5C10 / 0x012B5C60 into the closure, and the 2D / 3D
  ctor ports their overrides. +47 lines (evidence/CLOSURE_ADD.tsv, appended to CLOSURE.tsv).
- Header defect: slots 2 / 3 are Release / SetBuffer in retail, SetBuffer / Release in engine/CSalVoice.h (R-NFB4-1). Blocks every emitter.
- R-NFB2-3 answered with evidence (R-NFB4-4): all 7 references of 0x00C3E4C0 destroy a CSalSwBuffer; propose ??1CSalSwBuffer@@UAE@XZ.
- 0x00C59880 carries a PDB-set self (CObservable::AddExclusiveObserver) at a vendor vftable slot (R-NFB4-3).

## Step 2: stage/01_bufdef only (NFB2's held/bufstage, regraded here). Stopped there: step 03 (statics + forced flips + ctor) emits the
voice vftables and is blocked by R-NFB4-1; R-NFB4-2 asks whether to split the 92-row unit.
## Step 3: B's 0x00C5B7C0 regraded read-only against voice0's after-state (not a wave overlay, which does not exist yet): 1 warning left.

## reloc_bindings lines deleted or respelt: none (voice0 TABLE_CHANGES.tsv is empty).
## Header opt-ins added: none (existing macros only: FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS, FABLE_RETAIL_CSALSWBUFFER_ISEMPTY,
FABLE_RETAIL_CSALSW_UPDATE_PASS30, FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23, FABLE_RETAIL_CSALSW3D_CALCPARAMS). No ppid proof needed.

## Learned
- A respell can move a self early without touching its callees: keep the callee spellings exactly as landed by copying the row's own
  stand-in declarations, and model only `this` with the shared header.
- Replacing an inline accessor of a stand-in view with direct member reads can change VC7.1's CSE (DIFFER by 18 bytes here); keep the
  landed row's accessor shape.
- No-RTTI vendor vftables: tabulate the retail tables side by side and compare the override pattern with the SDK's; it pins slot order.
- vtgate needs a compiled probe of the shared header (placement-new the class) to see the full slot list a ctor port would emit.
