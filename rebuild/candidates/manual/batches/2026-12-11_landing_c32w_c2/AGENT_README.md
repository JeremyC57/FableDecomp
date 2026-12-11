# C32W run c2: six new rows from Codex pass 32 bucket A, cleared of LNK2005 by the owner units h5 / h9 / h10 / h11 / h13

Rows: 0x009FB110 CTexture::SaveToDataStream, 0x00A68690 CVolumeTexture::InitialiseSlicesFromTextureList, 0x00A68DE0
CVolumeTexture::LoadFromDataStream, 0x00871A80 NCreatureAction::CActionEventTriggerParticle::Dispatch, 0x007D2FF0
CTCTavernGameCoinGolf::FrameUpdate, 0x00DE4710 NScript::CQ_RansomVictimScript::DisappearFollowers. New rows: C32V run form (R56-2). BOUNDS.tsv: 0x00871CB0 (11 B) and 0x00A69180 (855 B), the code after 0x00871A80 / 0x00A68DE0 (C32V's ready lines).
0x00D67890 (CQ_GuildTrainingWoodsWillScript::Main) was gated in the same run and is **held** (vtgate2, see $A/HELD.tsv); its lines were moved
out to $A/held_runs/c2_00d67890/. The run-wide evidence files (GATES.txt, GRADE_*.txt, TRACKER_SIM.tsv) still show it; ignore its lines.

## Landing order
**Land after (or with)** `runs/h5_gfgettopbit`, `h9_getsubdef`, `h10_ctexture`, `h11_cvolume`, `h13_isvalid` (evidence/OWNER_DEPENDS.tsv:
row -> owner -> unit). Each row's pick-any header bodies clash (LNK2005) with the HEAD strong owners those units port.

## What changed against Codex's return
Sources unchanged. Tests unchanged except **0x007D2FF0**: its PASS line printed `007D2FF0_TEST PASS` (upper case); C32V's override `ovr/007d2ff0_test.cpp` prints the repo-contract `007d2ff0_TEST PASS` (one line changed). MANIFEST_RELABEL.tsv: 0x00871A80's module gets its namespace. CATALOG_CHANGES.tsv: 0x007D2FF0 `/Gr`.

## Gates
- Grade RELOCATION_MATCH strict and non-strict on each row's own flags; test PASS (0x00DE4710 tests the header instance: R-HOSTMODEL).
- Purity genuine; no banned text. pk_all: 0 NEQ, 0 NEQ_AMBIG. Full-definer /FORCE link with the ported owners' new objects: 0 duplicates,
  every definer compiled (0x00CD319B / 0x00CD3699 do not regrade at HEAD (NO_SWEEP); their objects were compiled from the HEAD source for the
  link only). vtgate2 OK (0x00A68690); objcheck9 0 bad.
- Tracker (respell sim with all owner units): 5 self adds to agree_pdb (0x00DE4710 self unchanged), 0 new splits (EXPECTED_MOVES.tsv).
