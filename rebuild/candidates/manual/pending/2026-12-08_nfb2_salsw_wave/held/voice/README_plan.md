# voice (NFB2, 2026-12-08): not started -- waits on buf (R-NFB2-1)

The three voice rows 0x00C5AF50 / 0x00C5B300 / 0x00C5B480 are themselves census users of the wave (U: 2,10 / 3,5,6 / 0,1,2,4,7,10,11):
buf cannot delete the g_mixRing / g_monoRing / CommitWrite / ClearChannel / DequeueNext / GetCurrentEntry / ReportQueueInfo / Resample
lines while they still emit those spellings. So buf and voice are ONE landing unit (stacked overlay), not two runs. H-NFB1-1 (StereoFilter
inline body -> declaration) and D-NFB1-1 (0x00C6B9A0, whose only caller is the ctor 0x00C5B1A0, a forced flip) belong to the same unit.
Under ruling R-NFB2-1 (b) instead, voice can go first alone: port the three rows onto engine/CSalSwBaseVoice.h and add the SDK alias
bindings (second names) for their callees; that frees B's 0x00C5B7C0 (its 3 voice RELOC_NAME warnings clear; GetDesc stays accepted).
