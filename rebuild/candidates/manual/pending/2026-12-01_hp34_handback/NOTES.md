# HP34 notes (2026-12-01)

**Stopped unprobed: item 3 (0x00909BA0 / 0x009064B0, RULINGS RHP34-3: the Reset stand-in has two more emitters) and item 4 (NF562-1,
RHP34-4).** 0x00A00940 is ready pending RHP34-1 (default held).

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP34 (A below). Lock owner HP34.
Tools: HP33's tools/ copied (agentHP33 -> agentHP34, HP34_TOKEN_, W501_OWNER=HP34); new job_h1.sh / job_h2.sh (gates); job_ng.sh loops over work/ALL.txt.

## HEAD
Design only until the coordinator's "HEAD moved" (HP33 landed, 0ad48190b1). After it: locks taken (marker absent), every HEADERS/ file
rebuilt as the post-landing repo file plus the insertion (diff: 0 removed lines before pinning; work/base copies cmp-equal to the repo at
the end), tracker base read agree_pdb 32,611 (REPO_STABLE before and after every tracker run), overlap with NF563 / NF564 POOL / LOCKS checked
(0x00A00940 / 0x00B481E0 were NF563's, released by NF563 and routed here).

## Headers (HEADERS.diff: 29 added lines, 4 changed: the CDriveManager.h FABLE_STATIC_ASSERTs pinned by pin_asserts.py)
| header | opt-in (new) | what |
|---|---|---|
| engine/CBankStateBlock.h | FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (`#elif` after PASS29) | protected CalcCRC(void*, unsigned long) declaration (FableWin, one PDB; 0x00A00950) |
| engine/CEngineLightingManager.h | FABLE_RETAIL_CENGINELIGHTINGMANAGER_ADDSPOTLIGHTPRIMITIVE | AddLightPrimitive(const CEngineInternalPrimitiveShadowedSpotLight&) declaration (Ego_r + FableWin; 0x00B480E0) |
| engine/CTCOpinionSource.h | FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED | PostVirtualDeed(EOpinionDeedType, float) declaration (Ego_r + FableWin; 0x007712F0) |
| engine/CDriveManager.h | FABLE_RETAIL_CDRIVEMANAGER_INITIALISE | forward `enum ESystemCode;` + Initialise(CSystemManager*) declaration in the flat class (Ego_r + FableWin; 0x009E4AD0) |
pin_asserts: the CDriveManager.h insertion shifted four FABLE_STATIC_ASSERT lines; they are respelled FABLE_STATIC_ASSERT_AT(<HEAD line>) so every
includer's preprocessed text is unchanged (equiv real 0). Before pinning equiv real flagged 7 rows, all static-assert typedef names only
(evidence/equiv/pre_pin). No __asm / naked / _emit.

## Rows (UNITS/hp34_r1, 8 rows; units: 007712f0 + 0089c560, 00834cd0 + 008350d0, the rest one per row)
- 0x00A00940 (F563-2), 0x00B481E0 (F563-3): NF563's drafts unchanged; first probe RELOCATION_MATCH.
- 0x007712F0 + 0x0089C560 (F562-1 / F560-3): see ITEM_YIELD.
- 0x00834CD0 + 0x008350D0 (item 5): census of ??_GCAnimFilterAnyGroup emitters (all 15 source files naming the class; 11 objects emit it):
  10 EQ at 0x00834CD0, HEAD 0x008350D0 NEQ (30 bytes, out-of-line ~CAnimFilterBase in its row-local model) -> 0x008350D0 joins (RHP11-4;
  RULINGS RHP34-2). New 0x008350D0 copy EQ (pk --addrs).
- 0x0089CD70 (item 6): engine CThing GetTC; gained pick-any copies: LowerBound EQ at 0x0040F020 (leaf y; ADDR_CONFLICT(EQ) at 0x006804C0,
  the nf435 split), bitset test EQ 0x00410DE0, HasTC EQ 0x004118C0, the rest NOADDR leaf n reach n.
- 0x009E4AD0 (F562-2): see ITEM_YIELD.

## Gates (evidence/; copied into UNITS/hp34_r1/evidence)
- grade_src / vland HEAD v new (g1; summaries and per-row WARN lines in evidence/vland): all 8 RELOCATION_MATCH / MATCH both sides; leaf raw-equal (objcmp). Strict: 0x00B481E0,
  0x007712F0, 0x00834CD0, 0x008350D0, 0x0089CD70 HEADER_POLICY -> PASS; 0x00A00940, 0x009E4AD0 PASS both; 0x0089C560 HEADER_POLICY both,
  WARN 2 = 2 (DEBT). Non-strict PASS all. 0x009E4AD0 regraded after pinning (MATCH all four grades).
- .drectve EQUAL all 8. name_gate: every row better (FAIL 3/3/4/1/2/2 -> PASS; 0x0089C560 13 -> 5; 0x0089CD70 3 -> 1).
- pk_all --leaf both sides: no leafref NEQ; gained copies EQ or leaf n reach n (R524-1); ??_GCAnimFilterBase NEQ at 0x00429A45 leaf n reach n = DEBT.
- Layout gate (R484-1, clang): evidence/layout/LAYMOVE.tsv: every field the HEAD body read sits at the same offset in the header class
  (007712f0 x3, 00a00940, 00b481e0, 0089cd70 x2, 009e4ad0, 0089c560 PImp +4 = CScriptThing PImp +4 read from the dump); 00834cd0 / 008350d0 vfptr only, sizeof 4.
- Definer link (EXPECT stated first, evidence/link): unit 0 -> 0 added; control (+ copies of the new 0x007712F0 / 0x009E4AD0 objects) exactly
  the 2 stated NEWDUPs. The sets include the HEAD objects of 0x0040F020, 0x006804C0, 0x00410DE0 (selves of symbols 0x0089CD70 gains).
- ??_7 (evidence/vt7, evidence/slots): RHP10-7 probe (FableVt7Probe) 3 slots = retail, control without Clone turns slot 1 to _purecall. New
  ??_7CAnimFilterAnyGroup / ??_7CAnimFilterBase slot targets = retail; the form ten landed emitters already link.
- Equiv over the includer closure (hclosure on the overlay mirror; 109 rows): real 0; token 106 flagged; 3 unflagged (0x009FCEF0, 0x009FEBC0,
  0x00A013D0) include CGraphicBankStateBlock.h without FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK, so CBankStateBlock.h is not included (NOT_INCLUDED).
  Note: hclosure on a mirror whose engine/ is a directory symlink finds no header-to-header edges (os.walk does not follow it); use the overlay mirror.
- Callee pairs: changed only 0x00A00940 (-> CalcCRC, added), 0x0089C560 (-> PostVirtualDeed, added), plus 0x008350D0's ??_E slot (added).
- Table: UNITS/hp34_r1/TABLE_CHANGES.tsv (2 deletes, 3 adds), apply_table --dry: misses 0, multi-target 21 = 21. HAND: none.
- Old-spelling census (evidence/census/old_spelling_text_census.txt): each dropped stand-in spelled only by its own row's HEAD source and
  self-contained test. ??_GCAnimFilterBase stays (other emitters; selves 0x0041CCE4 / 0x00429A45).
- New-spelling census: ??_GCAnimFilterAnyGroup recompiled at HEAD after the landing (13 other rows naming the class; evidence/census/ANYG_SUMMARY.txt);
  CalcCRC: one landed pick-any copy (0x00A25040, PASS29 inline) NEQ -> RHP34-1; the five declaration-only selves (PostVirtualDeed,
  CDriveManager::Initialise, EntityPostOpinionDeedToAll, CreateCRC, RenderPrimitive): no second definer (evidence/census/new_spelling_census.txt).
- Closure cross-check: a grep of the real rebuild/include finds only CGraphicBankStateBlock.h / CMeshBankStateBlock.h / CWADBankStateBlock.h
  including an edited header (no second level); a grep of rebuild/src + tests gives 108 rows, all inside the 109-row hclosure set.
- Tracker (base_r1 v u_r1b, catalog lines first, slot pairs given as the unit's bindings): agree_pdb 32,611 -> 32,616 (+5), 0x007712F0
  SPLIT_CLOSED, 0x009E4AD0 and 0x00A00950 split_unknown -> split_fixable at the same spelling count (narrowings), 0 NEW_SPLIT
  (EXPECT_trk.txt met except 0x00A00950's status label: split_fixable, not split_unknown, at the same 5 spellings). u_r1 (slot add as table_add only) dropped the slot-witnessed ??R line in the sandbox; u_r1b is the right model.
- Hash-keyed lists: 0 hits. T3: T3_PULL.tsv (18 lines: 2 close, the rest pull_and_restore), T3_CLOSED.tsv (1827, 2966).
- Includers per edited header: evidence/includers/<Header>.txt (CBankStateBlock 14, CEngineLightingManager 79, CTCOpinionSource 9, CDriveManager 7).

## Items added mid-round (coordinator, NF564 hand-back)
- F564-4 / F564-1 / F564-2 arrived while NF564 B1's LANDING_IN_PROGRESS marker was up; no lock or screening compile was allowed, and the
  marker was still up when this hand-back was written. F564-1 is designed (evidence/r2_design: header diff + row draft, not compiled);
  F564-4 / F564-2 not started (see ITEM_YIELD).
- Post-landing checks not rerun (marker up at hand-back): cmp of UNITS/hp34_r1/orig and work/base headers against the repo, apply_table --dry
  and the tracker base after NF564 B1 lands. The AnyGroup census objects (job_h3) were compiled from repo sources while the marker was up;
  their sources are not in NF564's pool. name_gate for 0x009E4AD0 ran before the CDriveManager.h assert pinning (pinning changes only
  typedef names; its four vland grades were rerun after it: MATCH).

## Follow-ups
- F-HP34-1: 0x0089C560 engine form (as 0x0089CD70; TCI 81 / 80 GetTC, engine/CTCHeroOpinionDeedLog.h) retires its WARN 2.
- F-HP34-2: 0x00A00950 self -> ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z with 0x00A25040 moved off the PASS29 inline copy, and the three
  ?Helper@C*BankStateBlock callers respelled (NAME_FIXES).
- F-HP34-3: 0x00429A45 -> ??_GCAnimFilterNoGroup@@UAEPAXI@Z (NAME_FIXES), census of NoGroup emitters first.
- F-HP34-4: 0x009A6610's CDriveManager::Initialise binding to the PDB spelling (FABLE_RETAIL_CDRIVEMANAGER_INITIALISE).
- Item 3 after RHP34-3; item 4 after RHP34-4; F559-6 needs a fable_containers.h opt-in (whole-tree closure).

## Departures
- One `sleep 0` was written in a status check (the rules forbid even that); no wait resulted. One unquoted heredoc expanded two backtick
  spans and a `$` in NAME_FIXES / RULINGS_NEEDED; both lines were repaired. Otherwise: no git, no .git read, no rm, nothing written outside A,
  every grade under timeout 900, one heavy job at a time, long jobs through run_in_background.
