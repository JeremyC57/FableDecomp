# 2026-12-21: is every needed function matched? (session on `FullDecomp-B`, owner request)

**Update 2026-12-22:** the owner approved the helper for 0x00EE91E0 and its eight companion rows, and the kit (B_SPEECH_1) is in the landing queue. Both PDBs place the two script classes and
`CScriptInfoManager::RegisterScripts`, which takes both factory addresses, in one object (`register_scripts.obj`); see EXTRA_RULES, last section.

Owner: "Add the 42 stubs, then Let's make sure that all code that is needed has been matched." Base: `FullDecomp` 976fe95012.
"Needed" means reachable from the entry point, a pointer in data or the EH tables (`tools/function_partition.py`, "referenced").

**Answer.** One needed function is not landed: **0x00EE91E0** `NScript::CGlobal_DebugCycleThroughSpeechScript::Main` (613 bytes). Its saved
source (`rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/rows/00ee91e0/`) grades RELOCATION_MATCH + test PASS on today's
tree, but stays out under the owner's object-mode hold: without the helper that names the Trophy Dealer factory it is 565v613, and landing it
would define `CV_TrophyDealerScript::Alloc` twice. Fourteen landed string getters match but type in their global's address (`baked_address`).

## Changed
- **42 catalog lines.** 41 DirectShow base-class stubs and `_matherr` 0x00401374 had a build entry but no catalog or manifest row. All 42
  prove with `lib_verify.py`.
- **Two needed functions were missing and are landed (MATCH, 3 bytes each):** 0x00418F47 `boost::scoped_ptr<CWorld>::get` and 0x00564B80
  `boost::scoped_ptr<LHNetworkLib::LHHttp2>::get`. Their only use is scoped_ptr's safe-bool (`test edx, offset get`), an operand form the
  scan did not read. The scan now reads it; all other starts are unchanged, and 0x0040D870 and 0x009C1220 (both landed) also turn referenced.
- **0x004175E5** `CMainGameComponent::Shutdown` used made-up names for that member: +0x24 is `scoped_ptr<CWorld> PWorld` (Ego_r.pdb), and
  vtable 0x012390F0 slot 10 is `CWorld::Uninitialise` 0x004A2E90.
- **0x007E2A60** `CTCFineDialogue::GlobalUpdate` matches again (it had been landed but DIFFER, four bytes, since wf22). Locals take their
  Ego_r.pdb names and order. The assert-name change on hold in the ROADMAP is no longer needed for it.
- **0x009051D0** `CActionFollowCreature::GetActionName` spells its literal and uses the shared class header (was `baked_string`, now genuine).
- `rebuild/manifest/function_partition/` regenerated (it was from 2026-12-04, with 1,336 needed functions still listed as missing).

## What the scan still lists as incomplete, and why it is not missing code
- 0x004D0055, 0x004FFF1A, 0x00534B4E, 0x00710137, 0x008B00AE, 0x0099FF80, 0x00B20090, 0x00BFF000: text and table numbers in data whose bytes look like a
  code pointer; each lands in the middle of an unreferenced function (or, for 0x00BFF000, in a data table).
- 66 PARTIAL functions: the uncovered bytes are padding, or (12 of them) small unreferenced functions the scan joined to the one before. No
  call, jump or pointer anywhere in the image reaches a start of one.
- 811 `__ehhandler` thunks (10 bytes, no row of their own): all have the standard form and a landed parent.
- 9 import thunks without a row: unreferenced.

## Library rows
All 498 `toolchain_library` rows are accounted for: 407 prove with `lib_verify.py`, once the WinDDK `wnet` headers, the vendor trees of
`fetch_vendor_libs.py` and the GameCODA 2.10 library are present; the other 91 are import thunks, checked against the exe's import table.

## Full regrade
All 58,953 rows landed at 976fe95012 were compiled and compared with the retail bytes again (`census/drv.py`, four workers, 67 minutes):
46,259 RELOCATION_MATCH, 12,186 MATCH, 498 library stubs (proved as above), 1 DIFFER (0x007E2A60, fixed here) and 9 that need the VS 2003
headers (`FABLE_VC71_VS2003`). Those 9 were graded afterwards with the headers fetched: all match and pass their tests. The rows changed or
added here were graded separately with their tests: all match and pass. The regrade compares bytes; it does not rerun every row's test.

## Not needed, not done
44,948 unreferenced functions (922 KB) have no matching source: deferred by the owner on 2026-12-18 (ROADMAP).
