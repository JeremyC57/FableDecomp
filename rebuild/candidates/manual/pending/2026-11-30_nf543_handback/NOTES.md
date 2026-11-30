# NF543 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF543. Lock owner NF543.
Tools: NF542's tools/, hptools/, hp18tools/, tracker/ copied (agentNF542 -> agentNF543, W501_OWNER NF543). New: tools/closes543.py (does the
self respell alone close the address: every non-PDB spelling witnessed by the row only), tools/ed543.py (row edit helper), tools/probe543.sh
(HEAD / new objects + objcmp), tools/pdbsets543.py (PDB name-set membership), tools/job_setup543.sh, tools/job_cen2.sh, tools/chainA.sh.

## HEAD
- Reading only until "HEAD moved" (141f832f38, NF542 landed, agree_pdb 32,306). Marker checked absent before the base. base1 (work/trk/base1):
  REPO_STABLE, agree_pdb 32,306 = the coordinator's figure. addrs.tsv from base1's rec (tools/mkaddrs.py), inc_head / root_head rebuilt.
- 17:02 UTC: LANDING_IN_PROGRESS appeared while chainA (S1 gates) was in S1's name_gate (a name_gate read the table mid-write: TypeError).
  chainA stopped; every gate, the base and the orig/ copies are redone after the next "HEAD moved".
- Link EXPECT (written before chainD): S1 unit +0, control (plant of new 0x00F37390) +1 (its strong self); U2 unit +0, control (plant of new
  0x006619F0) +1 (its strong self); I2 unit +0 against HEAD (HEAD's two strong definers of the old 0x009BA110 spelling, 0x009BA110 / 0x009BA170,
  drop to one: possibly -1), control (plant of new 0x007AA840) +1: the anonymous helper ?Use@CTCAssassinRushEmit@?A0x...; FinishMove is pick-any (0).
- I2b link EXPECT (before chainE): unit +0; control (plant of new 0x007AA840) +1: the anonymous friend function ?EmitFinishMove@?A0x...; FinishMove pick-any (0).
- "HEAD moved" (51764edb08, NF541 landed, agree_pdb 32,329). Marker absent; every orig/ copy cmp-equal to the tree (none of NF541's changed
  spellings is in my rows); work cleared with clean.py; base1 re-taken (REPO_STABLE, agree_pdb 32,329 = the coordinator's figure), addrs.tsv /
  inc_head / root_head rebuilt; every gate below is on that base. At hand-back all 25 orig/ files are cmp-equal to the tree and no
  rebuild/include or rebuild/oracles file is newer than base1.

## Run dirs (24 rows, +23 agree_pdb expected, all full gates)
| run | item | rows | units |
|---|---|---|---|
| S1 | 1 (score 0, self-only close) | 0x00F37390 0x00445C30 0x009FD3F0 0x00A42FC0 0x00A762F0 0x004B4590 0x00705190 0x007B6750 0x00581E33 0x008640C0 0x008640F0 0x00663BA0 0x006C8DE0 0x00836DA0 0x0083EAA0 | own |
| U2 | 1 (binder unit) | 0x006619F0 + binder 0x007339E0 | 006619f0 |
| I2 | 2 (other text definers) | 0x007AA840 0x00680950 0x0066B300 0x009BA110 0x0065EE66 0x00771620 0x00AC2010 | own |
Held: held_rows/R3 (0x00449B40, item 3: NF543-1 / F543-2). Item 4: F543-1 (write-up, no probe: no header form fits).

## Item 1 (S1, U2)
- Pool: NF542's SCREEN_RANKED (275) minus NF542's 24 and NF541's locked addresses; closes543.py on base1: score 0 = 25 CLOSE + 3 BINDERS.
  15 probed (S1), 10 dropped on paper (evidence/item1_2_dispositions.tsv: nested enums R489-3, nested types, binders, type model).
  Score 1 (`virtual`, R520-2) and score 2 (class moves / type models, excluded by the brief) not probed.
- Edits: qualifier / access / pointer -> reference respells inside the row-local models, global enums from their own engine headers
  (ESurfaceMultisampleType.h, EGameAction.h, fable_ai_action_enums.h, LHNetworkTypes.h), return-type casts (GetNextCrate CThing*,
  GetBlankTexture const CTexture*), const_cast where a const PDB parameter feeds an unchanged row-local member (0x006C8DE0) or callee
  (0x00445C30: the CControlsMap lookups keep their table-bound spellings). 0x008640C0 / 0x008640F0 / 0x00771620: `return a && b;` keeps
  retail's `mov eax,1` / `xor eax,eax` (the if / return-true form gives `mov al,1`, 31 B). 0x00A762F0: the PDB's two float parameters make
  the row-local +0x10 / +0x14 words Ego_r's float MapWidth / MapHeight (layout DIFF in member type/name only, sizeof equal): contingent on NF543-2.
  0x00A42FC0: the forward-declared CLipSyncData takes its PDB name CLipSyncSampleData; its gained ??1?$CCountedPointer@VCLipSyncSampleData@@@@QAE@XZ
  (tabled at 0x006E46F0) reads EQ there.
- U2: 0x006619F0's only other binder 0x007339E0 (CTCCombat, unlocked) respelled with it; TABLE_CHANGES deletes the long-form line (the enum
  pair is already tabled under 0x008BF0F0, NF517). 0x007339E0's ?A0x data name follows the compile path, not the content
  (batches/U2/evidence/anon_hash.txt): calleegate's one FAIL on 0x007339E0 is that path artefact (?A0x57e95422 in the gate's compile dir v
  the tabled ?A0x190cdd7f at the repo path), not a change.

## Item 2 (I2)
- Compiled census of every text definer (work/cen2, 34 objects, rc 0 all; then cenI2 / cenI2b over every source naming the methods):
  only 0x007AAC50 (RushForwards) defines a new self (?FinishMove@CTCAssassinRush@@AAEXAAVCThingCreatureBase@@@Z, pick-any, leaf-referenced,
  EQ at 0x007AA840). Retail RushForwards calls 0x007AA840 once and inlines the rest, so a demote would move its leaf: 0x007AA840 takes the
  NF535-1 / NF540-3 form (row-carried `inline` + the landed 0x006E8730 anonymous friend helper class). A friend-function variant avoided
  name_gate's LOCAL_CLASS (4 -> 3) but clang rejects it (evidence/emitter_form.txt), so the class form stays (name_gate 4 -> 4: the self FAIL
  closes, LOCAL_CLASS of the scaffolding opens, as 0x006E8730; RULINGS_NEEDED NF543-3). The NF538-1 demote was probed first: removing
  0x007AAC50's inline body moves its leaf (1336 -> 1304 B, evidence/demote_probe_007aac50.txt), so NF540-3's pick-any form applies. No file in
  rebuild/src or rebuild/tests includes 0x007AA840's source. DEBT line for the row-carried body. The row comment was corrected after the gates
  (comment lines only).
- 0x009BA170 defines 0x009BA110's OLD spelling as its own self (two addresses, one strong name in HEAD): after I2 it is that spelling's only
  definer (F543-5: its own PDB name is ReadAsStringUntilWholeString by Ego_r order + body).

## Gates (S1 / U2 / I2)
- vland strict HEAD = new: WARN sets SAME 24/24. STRICT=0: MATCH / RELOCATION_MATCH, behaviour PASS 24/24, HEAD = new.
- Leaf raw-equal 24/24 (objcmp: every object differs from HEAD only by the self and renamed row-local inline helpers). .drectve EQUAL 24/24.
- pk_all --leaf --addrs: `# leaf` names the new self 24/24. NEQ only 0x004B4590's two CCountedPointer<CGameScriptThingManager> copies
  (leaf n; HEAD has both, identical: DEBT.tsv). **No row keeps a leaf-referenced NEQ copy.** Gained copies: row-local inline helper renames
  (NOADDR, leaf n reach n) and the EQ ??1 above.
- name_gate: one fewer on every respelled self (0x007AA840 4 -> 4, above; 0x007339E0 8 -> 7).
- Layout (layout523, clang): SAME 23/24, 0x00A762F0 DIFF (NF543-2), sizeof equal 24/24.
- Emitted vftables (grade JSON) equal HEAD v new (0x004B4590, 0x0065EE66, 0x00AC2010); no other row emits one.
- calleegate502 v u_ALL rec: callee PASS 23 (+ the 0x007339E0 path artefact), definers PASS 24, planted control FLAGS 24.
- Definer link (EXPECT first): unit +0 in S1 / U2 / I2; controls +1 each as stated (S1 / U2 the planted strong self, I2 the helper).
- Old-spelling census (compiled, 96 + 95 + 31 objects, rc 0): no landed object outside the units emits an old spelling except 0x00581DDB's
  inlined stand-in copy of GetQuickAccessItem (no table line, F543-4) and 0x009BA170's own self (F543-5).
- Table: re-derived per run (evidence/table_rederive.txt): S1 / I2 no change (0x004B4590's two ??_E lines are slot-witnessed, equal HEAD v
  new); U2 one delete. apply_table --dry: misses 0, multi-target 21 = 21.
- Tracker (EXPECT first: tracker/EXPECT_NF543_A.txt): u_S1 +15, u_U2 +1, u_I2 +7, u_ALL agree_pdb 32,329 -> 32,352 (+23), split_fixable
  3,953 -> 3,930; 0 NEW_SPLIT. Two CHANGED agree_pdb slot targets (0x004A9710, 0x004BBBA0) are the sandbox dropping slot-witness lines, same
  single spelling (as NF542). Firm: +21. Contingent: 0x00A762F0 (+1) on NF543-2, 0x007AA840 (+1) on NF543-3. R3 (+1) held (F543-2).

## Stop rule
- Items 1 and 2 gave 23 probe-worthy rows (S1 15, U2 1 + binder, I2 7), under 40: the clean-single half at CF and above is exhausted
  (the rest are class moves / type-model changes / nested enums or types: port_onto_header). The slot becomes the first header round.
- No row keeps a leaf-referenced NEQ copy (pk column 8): the only NEQ copies are 0x004B4590's two leaf-n HEAD copies (DEBT.tsv).

## Process notes / departures
- A landing (NF541) started while chainA ran; chainA was stopped (TaskStop) and everything was redone after "HEAD moved".
- One hash-test compile (two ccl.py runs) ran while chainC's last step (the I2 quick probe) may still have been compiling.
