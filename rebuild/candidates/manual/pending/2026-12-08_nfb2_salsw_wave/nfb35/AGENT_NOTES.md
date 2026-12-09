# NFB35 notes (2026-12-09) -- GameCODA sound rows, account A, after NFB34

## What was done
1. Scope item 1: run csd. 0x00C3EC80 respelled to `?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z` (the spelling the landed
   caller 0x00C3F9D0 already binds and engine/CSalPlatform.h declares; in no PDB set, FSE, string or SDK object, so a descriptive `style`
   line), `this` on engine/CSalPlatform.h, the two stand-in output classes kept by address until ds3. Resolves T3 rename2.
2. Scope item 2: the DS output cut, 18 rows in three runs (ds1 7 + binder 0x00C53260, ds2 3, ds3 8 + the binder 0x00C3EC80 again) on the new
   header engine/CSalOutputDs.h (includes B's engine/CSalOutputKS.h unchanged). Retail member order verified by compile:
   m_pDsBuffer +4, m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14.
3. The csd landing stopped at the pk stage; reproduced with a mirror of that stage (tools/pkland.py), judged as by-name artefacts with
   evidence (runs/csd/evidence/PK_LANDING_FINDINGS.md), handed back; the coordinator waived the 7 findings and landed it. The mirror now
   runs in every chain.
   State when I stopped (read from the main checkout by file compare and batch directories, not from a coordinator message): csd, ds1 and
   ds2 are LANDED (batches 2026-12-09_landing_nfb35_csd / _ds1 / _ds2); ds3 is closed and handed back, not landed.
4. Scope items 3 and 4 were not started (context budget).

## Names (basis)
- One source, GameCODA SDK 2.10 (CODAApi.lib Release objects, CodeView of the Debug lib): CSalOutputDs, CSalOutputDsReverb and their members
  Create, Release, ReleaseBuffer, FrameIsReady, FrameLock, FrameUnlock, GetMinBufferSamples, the two constructors and destructors, the member
  name CreateDSBuffer (retail signature differs). Each has a DESCRIPTIVE_NAMES line `one-source:gamecoda-sdk`.
- Slot position (SDK fork, body differs): CSalOutputDs::CreateBuffer (slot 3), the two `??_G`, `??1CSalOutputDs`.
- Style (no original anywhere): CSalPlatform::CreateSwDirectSound, CSalOutput::CreateReverbBuffer and its override (the retail-only slot 4;
  the slot name is the one B's header declares).
- Data: _CLSID_DirectSound 0x012AC6D4, _IID_IDirectSound 0x012AC644 (dsound.h C spellings; the image holds exactly those GUID values).
- Parameter and local names in the rows are mine.

## Retail facts established (each from the image bytes and a compile)
- CreateDSBuffer: three parameters (`ret 0Ch`), unsigned channel count (`cmp edi,2 ; ja` at 0x00C571EA).
- 0x00C572C0 is referenced only as slot 4 of six CSalOutput-family vftables (0x012B8DD0, 0x012B8DF8, 0x012B8ED4, 0x012B8FCC, 0x012B914C,
  0x012B9174): it is the CSalOutput base default (T3 nf404's "slot 14" doubt does not hold).
- The Reverb class's functions are one contiguous block 0x00C56D30..0x00C56E5E; its `??_G` (0x00C56E40) calls the destructor, which the
  defining TU only emits under /Ob1.
- EH block of 0x00C3EC80: unwind funclets 0x01215140, 0x0121514B, handler 0x01215156. `??1CSalOutput` is 0x00C56E60.

## Verified v inferred
Verified: every grade (vland non-strict + strict, HEAD / new / after sandbox), the header layout, the reference census, the retail byte
quotes, the SDK instruction comparisons copied from NFB33 / NFB34 evidence and re-read for the rows I named.
Inferred: that retail's Reverb TU was built /Ob1 (it explains the bytes, all four rows of the unit compile to SAME under it, and 16 landed
GameCODA rows carry it; the vendor's 2.10 object is /Ob2); the cause of pk_all's bogus
source-a addresses on funclet rows; that the 0x012B8ED4 class is the OpenAL streaming output (NFB34's reading, not re-derived).

Other files: HELD.tsv, DEBT.tsv, FLAGS.tsv, NAME_FIXES.tsv, RULINGS_NEEDED.tsv, stage/README.md (resume steps and traps).
