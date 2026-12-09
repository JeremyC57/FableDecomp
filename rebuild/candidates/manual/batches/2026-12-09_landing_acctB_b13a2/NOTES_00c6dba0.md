# 0x00C6DBA0 CSalRenderPan::Process (placeholder CVtable_012bed90::Process) -- B13A run 2

## Lessons that apply (read first)
- The SDK object (CODAApi.lib Release/SalRenderPan.obj, extracted to sdk/ with sdk/arx.py; members are stored as `.\Release\X.obj`)
  is the answer key: retail = SDK Release except the inline CSalMutex Enter / Leave.
- The run-1 levers of 0x00C6E8F0 carry over unchanged: pointer-walking intMix over a local source-pointer copy, and
  g_pSal->GetSWOutputChannels() >= 4.
- Stale-overlay step: the 0x00C6E8F0 overlay files are now byte-identical to the repo headers (both opt-ins merged), so they were dropped.

## What made it match (symptom -> source form)
- Prior local-model draft: DIFFER(689v689) (register allocation around the inlined Mix and the Leave argument).
- a1 (RELOCATION_MATCH, grade 1): the SDK SalRenderPan.cpp shape on the shared headers -- engine/CSalRenderPan.h (+ NEW overlay opt-in
  FABLE_RETAIL_CSALRENDERPAN_MIX declaring the SDK private static Mix) and engine/CSalPlatform.h; file-static intMix walking pointers,
  the private static Mix defined before Process, inline m_mutexUpdate.Enter()/Leave(), &m_pParamsCurrent->pan[k] per output k,
  the swap through a temp. No fitted or inferred form.

## Checks
- vt.py PASS (row object); three mutants FAIL (wrong pan index for output 1, all outputs on pan[0] in the fade log, outputs 2 / 3 mixed with
  two channels).
- addmatch.py: payload rows ['00c6dba0'], oracle 689 bytes. Strict vland: `00c6dba0 RELOCATION_MATCH PASS`, no WARN / RELOC_ / NOT_GENUINE.
- Pick-any: both tools print nothing (no bound COMDAT in the object, as for the sibling 0x00C6E8F0). The object's out-of-line Mix equals
  retail 0x00C6DB60 (27 / 27 instructions, pk/).

## Names / doubts
- NAME_FIXES.tsv: 0x00C6DBA0 and 0x00C6DB60 (SDK names, one source, no PDB name: descriptive_names.tsv needs one-source:gamecoda-sdk lines
  like NF463's MixFadeIn / MixFadeOut; not writable here).
- Mix is a plain external definition in this object (SDK TU shape): a ready row for 0x00C6DB60, and a duplicate definition if 0x00C6DB60 is
  ever landed from a separate TU.
