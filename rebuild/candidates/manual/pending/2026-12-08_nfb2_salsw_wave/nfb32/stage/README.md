# NFB32 stage: resume steps (kept current after each hand-back)

Environment as NFB31's stage/README.md (pending/2026-12-08_nfb2_salsw_wave/nfb31/stage/README.md), with A=$S/w23/agentNFB32. Tools in
tools/ are NFB31's, repointed (agentNFB32, --claim NFB32); x/sdk is a symlink to agentNFB31/x/sdk; x/chain.sh <run> <macro|-> [prior runs].
Per run: tools/mkrun.sh -> HEADERS (copy the newest run's header, add the opt-in) -> rows -> runwork/<run>_work/leaves.txt -> tools/qc.sh
-> tables + evidence (OWNERSHIP / CALLERS / CENSUS / SDKCMP / HEADER_DIFF) -> VS="head new" tools/grade_run2.sh -> x/chain.sh (background,
one chain at a time) -> README + evidence/GATES.txt -> message to the coordinator.

Runs (base wt_BEH69 = main 314484b834):
- stop  (0x00C57640 + 0x00C579C0): handed back. Header +24 (SOURCE_STOP, DELETESOURCES_INLINE).
- gpa   (0x00C4D740 self): handed back. No header.
- caps  (0x00C56060 self): handed back. No header.
- vs1   (0x00C55D70 / 0x00C55FE0 / 0x00C56020 selves): header stacked on stop (+VIRTUAL_SLOTS).
- vs2   (0x00C564F0 / 0x00C55F60 selves): header stacked on vs1 (+EAX_VIRTUALS).
The newest cumulative header is runs/vs2/HEADERS/engine/CSalOpenAL.h.

All five runs are handed back and are on main (batches 2026-12-09_landing_nfb32_*; wt_BEH69 is behind main by them: ask for a fresh
worktree before building anything). Nothing is half-built: no run dir beyond those five exists, and stage/ holds evidence only.
Land order: stop -> vs1 -> vs2 (header stack); gpa and caps any time. If main moves past 314484b834 on engine/CSalOpenAL.h before
they land, rebuild each HEADERS from the new base (each run's evidence/HEADER_DIFF_v_*.txt is its add), do not hand-patch.

## Traps found this session (besides NFB31's)
- tools/ownchk.sh fires on mentions in B's notes (F-NFB32-4): print the matching text (`grep -rois ".\{60\}<addr>.\{40\}" batches/*acctB*`).
- sdkcmp2.py needs RLEN = the catalog length (oracle.tsv column 3), not the length in the HEAD source comment (0x00C4D740 said 76, is 78).
- A run that deletes a data table line moves that data address in the tracker: list it in EXPECTED_MOVES.tsv with end state `None`
  (tools/moves.py prints `-`; the coordinator's gate wants `None`: F-NFB32-8).
- Base check: compare the oracle tables too (reloc_bindings / descriptive_names / self_symbols), not only the header and sources.
- mkrun.sh / grade / chain wait while $S/LANDING_IN_PROGRESS exists; run them in the background and poll.
- Run one chain at a time (they share x/ppidwork and lc/); x/chain.sh <run> - skips nothing for a no-header run except ppid / breg.
- Macro path of all my rows: ENVELOPE_PASS29 + CALCPARAMS_PASS31 + BUFFER_PASS26 + CCODACONTEXT_PROCESS (+ CREATE_VOICE for virtuals).
  m_fHeadroomGain exists on my path only with ALC_QUERIES + VIRTUAL_SLOTS; m_pEAXGet (EAXGET) and m_pDevice (ALC_QUERIES) still
  exclude each other (F-NFB31-5): the create unit needs both, so its macro must lay out +0xF4..+0xFC itself.

## Next work, in order
### A. create / release / vftable unit (scope item 3): sized, not started. Needs RN-NFB32-4 and RN-NFB32-5 first.
Evidence: stage/evidence/CREATE_UNIT_SDK_BOUNDED.txt (bounded SDK compares), CREATE_UNIT_SDK_LEADS.txt, SLOT_MAP.txt (slot -> string).
Row -> SDK lead (SalOpenAL.obj), `=` SDK instruction sequence bounded, `~` body differs (slot / shape basis only):
  0x00C55980 = ?CheckDLL@CSalOpenAL@@AAE_NXZ            0x00C55AA0 = ?OpenDevice@CSalOpenAL@@AAE_NPBD@Z
  0x00C55B00 = ?CreateAndMakeContext@CSalOpenAL@@AAE_NXZ 0x00C561F0 = ?IsExtensionPresent@CSalOpenAL@@QAE_NPBD@Z
  0x00C56290 = ?CloseDevice@CSalOpenAL@@AAEXXZ           0x00C562F0 = ?IsCreativeHW@CSalOpenAL@@AAE_NXZ
  0x00C568F0 = ?InitializeParameters@CSalOpenAL@@AAEXXZ  0x00C565D0 = ??_GCSalOpenAL@@UAEPAXI@Z (unbounded compare only: recheck)
  0x00C559C0 ~ ?DestroyContext@CSalOpenAL@@AAEXXZ (3 structural)   0x00C55B70 ~ ?ClearALFunctionPointers@CSalOpenAL@@AAEX_N@Z (1: one more slot)
  0x00C55C80 ~ ?ClearFunctionPointers@CSalOpenAL@@AAEXXZ (1)       0x00C55DA0 ~ ?FindDefaultAudioDevice@CSalOpenAL@@AAEPADPA_N@Z (rewritten body)
  0x00C565F0 ~ ?LoadDLL@CSalOpenAL@@QAEX_N@Z (rewritten)           0x00C56A40 ~ ?Create@CSalOpenAL@@UAEH... (slot 1; rewritten)
  0x00C56490 ~ ?Release@CSalOpenAL@@UAEXXZ (slot 2; SDK 11 bytes, retail 22)   0x00C55CD0 ~ ??0CSalOpenAL@@QAE@XZ   0x00C56370 ~ ??1CSalOpenAL@@UAE@XZ
  0x00C56420: no SDK member left (the inner, reference-counted release that 0x00C4D9B0 and slot 2 call): made-up name needed.
  0x00C57460 (slot 1 of 0x012B8ED4, self unchanged) reads the module handle and calls 0x00C565F0: SDK ?IsLoaded@CSalOpenAL@@QBE_NXZ + LoadDLL(false).
Closure by call site (tools/callers.py + own.py), beyond the brief's list:
  ctor 0x00C55CD0 <- 0x01224BC0 (`dynamic initializer for 'g_AudioContext''); dtor 0x00C56370 <- 0x00C565D0 and 0x0122AE30 (atexit destructor on
  0x0143BDB0); 0x00C55C80 <- 0x00C565F0, 0x00C56A40; 0x00C565F0 <- 0x00C57460; 0x00C4D9B0 <- 0x00C3C720, 0x00C3C7A0 (only if its self moves).
  Stand-in selves in the unit that are free functions or foreign classes and must be respelt as members: 0x00C55C80
  (CScreenEffectOwner_00c55c80::Reset), 0x00C55CD0 (CParticleTypePair_00c55cd0 ctor), 0x00C565D0 (CLandscapeBackgroundPatch vector deleting
  destructor), 0x00C56490 (?DestVal_110@@YIXPAUT@@PAX@Z), 0x00C55F00 (slot 6; see F-NFB32-3). Table lines to retire: ??_7CParticleTypePair_00c55cd0@@6B@
  and ??_7CAudioContext@@6B@ -> 012b8c18 (witnesses 0x00C55CD0 / 0x00C56370), ??0C3DAnimationUtil_00c55f00 / ??2C3DAnimationUtil_00c55f00 (witness 0x00C55F00).
Header: one macro that names +0x08..+0x18 (alcOpenDevice, alcCreateContext, alcMakeContextCurrent, alcCloseDevice, alcDestroyContext),
  every slot +0x2C..+0xF4, +0xFC device, +0x10C flag, +0x1AC device name, +0x1B4 reference count (the class grows to 0x1B8), the private
  members, IsLoaded(), and slot 6-11 virtuals (already declared by VIRTUAL_SLOTS). ppid must show the default path untouched.
Expected size: about 23 rows + 2 vftable table lines; say in the hand-back that the caller graph does not allow runs of 4.
### B. buffer / error unit (scope item 4): as NFB31's stage/README.md step 3. Slots it needs on this macro path: +0x44 alGenSources,
  +0x8C alSourceQueueBuffers (today only on B's QUEUE_API path), +0xEC alGetEnumValue. Check F-NFB32-6 (0x00C4D790 / 0x00C4D7D0 v SDK
  Suspend / Resume) first.
### C. item 5: 0x012B8D98 is not the reverb (F-NFB32-3); the reverb class cut is {0x00C55F00, 0x00C71710, 0x00C71CF0, 0x00C71CD0, 0x00C71820, vftable 0x012BEDF4}.
### D. F-NFB32-1: 0x00C55850 into the manifest, then a one-row authoring task (not naming lane).
### Member names for the slots (RN-NFB32-4)
docs/BUILDING.md (GameCODA SDK section) and docs/pipeline/GOTCHAS.md line 452: the SDK's `lib/Win32/CODAApiDbg.lib` is the debug build
with CodeView names, locals and scopes. Its type record of CSalOpenAL should list the entry-point members in order; I did not open
it (x/sdk holds only the Release objects). Check `m_pSourceStop` and NFB31's slot names against it before the create unit names 51 slots.
