# Landing BEH9 rs1 (2026-12-06): 11 slot-method respells (PRIORITY beh8)

Agent BEH9's run (13 rows); the coordinator landed 11 with land_check pre / land / post (pk, tracker, witness): REPORT_pre.md,
REPORT_land.md, REPORT_post.md. Each new spelling is in Ego_r + FableWin at its retail vftable slot; HEAD vs new objects ALL_EQ once the self
is renamed. Tracker: exactly the 11 expected moves (rtti_identified -> agree_pdb), agree_pdb 33,386 -> 33,397. No table change.

Rows: 0x0093D030 ButterflyWander::Update, 0x00954470 MazeRangedCombat::IsRunnable, 0x00911F80 / 0x00911F20 FireflyWander Update /
Initialise, GameMaster 0x0094C7B0 OnActivate / 0x0094CB40 GetSeat / 0x0094C7D0 ChooseAction, PodiumEmoteNeutral 0x0096F570 UpdateLeaf /
0x0096F490 InitLeaf, 0x00938ED0 MinionSitAtHome::IsStateGroupStillValid, 0x0096D260 EatAtTavern::GetBuilding.

## Rulings
- **Ruling 3 (BEH9's question): the T3-reserved rows are held.** 0x0092B3E0 (T3 nf293, a binder of the 0x008D5110 ctor port) and
  0x0094C850 (T3 nf305 / nf423) were left out of the run rather than released with `--release-t3`: those T3 lines describe call-site ports
  inside the rows, which a self respell does not do, and releasing would close them unported. Each respell rides its T3 port.
  SkillPractice 0x00901DC5 and GameMaster 0x009025C7 Allocs wait on them.
- pk: 0x0094CB40's two NEQ lines (`??1?$CStlList<CThing*>`, `??_G CIntelligentPointer<CThingObject>`) are identical in HEAD's object (debt,
  RN564-2), so not worse.
- Witness: the derived add file (2 lines) would make `?v00@CBaseIntelligentPointer@@UAEXXZ` multi-target; that name is the made-up v00 debt
  (HANDOFF), so the file is **not applied**.

## Correction (coordinator, 2026-12-06, at the BEH10 landing): three rows broke R522-7
R522-7 (RULES_DIGEST): a respell inside a row-local model may change name, access and qualifiers only; a new vfptr, member or layout change
is a port onto the shared header. Three rs1 rows gave a pad-modelled row-local class a vptr: **0x0094C7B0** GameMaster::OnActivate,
**0x0096F490** PodiumEmoteNeutral::InitLeaf and **0x00938ED0** MinionSitAtHome::IsStateGroupStillValid; 0x00938ED0 also gave its empty
local base a made-up `virtual void v00()`. The coordinator missed this at landing; it is an error, **not a precedent**. The objects were
ALL_EQ to HEAD under the rename, so no wrong bytes shipped, and a revert would cascade (b3's 0x009021F9 / 0x00902E3B bind rs1's spellings).
Fix forward: the three rows are T3_PORT_QUEUE lines (`beh9rs1-R522-7`, port onto the engine headers' virtual models; the `v00` goes with
0x00938ED0's port, and if that port does not match in one attempt, 0x00938ED0 and 0x009021F9 are backed out together).
