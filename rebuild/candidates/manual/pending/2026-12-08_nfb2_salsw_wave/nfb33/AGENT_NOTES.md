# NFB33 notes (2026-12-09, account A, naming lane; successor of NFB32)

## Done
1. Item 1 (check for run gpa): 16 landed binders of ?GetProcAddress@CAudioContext + 4 controls regraded read-only at HEAD. Non-strict:
   all RELOCATION_MATCH PASS. Strict: not all PASS (LEAF_MISMATCH from truncated leaf lines; one strict-headers WARN), none caused by
   run gpa. No run. stage/evidence/GPA_CALLERS_REGRADE.txt. Reported by message.
2. Item 2 (buffer / error unit): run buf, 17 rows, one run (the GetError / CheckError tie allows no smaller closed cut). Closed, all
   gates green, handed back by message. runs/buf/README.md, evidence/GATES.txt. Rulings RN-NFB33-1..3 open.
3. Item 3 (research): stage/evidence/SDK_SLOT_MEMBERS.tsv (68 data members of CSalOpenAL from the SDK Debug CodeView, with the retail
   differences) and SDK_CSALOPENAL_METHODS.tsv.
4. Item 4: research only. 0x012B8D98 = CSalOutputDsReverb, 0x012B8DF8 = CSalOutputDs (stage/evidence/DS_OUTPUT_CLASS_LEADS.tsv).
   Nothing built: 0x00C56D70, 0x00C4E1B0's class port and scope 3 of BRIEF_NFB26 are not started.

## Names (run buf)
SDK names (basis one-source:gamecoda-sdk; bodies 0 structural differences, bounded): GetError, CheckError, GenBuffers, DeleteBuffers,
BufferData, SourceI, GenSources, SourceQueueBuffers. SDK names with a differing body (1 structural): Suspend, Resume. Best guess, not
SDK: GetEnumValue (basis style). All 11 have DESCRIPTIVE_NAMES lines.

## Verified v inferred
Verified (compiled, graded or compared by a tool; file in evidence/): every gate in runs/buf/evidence/GATES.txt; the SDK member list
and offsets (CodeView dump); the bounded SDK body compares; the rewitness (0x00C55980 compiled: undefined symbol + REL32); the census.
Inferred: the retail offsets of SDK members above +0xEC that no landed row uses (+4 shift); the class identities of 0x012B8DF8 /
0x012B8D98 (body compares + slot order, nothing compiled); that the ownchk hits are mentions only (my reading of B's text); that the
def75 landings do not touch run buf's gates (file compares of header / sources / descriptive_names; tables compared by line, the
gates were not rerun on the moved main).

## Rules kept
No git (land_check through shim/). Nothing written outside $S/w23/agentNFB33. No row of UNMATCHED_ROWS.tsv, B's pool or an acctB batch
touched. agentNFB32, wt_T1B2 and agentDEF75 untouched. No __asm / naked / _emit. No action was refused by a permission check.

## State of main when I stopped (16:12 UTC, files of the main checkout, no git)
$S/LANDING_IN_PROGRESS exists; main's rebuild/include/engine/CSalOpenAL.h is byte-equal to runs/buf/HEADERS/engine/CSalOpenAL.h while main's
reloc_bindings.tsv still has the stand-in ?GetError@CAudioContext line and no ?GetError@CSalOpenAL line: run buf looks to be mid-landing
(inferred from those two compares). I did not touch runs/buf after that. Pending-dir check: F-NFB33-9.
