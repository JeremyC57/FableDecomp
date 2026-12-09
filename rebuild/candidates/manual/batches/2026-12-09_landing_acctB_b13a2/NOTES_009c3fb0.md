# 0x009C3FB0 CFileInstaller::ProcessActiveFileForWrite -- B13A run 2

## Lessons that apply (read first)
- Port local-model drafts onto the shared headers before anything else: the shared header carries retail's `volatile`
  ExitThread, which is the dead `mov al,[eax+7Ah]` the local model could not produce (hand245 measured that hunk too).
- Copy the sibling TU's opt-in set (0x009C3C20 / 0x009C53A0) and their same-TU inline SetDirtyDiscError text verbatim.
- Write FableWin's statement order and accessors (fw_pw.txt): the record's chunk (pwrite->PBufferChunk) feeds memcpy and
  FreeBuffer, the length goes through GFAlign.

## What made it match (symptom -> source form)
- Baseline (local model) DIFFER(358v359), 9 hunks: register colouring of the CPendingWrite copy (eax vs ecx), the memset zero
  register, the lea operands, and the missing dead ExitThread load.
- s1 (RELOCATION_MATCH, grade 2): shared headers (engine/CFileInstaller.h, engine/CCriticalSectionLock.h), the sibling opt-ins plus
  the existing FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27 for SetEvent / WriteFileEx, a NEW overlay opt-in
  FABLE_RETAIL_CFILEINSTALLER_CACTIVEWRITE_CTOR (FableWin 0x030495B0 body), and FableWin's text: `new CActiveWrite(this, file,
  write.PBufferChunk)`, `GFAlign(write.WriteLength, MinWriteSize)` (FableWin 0x01CCA800 body), memcpy / FreeBuffer through the
  record's chunk, same-TU inline FreeBuffer (landed 0x009C3330 body) and SetDirtyDiscError (sibling text).
- No fitted or inferred form was needed.

## Checks
- vt.py PASS (real row object; 11 hand cases + 3000 random); three model mutants FAIL (mut/).
- addmatch.py: payload rows ['009c3fb0'], oracle 359 bytes.
- Strict vland: `009c3fb0 RELOCATION_MATCH PASS`, no WARN / RELOC_ / NOT_GENUINE lines.
- Pick-any (both tools): 3 EQ (list iterator ctor 0x0041C780, FreeBuffer 0x009C3330, SetDirtyDiscError 0x009C3530), no NEQ.

## Doubts
- GFAlign is defined in the row TU (no shared header declares it; FableWin.pdb names it, one PDB set); a later shared home
  (a GF math header) should take it.
- Ctor parameter names and locals are descriptive (Ego_d locals not looked up for this function).
