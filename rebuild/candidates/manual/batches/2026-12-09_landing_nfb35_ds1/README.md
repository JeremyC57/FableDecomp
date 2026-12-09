# Landing nfb35_ds1 (2026-12-09, account A, agent NFB35): DS output cut 1 of 3

Eight rows on a NEW header, engine/CSalOutputDs.h (GameCODA `CSalOutputDs`, deriving from B's CSalOutput; B's engine/CSalOutputKS.h is
included unchanged, no existing header changes). Retail member order (m_pDsBuffer +4, m_pDs +8, m_outputOffset +0xC, m_outputBufferSize
+0x10, m_outputFrameSize +0x14) differs from the SDK and is proven by compile: these 8 rows and the 10 of the next two cuts reproduce the
retail bytes on this one file.
- Selves (SDK names, one source, descriptive lines): 0x00C56F70 Create, 0x00C57010 Release, 0x00C57040 ReleaseBuffer, 0x00C57070
  FrameIsReady, 0x00C570D0 FrameLock, 0x00C57110 FrameUnlock, 0x00C56D50 GetMinBufferSamples (an SDK in-class inline, defined out of line
  by the row: same symbol and bytes). 0x00C53260 keeps its self.
- RN-NFB35-1 (coordinator): accepted. 0x00C53260 is A's (clean of B's lists) and was the one binder of the C++-linkage stand-in spellings of
  CLSID_DirectSound / IID_IDirectSound; its two extern lines move to the dsound.h C spellings the SDK-form Create binds (datum respell, as
  nfb34 d70). Table: 2 deletes, 2 adds.
- RN-NFB33-4: B never answered; B's branch was checked at landing and has no file named CSalOutputDs.h (nor does main).
- descriptive_names: 6 existing lines replaced by address, 3 added (7 rows one-source:gamecoda-sdk, 2 data one-source:sdk).
- Tracker: 00c56d50, 00c57010, 00c57040 standin -> agree_descriptive.
- Re-check note from the agent: relsym in its sandbox read the two C spellings as unbound because the worktree table lacked them.
