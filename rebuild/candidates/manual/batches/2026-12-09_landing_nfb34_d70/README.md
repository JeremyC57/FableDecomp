# Landing nfb34_d70 (2026-12-09, account A, agent NFB34)

One row, self unchanged, bytes unchanged: 0x00C56D70 `?CreateLoopingBuffer@CDSoundStreamBuffer@@UAE_NK@Z`. It now binds 0x012BEEA0 as
`?SAL_EAX30_BufferProperties@@3U_GUID@@B` (the tabled SDK spelling, witness 0x00C880A0) instead of the stand-in byte array. Ends debt D-NFB31-1.
- Table: 1 delete (`?g_eaxSourcePropertySetGuid_012beea0@@3QBEB`). Tracker: 012beea0 split_unknown -> agree_unverified. No header change.
- Inherited: the row keeps its stand-in class and the stand-in callee `?CreateBuffer@CDSoundStreamBuffer` (0x00C57140); the DS output cut
  will touch it again. The test still uses the old array name inside itself.
