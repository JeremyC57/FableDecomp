# MCH_JAMES_1: CQ_HobbeCaveScript::CJames::Main 0x00D95910 (missing-code hold, solved)

The last Hobbe Cave script Main that no row reproduced. MC2 / MC2b held it after 13 attempts at DIFFER 6222 v 6238 (the handshake constant 3
in ebx at the handshake only, where retail keeps it in ebp across the whole guide loop); MCH added about 150 probes. The donor shows the cause.

| Address | Row | Grade (local) |
|---|---|---|
| 0x00D95910 | NScript::CQ_HobbeCaveScript::CJames::Main (entity vtable 0x012D5A1C slot 1) | RELOCATION_MATCH, 6238 bytes, test PASS |

## What made it match
- The FableWin Debug donor 0x037D0E10 calls `SetEntityAsRegionFollowing(hero, Me, true)` at the end of BOTH arms of the boy.IsAlive() if/else in the
  region-loaded block (0x037D25C7 and 0x037D26B6). Retail tail-merges the two calls into one, so MC2 had written one call after the if/else; that
  source builds the same code in the block but a different register allocation for the whole function (6222 bytes). With the donor's two calls the
  build is RELOCATION_MATCH: one change, bisected (h3b/e0 = MC2's near-miss + this change only, RELOCATION_MATCH).
- The other donor-fixed spellings (none changes the bytes): the waits as `while (!(condition))` (JA_WAIT_UNTIL; donor `sete` 0x037D30FB and `neg/sbb`
  0x037D13CF / 0x037D1A35 / 0x037D3F20 / 0x037D4202); the two final walks as the move-to-position block of the landed siblings 0x00E07640 / 0x00E055B0
  (donor 0x037D3DD0 / 0x037D40B4: range 0.0, `range + 2.0`, move type 1); the near / far arms in donor order (0x037D3381 / 0x037D338C).
  The hero-behind test stays the single x87 expression of the donor (0x037D32E4..0x037D3340) and of the landed 0x00E07640 / 0x00E0F8A0.
- Inline-budget levers (line 3 of the source): the CIsThingAlive temporary's dtor FABLE_FORCEINLINE under `#pragma inline_depth(1)` (retail 0x00D95954;
  the landed idiom of 0x00D93C30 / 0x00D92940) and the CSpawnedFunc1<CQ_HobbeCaveScript,CScriptThing> ctor FABLE_FORCEINLINE under
  `#pragma inline_depth(0)` (retail expands it at 0x00D95A83..0x00D95AA0 and calls the Par1 copy 0x004ABE90). No asm, no volatile.
- Existing opt-ins the source defines (lines 45-46), both with landed precedents: FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY (the ~CSpawnedFuncBase
  pick-any copy is not emitted; retail's is 76 bytes, this TU's 35; as 0x00D9D4F0 / 0x00D169E0) and FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
  (CSpawnedFunc1 slot 4 SuspendableProcess declared only, since retail expands the CScriptThing copy inline there; as 0x00DA7D30).
- Header: engine/CQ_HobbeCaveScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN (Ego_r.pdb CJames, 40 bytes:
  ParentClass, PMasterData, JamesHealthID, ShoutForHelp, ReachedGrannysHouse; private Main / Init / OnPredicateFail; pinned size assert 0x28). No
  existing line changes.

## Names
- Leaf in Ego_r.pdb 0x00DBE670 and FableWin.pdb 0x037D0E10. PDB spellings for the CJames members and the quest members (WaitForJamesReleased,
  BratReturned, NymphAngry, ReleaseBrat, DoneIntro, BratInCutscene, MissionSucceeded, HobbesToSpawn). Locals and the JA_ macro names are descriptive
  (the original script macros are in no PDB).
- NAME_FIXES (1): 0x00D97360, slot 4 of the CSpawnedFunc1<CQ_HobbeCaveScript,CScriptThing> vftable 0x012D613C, is landed as the placeholder
  `?Fire_CDispatcher_00d97360@CDispatcher_00d97360@@QAEXXZ`; FableWin.pdb 0x03B15CF0 spells it
  `?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@UAEXXZ` (one PDB). This kit's ??_7 refers to the PDB spelling,
  so the self row needs the respell at landing (left to the link-first track, as MC2_FO_1).

## Copies
- PK_DEBT (5): the four map<CCharString,STB> copies and ??_GCIsThingAlive, object-identical to the landed emitters 0x00D4A270 / 0x00DA71E0 (as
  MC2_NY_1 / MC2_GR_1). The gate also reads ??1CPredicateBase as booked emitter 0x00E799F0 IDENTICAL (debt-only).
- NOHOME_BOOK (1): ??_G CSpawnedFunc1<CQ_HobbeCaveScript,CScriptThing> as `addr:00d973a0` (slot 0 of 0x012D613C); the gate grades it EQ, reached.

## Vtable gate
- vtgate2 stops (GATE2 BAD) because the NScript classes and the CSpawnedFunc1 template have no RTTI, as MC2_NY_1. VT_ACCEPT.tsv records the verdict;
  logs/vt_00d95910.expected is the gate's output and logs/vtnortti_00d95910.txt the vtnortti read (CPredicateBase and the four engine tables OK;
  CIsThingAlive slot 2 BAD only for the booked 46-byte debt ??_G) plus a hand check of the CSpawnedFunc1 table 0x012D613C: 7 slots, all match.

## Retail bug
- None found.

## Landing
- Base commit: 5e4add26dc (origin/FullDecomp; logs/GATED_AT.txt). Gate: KIT_MCH_JAMES_1_GATES_PASS (logs/land_check.log).
- Queue subject: `land: MCH_JAMES_1, the Hobbe Cave boy James gets his main loop, 1 row (missing-code hold, kit MCH_JAMES_1)`
- Body: `Adds CQ_HobbeCaveScript::CJames::Main 0x00D95910 (Ego_r + FableWin; 6238 bytes): caged, James shouts for help and talks until the nymph frees him, follows the hero and then the Greatwood guide boy (calling the hero when he falls behind, answering the guide's handshake), plays the outro at Granny's house and walks off. RELOCATION_MATCH with a passing behaviour test. The hold (DIFFER 6222 v 6238, a register-allocation residue) came from one tail-merged statement: the FableWin donor calls SetEntityAsRegionFollowing in both arms of the region-loaded if/else, and retail's allocation follows from that source. engine/CQ_HobbeCaveScript.h gains the guarded CJames declarations.`
