# 0x00C6E8F0 CSalRenderDisable::Process (B13A run 1)
What made it match: symptom (local cmpq, not a grade) = the expanded Mix loop biased the destination pointer by two elements and indexed it
  -8..+4; source form = the SDK Debug intMix shape (a local copy of the source pointer, `*pDst++ += (*pS++ * gain) >> 15`) instead of
  pDst[i] / pSrc[i]. Everything else is the SDK SalRenderDisable.cpp text on the shared headers with inline CSalMutex Enter/Leave.
- Extra define: FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE is needed only so engine/CSalPlatform.h sees CPLATFORMDESC (CodaPlatformDesc.h).
- Names for the coordinator: Process / Mix rest on the GameCODA SDK (one source, no PDB name), as NF463 booked MixFadeIn / MixFadeOut
  (descriptive_names.tsv one-source:gamecoda-sdk); 0x00C6E8F0 and 0x00C6E8B0 need the same lines (not writable here).
- Mix is a plain external definition in this object (SDK TU shape, same as the landed 0x00C6CC60 mixers): a ready row for 0x00C6E8B0, and a
  duplicate definition if 0x00C6E8B0 is ever landed from a separate TU.
- Sibling 0x00C6DBA0 (CSalRenderPan::Process, not graded here) should close with the same two levers (pointer-walking intMix, the
  GetSWOutputChannels opt-in); the five landed SIMD Process rows with a 'follow-up port onto engine/CSalPlatform.h' note can use the same opt-in.
- Identity: GameCODA 2.10 SDK CODAApi.lib Release/SalRenderDisable.obj `?Process@CSalRenderDisable@@UAEXPBFAAY03PAH@Z` equals retail
  except that retail expands CSalMutex::Enter/Leave inline; the debug object gives the source order (Enter; if m_bUpdate: clear,
  MixFadeOut x2 (+2 when g_pSal->GetSWOutputChannels() >= 4), swap via a temp, MixFadeIn x2 (+2); else Mix(pInput,128,..) x2 (+2); Leave).
- Source = SDK TU order: file-static intMix, the private static Mix (out of line = retail 0x00C6E8B0, 0 hunks vs retail), Process.
- The one residue before the grade (local, not graded): intMix indexing pDst[i]/pSrc[i] biases the destination pointer by two elements in
  the unrolled loop; the SDK Debug intMix walks a local source-pointer copy and the destination pointer, and that spelling matches.
- Grade 1 (v/a1.cpp): RELOCATION_MATCH, default flags. Test PASS; four mutants (>>14, last >= 4 as > 4, no m_bUpdate clear, no swap
  store) all FAIL. Hand-back: addmatch module CSalRenderDisable method Process; strict vland RELOCATION_MATCH PASS, no warnings.
  Pick-any: neither tool reports a bound COMDAT (Mix 0x00C6E8B0 has no binding; compared by hand: 27/27 equal).
- Overlay (hdr/README.md): FABLE_RETAIL_CSALRENDERDISABLE_MIX, FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS (both additive, SDK evidence).
- The object also emits selectany COMDATs for the inline Enter/Leave/GetSWOutputChannels and the static intMix (as the SDK Release object
  does for intMix); none is bound to a retail address.
