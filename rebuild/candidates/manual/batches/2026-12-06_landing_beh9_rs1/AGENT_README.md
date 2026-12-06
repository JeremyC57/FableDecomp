# runs/rs1 -- 13 PRIORITY beh8 slot-method respells (agent BEH9, worktree wt_BEH9 = landing_beh8_b1 HEAD)

Rows (rows.txt): 0x0093D030 ButterflyWander::Update, 0x00954470 MazeRangedCombat::IsRunnable, 0x0092B3E0 SkillPractice::PracticeSkills,
0x00911F80 FireflyWander::Update, 0x00911F20 FireflyWander::Initialise, GameMaster 0x0094C7B0 OnActivate / 0x0094C850 InitCreaturePosition /
0x0094CB40 GetSeat / 0x0094C7D0 ChooseAction, PodiumEmoteNeutral 0x0096F570 UpdateLeaf / 0x0096F490 InitLeaf, 0x00938ED0 MinionSitAtHome::
IsStateGroupStillValid, 0x0096D260 EatAtTavern::GetBuilding. RESULTS.tsv has old -> new per row. Every new spelling: Ego_r + FableWin (pdbq.sh), and the
retail vftable slot holding the address (RTTI, tools/vft.py) is cited in each row's `// Respell` line.

Edits (row-local models only; no shared header touched): the declaration becomes `virtual` with the PDB access / const / return type.
- Pad-modelled classes with no vptr (0x0094C7B0, 0x0096F490, 0x00938ED0): the vptr takes the first 4 pad bytes (members keep their offsets);
  0x00938ED0 gives its empty local base a never-called `virtual void v00()` so the vptr sits at +0 (empty-base placement otherwise moves `this` +4),
  and returns through `if (...) return true; return false;` (a bool expression return emits xor/setle cl; retail's cmp/setle al needs the if form).
- 0x0094C850 / 0x0094CB40 derive from engine/CAIStateGroupBase.h, whose default branch flattens the vptr into data: they now define
  FABLE_RETAIL_CAISTATEGROUPBASE (+ _MEMBERS; 0x0094CB40 also FABLE_RETAIL_CCHARSTRING before it, the base header includes fable_string.h).
- 0x00911F20: `typedef long EScriptAIPriority` -> `enum EScriptAIPriority { }` and both Initialise virtual; the base call now references
  0x008FCEC0's own self spelling `?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z`
  (was the QAE / JJ stand-in; the PDB line already in reloc_bindings, witness 0x009580D0).
- 0x0094C7D0: returns bool (`return` of the GoToPub::ChooseAction call; same jmp).

## Gates
| gate | result |
|---|---|
| objsec (nf314) HEAD obj vs new obj, rename self old->new (+ the 0x00911F20 callee rename) | ALL_EQ x13 (every non-debug section, bytes + relocations) |
| vland --recheck-landed, LANDVERIFY_STRICT_LEAF=1, non-strict headers (vland_new.log) | 11 RELOCATION_MATCH + 2 MATCH, test PASS x13; WARNs = HEAD's kinds (SHARED_HEADER_AVAILABLE, RELOC_NAME) |
| pk_all --leaf=<new self> (PK_new.tsv) | 0 NEQ except 0x0094CB40's 2 (??1?$CStlList<CThing*>, ??_G CIntelligentPointer<CThingObject>), identical in the HEAD object |
| table | no reloc_bindings line names any old or new self spelling; no landed source names an old spelling (grep): TABLE_CHANGES.tsv empty |
| tests | unchanged (each test carries its own model copy) |
| land_check pre | not run as a whole (it grades from /home/user/FableDecomp). By hand: screen OK (no .obj / oracle / >400 KB / hex dumps; objects and oracles moved out); stale: orig/ == repo HEAD for all 13; **holds: T3_PORT_QUEUE nf293 names 0x0092B3E0 (unit column, binder of 0x008D5110), nf305 names 0x0094C850 (binder of 0x00665DF0), nf423 names 0x0094C850 (column 2)**. The respell does not touch those call sites (objsec ALL_EQ): release (--release-t3) or hold those two. |
| tracker dry run / EXPECTED_MOVES | not run (BEH9 did not run naming_status); each row should move to agree_pdb |

Unblocks (BEST AFTER): FireflyWander 0x008FF80E, ButterflyWander 0x00902318, MazeRangedCombat 0x009026E7, PodiumEmoteNeutral 0x00902E3B,
MinionSitAtHome 0x009021F9, SkillPractice 0x00901DC5 (needs 0x0092B3E0 released), GameMaster 0x009025C7 (needs 0x0094C850 released);
EatAtTavern 0x00902C83 still needs 0x0096C870.
Not in this run (scratch/rs1/held_*.cpp): 0x009429C0 WorkAtSchool::InitCreaturePosition (PDB bool return gives `mov al,1`, 3 bytes shorter than
retail's `mov eax,1` / `xor eax,eax`; HEAD's `long` matches).
- Row notes corrected after gating (comments only; objects unchanged): the 7 rows whose edit was more than a declaration now say what changed.
