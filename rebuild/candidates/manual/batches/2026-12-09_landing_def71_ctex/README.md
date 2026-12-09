# Landing def71_ctex (2026-12-09, account A, agent DEF71)

Three `CCountedPointer<CTexture>` stand-in selves respelt and ported onto engine/CCountedPointer.h (existing opt-ins only; no header or table change):
- 0x0042913A `?ShareData@CCPtr@@QAEXPAXPAJ@Z` -> `?ShareData@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@PAVCCPPointerInfo@@@Z`
  (FableWin only: one PDB, noted; backed by its callee 0x0041BB30 = ReleaseData<CTexture> and sole caller 0x00429A62 = operator=<CTexture>). RN70-1's queued respell.
- 0x005669C0 `?Reset@CCountedPointer_0041bd80@@QAEXPAX@Z` -> `?Reset@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@@Z`.
- 0x0041BD80 `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z` (the deleter Reset stores; its T3 `tracker` line is resolved and removed).
Each new self is the spelling the table already bound at its address.

Flag: five other rows still carry the generated self `@OnDie@4` (0x004A9B50 0x004A9B70 0x004BB990 0x00566150 0x009C1E70), not examined.
Inferred: no other T's ShareData is folded onto 0x0042913A.
