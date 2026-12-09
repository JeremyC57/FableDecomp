# Landing def72_chkdel (2026-12-09, account A, agent DEF72)

The last two rows with the generated self `@OnDie@4` (F-DEF71-1): 0x00566150 -> `??$checked_delete@VLHHttp2@LHNetworkLib@@@boost@@YIXPAVLHHttp2@LHNetworkLib@@@Z`
(on engine/LHHttp2.h) and 0x009C1E70 -> `??$checked_delete@VCVsyncCallbackTimer@@@boost@@YIXPAVCVsyncCallbackTimer@@@Z` (on
engine/CVsyncCallbackTimer.h). No header or table change; catalog Module `_global` -> `boost` for both (as the landed 0x00668ED0).
Tracker: both standin -> agree_pdb.
**One PDB**: both names are in FableWin.pdb only. Both functions are unreferenced in retail, so T is inferred from the destructor each body
calls (0x008410D0 ~LHHttp2, 0x009F7330 ~CVsyncCallbackTimer) plus FableWin naming exactly one instance per T.
Flag: 0x009F7330 is bound under two spellings (~CVsyncCallbackTimer and ~CDynamicTextureList) and has no self_symbols line; if the other
spelling wins, 0x009C1E70's T follows it.
