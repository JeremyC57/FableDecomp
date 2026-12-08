# Overlay for row 0x00C5E4E0 (copied from the current repo headers; pin_asserts: nothing to pin)
- engine/CSalOutputKS.h (touches A-area header, CSal*): add-only opt-in FABLE_RETAIL_CSALFILE_CREATE. It declares the CreateFileA import
  (extern "C" dllimport) and adds the inline CSalFile::Create(pName, dwAccess, dwShare, pSecurity, dwCreate, dwFlags, hTemplate)
  { m_hDevice = CreateFileA(...); return IsOpen(); } and IsOpen() const { return m_hDevice != (HANDLE)-1; }. Source: GameCODA 2.10
  CODAApi.lib Release/SalOutputKS.obj (COMDAT bodies) + CODAApiDbg.lib CodeView names. No layout change.
- engine/KernelStreaming.h, CodaEnvironment.h, CCodaObjectBase.h, CodaMemory.h, EAX40.h, CImaAdpcmCodec.h: unchanged copies (cmp identical),
  present only because a bare-name include that does not resolve under the overlay makes cl.exe hang.
