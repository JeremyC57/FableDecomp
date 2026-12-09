# NFB34 notes (2026-12-09, account A, naming lane; successor of NFB33)

## Done (scope item 1 of BRIEF_NFB34: all handed back by message)
State of the main checkout when I stopped (files, no git): batches/2026-12-09_landing_nfb34_d70 and _q2 exist and main's four row sources
are byte-equal to my runs' rows; rvb, rel and ip are not landed (their sources on main still equal the worktree's); main's
engine/CSalOpenAL.h is byte-equal to the worktree's, so run rel's header applies as built; no LANDING_IN_PROGRESS file.
Five closed runs on base wt_BEH69 = main 1ba66c6999, independent of each other (no stack):
| run | rows | header | tables | tracker |
|---|---|---|---|---|
| d70 | 0x00C56D70 | - | delete ?g_eaxSourcePropertySetGuid_012beea0 | 012beea0 split_unknown -> agree_unverified |
| q2  | 0x00C57AF0, 0x00C57B60, 0x00C57C90 | - | - | - |
| rvb | 0x00C71820, 0x00C71CF0 | - | delete ?g_pfnEAXSet_0143bea0 | 0143bea0 standin -> None |
| rel | 0x00C72620 | engine/CSalOpenAL.h +11 (FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE) | - | - |
| ip  | 0x00C72AF0 | - | rewitness ?g_AudioContext@@3UCAudioContext@@A 00c72af0 -> 00c57460 | - |
No self changed in any run; every row is a caller port off the row-local CAudioContext model (or, d70, a datum respell).
Control before trusting sdkcmp2: SourceStop 0x00C57640 = 75 / 75 bytes, 27 / 27 instructions, 0 structural (reproduced on NFB33's objects).

## Not done
- 0x00C880A0 (last compiled binder of the stand-in outside the create unit; defines it as a row-local inline).
- DS output cut (scope 2): nothing built. Pre-flight done: callers, ownership, SDK CodeView layout (stage/evidence/DS_CUT_*.txt,
  SDK_CSALOUTPUT_DS_MEMBERS.txt). The cut is 18 rows, not 17 (caller 0x00C3EC80, T3 hold rename2).
- 0x00C4E1B0 class port (scope 3) and scope 3 of BRIEF_NFB26: not started.

## Verified v inferred
Verified (compiled, graded or compared by a tool; file in each run's evidence/): every line of each GATES.txt; the compiled census of
the stand-in binder (84 sources); the rewitness target (compiled, relocations read); the SDK CodeView member lists of CSalOutput /
CSalOutputDs / CSalOutputDsReverb; the caller sites of the DS rows; that the funclet row 0x01216730
compiled the new parent in the after sandbox (kept object defines ?EAX3SetGlobal@CSalOpenAL); the retail member order of CSalOutputDs
(displacement pairs of five SDK-identical bodies, stage/evidence/DS_LAYOUT_DIFFS.txt).
Inferred: that the ACCTB hit on 0x00C72AF0 is a mention (my reading of B's text); that retail's source called EAX3SetGlobal in 0x00C71820 / 0x00C71CF0
(bytes only); that the def76 landings on main do not touch my gates (line compare of the tables, gates not rerun on the moved main);
that engine/CSalOutputDs.h with that member order compiles to the retail bytes (no header written).

## Rules kept
No git (land_check through shim/). Nothing written outside $S/w23/agentNFB34. No row of UNMATCHED_ROWS.tsv, B's pool or an acctB batch
touched. agentNFB33, wt_T1B2 and agentDEF76 untouched. No __asm / naked / _emit. No action was refused by a permission check.
