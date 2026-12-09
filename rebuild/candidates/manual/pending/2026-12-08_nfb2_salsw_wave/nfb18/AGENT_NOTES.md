# Agent NFB18 (2026-12-09): PRIORITY nfb6, the SalSw wave after NFB4 (FABLE_ROOT wt_BEH69 at ba0073c239, read-only)

## Count: 16 rows handed back for landing (runs/slotleaf: self respells, MATCH PASS strict + non-strict); 2 held (0x00C3F450 / 0x00C3F460); R-NFB4-3 answered; R-NFB4-1 opt-in written and proven (stage overlay, not yet in a run)

## Landing order
1. runs/slotleaf (independent of everything else in the wave: no code reference, no binding, leaf bodies). Installs HEADERS/engine/CSalSw3DVoice.h
   and HEADERS/engine/CSalSwBuffer.h (add-only). Applies DESCRIPTIVE_NAMES.tsv in the run (16 lines; 2 replace style lines by address) and relabel.tsv.
2. The rest of the wave from stage/README.md.

## Step 1, R-NFB4-3 (0x00C59880): the self is a propagated label (evidence/R-NFB4-3_00c59880.txt)
- `?AddExclusiveObserver@CObservable@@QAEXJJ@Z` is in none of the three PDB name sets; the PDB has only NUISystem::CObservable::AddExclusiveObserver
  (virtual, one CObserver* arg), which retail places at 0x0055C930 with different bytes (+8, ret 4). label_trust CObservable: 0 trusted rows.
- 0x00C59880's 10 bytes = SDK ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z; all 5 retail references are Sal voice (call 0x00C5A3B1 in 0x00C5A2E0,
  slot 18 of 0x012B5C10 and of three OpenAL voice vftables). Ruling branch 2: SDK self + descriptive line (stage/DESCRIPTIVE_NAMES_STAGED.tsv; the root file holds only slotleaf's 16 lines). No fold_list line.
- It lands with its binder 0x00C5A2E0 (reloc_bindings ?SetBuffer@CCodaVoice@@UAEXPAVCSoundBuffer@@_N@Z 00c59880 00c5a2e0).

## Step 2, R-NFB4-1: `FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER` in engine/CSalVoice.h (stage/HEADERS)
- Add-only: the new `#if PASS22 && SLOT_ORDER` branch is inserted before the existing `#ifdef PASS22` block, which stays byte-for-byte under `#else`.
- ppid: 54 landed includers, 0 differ; no landed file defines the macro (evidence/PPID_CSalVoice_slot_order.txt). No static assert in the header moved.
- Probe (x/probe/vtp.cpp, full wave macro set): ??_7CSalBaseVoice (19) / CSalSwBaseVoice (28) / CSalSwVoice (28) now put Release at slot 2 and SetBuffer
  at slot 3 as retail does (evidence/VTGATE_SLOTORDER.txt); evidence/VTABLE_<addr>.tsv for the five tables (2D / 3D columns are EXPECTED: their ctors are
  out of line, so the probe does not emit them).
- Found: SDK 2.10 SalPlatform.obj emits ??_7CSalBaseVoice (27 slots) / CSalSwBaseVoice (36): the native fork removed the CCodaObject Is* virtuals and
  reordered Release / Create (F-NFB18-2). SDK CSalSwBaseVoice::MixReverbInput / MixChannel are pure (__purecall at SDK slots 33/34).

## Step 3, cut search (evidence/CUTS.tsv, REFGRAPH.tsv)
- By address, from retail code references (owner = containing manifest function) and reloc_bindings witnesses. A cut is closed when each respelt
  address's referencers are in it; a referencer may be a binder port that keeps its own self and its untouched callees' stand-in spellings (R-NFB4-2:
  "stand-in spellings the unit does not touch may stay").
- 42 closure addresses have no landed referencer; 18 of them have leaf bodies. 16 became run slotleaf; 2 are held (body != SDK).
- 01_bufdef + 02 is not closed alone: 12 binder ports (stage/README.md).

## reloc_bindings lines deleted or respelt: none (slotleaf's TABLE_CHANGES.tsv is header-only).
## Header opt-ins added: FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES (engine/CSalSw3DVoice.h), FABLE_RETAIL_CSALSWBUFFER_MOVEFROM (engine/CSalSwBuffer.h)
   (run slotleaf); FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER (engine/CSalVoice.h, stage only).

## Learned
- The SDK's own vftables are in SalPlatform.obj (it constructs every voice): coffvt.py on it gives the SDK slot spellings, including pure slots.
- A test for a protected member: a never-constructed derived accessor with a qualified call; its unused inline statics are not emitted.
- VC7.1 spells `if (0 == rt) {...} else {...}` on an __int64 as two test/jne pairs; `if (rt == 0)` / `if (rt != 0)` as `or` (0x00C5A210).
- llvm-objdump byte columns end in a tab when the instruction fills the column: a byte regex must accept a tab separator.
## Rulings needed: R-NFB18-1 (slot identity of 0x00C3F450 / 0x00C3F460; blocks the step-03 vftable emitters, not slotleaf).
