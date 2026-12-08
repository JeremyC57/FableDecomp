# 00d67890 CQ_GuildTrainingWoodsWillScript::Main -- BLOCKED (pick-any copies from another object; ruling / object mode), B12A 2026-12-08, 1 grade
Regrade today: pending/2026-11-24_acctB_b24/held_needs_owner/00d67890.cpp with its private header hdr_b24/ (a FULL replacement of
engine/CQ_GuildTrainingWoodsWillScript.h, which HEAD now has as the NF436 model): RELOCATION_MATCH 3426.
Held copies (park50 verification.txt + today's objects): leaf-called ??1 vector<CScriptGameResourceObjectScriptedThingBase> 50 v 35
(0x00CD319B: retail calls __destroy_aux 0x00CD2725 /Gr + free) and map<CCharString,ScriptedThingBase>::operator[] 216 v retail
0x00CD3D2E; reach-only _M_erase 70, clear 51, insert 31, pair ctor 62, less 17, ~CSpawnedFuncBase 76; the row's own resize(size_type)
specialization 44 v 0x00CD3DA4; plus the RELOC_NAME on 0x00CD3CCB (label "CArray<pair<long>>::push_back"; NAME_FIXES in b24).
Witness search today (cmpcopy.py, $S/w22/b1208/00d2d1a0/tools): 15 landed objects using these types (00d5e0c0 00d647f0 00d55e90 00cbfb7d
00d5ae70 00d51520 00d52e90 00d50c60 00d58490 00d6d670 00e6da80 00eb3e40 00e16e00 00e17320 00d361f0). _M_erase 70 and clear 51 are
identical to 00d647f0 / 00d5e0c0 (debt); none of the 15 landed objects checked emits the 50-byte ~vector or the 216-byte operator[] (the file lists
were head-truncated; not exhaustive) (00cbfb7d: 38 / 119;
00d52e90 + 00d6d670: operator[] 257). So the 2026-11-24 identical-copy route does not apply to the two leaf-called copies.
Why not fixable in the row (b24 record): the same TU build gives ~vector<CScriptThing> EQ to retail 0x008AC970 (in-loop form, i.e. this
TU's configuration is retail's register_scripts.obj one); declaring __destroy_aux fastcall to get the 35-byte form breaks Main
(3521v3426). Retail's 0x00CD319B / 0x00CD3D2E are another object's COMDATs (the /Gr cutscene-macro TU) that the retail link picked.
The port onto the NF436 header is NOT done.
Needed: object mode / link-order ruling (same question as 0x00ED8680 ??1MovieBase 0x006E7B80), then a port of the row onto the NF436
header (additive opt-in instead of the b24 full replacement).
