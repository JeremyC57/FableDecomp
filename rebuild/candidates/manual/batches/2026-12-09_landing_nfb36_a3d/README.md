# Landing nfb36_a3d (2026-12-09, account A, agent NFB36): 0x00C880A0 to its GameCODA SDK name CSalOpenAL3DVoice::CalcParams

Two rows, bytes unchanged. 0x00C880A0's self goes from the style stand-in `?ApplyHardware@CAudioSource@@QAEXPAVCAudioObject@@K@Z` (row-local
CAudioSource / CAudioContext / g_AudioContext models) to `?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z`, a full port onto
engine/CSalOpenAL3DVoice.h, CCoda3DSource.h and CSalOpenAL.h (g_OpenAL). Its one binder 0x00C72E00 (self unchanged) now calls it. After this
run, 0x00C880A0 binds neither `?GetProcAddress@CAudioContext` nor `?g_AudioContext`; the remaining binders of that GetProcAddress are all in
the create unit (00c561f0, 00c55980, 00c562f0, 00c4d9b0, 00c568f0).
- Name: one source, the GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL3DVoice.obj (sdkcmp2 378/378 instructions, 0 structural differences);
  in no Fable PDB set, the FSE manifest or a retail string. descriptive_names: the old style line for 00c880a0 is removed and the new
  `one-source:gamecoda-sdk` line is added.
- Header: engine/CSalOpenAL.h (account B's header; B stopped 2026-12-09, so it is no longer reserved) gets one add-only, default-off block,
  `FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST`, inside B's `DIMENSION_PARAMS_PASS31` branch. Under it EAX3SetSource takes retail's
  (source, property) order, as the out-of-line copy 0x00C73380 does; B's line stays in the #else. ppid: every includer is the same with the
  macro off (PPID.txt).
- Table: 1 delete and 1 add (the self spelling of 0x00C880A0, witness 0x00C72E00). No catalog, hand table or T3 change.
- Tracker: no move (0x00C880A0 stays agree_descriptive).
- Ownership: 0x00C72E00 is in B's batch 2026-12-08_landing_acctB_b12b11; listed, not reserved (owner, 2026-12-09).
- Purity: 00c880a0 retail_asm on both sides (the level math is spelled on sal_round as retail inlines it); 00c72e00 genuine on both sides.
