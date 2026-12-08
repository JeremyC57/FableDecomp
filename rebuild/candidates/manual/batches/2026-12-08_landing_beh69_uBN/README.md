# Landing BEH69 (2026-12-08): account B's acctB_b12b name fixes, 0x00668B80 with its binder, the CHoverAnim list clear

Three records land 9 rows in this order: uBN, uBB, uCL. There are 6 tracker moves (agree_pdb 34,161, agree_std 5,551 after).

| record | rows | kind |
|---|---|---|
| this (uBN) | B's `acctB_b12b` lines: 0x006F09D0 `??1?$_List_base<CThingCreatureBase*>`, 0x00792240 `??1?$_List_base<CThingObject*>`, 0x0078E3F0 / 0x00793A00 the `_Rb_tree_iterator<pair<CThingCreatureBase* const, PerCreatureInfo>>::operator++` of CTCDivineWrath / CTCUnholyPower, 0x007926C0 `list<CThingObject*>(const allocator&)`, 0x0078E5B0 the template ctor `??$?0VCThingCreatureBase@@@?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@AAV0@@Z`; plus 0x00668B80's catalog label. On the existing STLport / CIntelligentPointer opt-ins; no header change. | 6 ports + respells |
| `..._uBB` | 0x00668B80 → `??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z` (ASSIGN_OUTOFLINE), and its binder 0x0094BCA0 ported off the made-up `N_00668b60::CIntelligentPointerConstThing` onto `CIntelligentPointer<CThingCreatureBase> Customer` (Ego_r +0x18; FableWin IsRunnable). | 2 ports |
| `..._uCL` | 0x00742290 `?clear@CRetailList_CountedPointer@@QAEXXZ` → `?clear@?$_List_base@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@...@std@@QAEXXZ` on engine/NCreatureMode_CModeHoverBase.h. | port + respell |

The agent's per-run records are `AGENT_README.md` in each folder; its root hand-back files are here as `AGENT_*`.

## Rulings (coordinator)
1. **0x0078E5B0 is not an ICF fold** (B's question): retail 0x0078FD60 calls both 0x0078E5B0 and 0x006EF410 once each, two 37-byte
   functions; FableWin names both (template ctor 0x025206A0, copy ctor 0x018F05F0). 0x006EF410 keeps the copy-ctor self.
2. **RN69-1: accept.** 0x00668B80 had a landed row with a made-up Leaf but no self_symbols line (the brief's "no self" read only
   self_symbols); uBB ports it and gives it and 0x0094BCA0 their first self lines. 0x0094BCA0 grades HEADER_POLICY under strict headers,
   as HEAD does, from the same four local models (CTCShop, COpinionReactionManager, CWorld, CAIBrain): unchanged debt (AGENT_DEBT.tsv).
3. **RN69-2: B's.** 0x00F3C990 is in UNMATCHED_ROWS.tsv; the agent did not touch it. Its label proposal is passed to B in the log.
4. **RN69-3: noted.** STANDIN_LEAF warns on every `??$?0` template ctor (also the landed 0x0091F990); a tool limit, not blocking. Queued.
5. **RN69-4: one source, queued.** Which of 0x00743250 / 0x00743B10 is `~_List_base` and which `~list` rests only on the emission order of
   the 0x00744040 object; their respell waits for a second source (`PRIORITY beh70`).
6. **RN69-5: accept.** 0x00742290 is the plain CHoverAnim list instance: all three callers use the one list. uCL makes no tracker move;
   0x00742290 stays split on 0x00743250's made-up binder until RN69-4.
7. **pk_all (uBN), the RN67-2 case.** Two gained non-leaf, unreached pick-any copies are NEQ at table addresses; both are byte-identical
   (symeq) to copies HEAD's landed objects already emit:
   - `?_M_increment@?$_Rb_global@_N@std@@...` (0x004292C0) in 0x0078E3F0 / 0x00793A00: b22f7b6ac0d6, as HEAD's 0x008010D0 / 0x00801200
     objects (`coordinator/SYMEQ_M_increment.txt`);
   - `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` (0x004D6915, the /Os row) in 0x0078E5B0: 03ac7e9d4ed9, as B's landed
     0x0078FD60 object (`coordinator/SYMEQ_IP_G.txt`). The agent's report did not mention this one.
   The witness stage was then run alone for uBN and passed.

## Table changes (for account B)
- uBB deletes 2 made-up lines, both pairs already bound under their PDB spellings (witnesses 0x0092FAB0 / 0x0094F480):
  `??0CIntelligentPointerConstThing@N_00668b60@@QAE@PAVCThing@@@Z 00668b60` and
  `??4CIntelligentPointerConstThing@N_00668b60@@QAEAAU01@ABU01@@Z 00668b80` (witness 0x0094BCA0).
- uBN and uCL change no lines. T3 nf303's 0x00668B60 line stays open (one of its two made-up binders is gone).

## Coordinator checks
- `session_kit/run_template.sh`: pre 3 / 3 PASS; lander 6 + 2 + 1 landed, 0 held, multi-target 21 → 21; tracker exactly the 6 expected moves;
  uBB / uCL pk and witness PASS; uBN as in ruling 7. No derived lines.

## Open (queued as `PRIORITY beh70`)
- the agent's NAME_FIXES (0x00792240's binder at 0x0094CB40, needs a port; 0x00668B60's binder at 0x0080FAD0, unverified; RN69-4);
- the rest of `PRIORITY beh69`: the two new headers with their includer moves and the 0x00EED030 file rename, the 4 BEH68 scaffolding
  emitters, the ~21 local CModeHoverBase models, the 8 nB1 Allocs, 0x00743DB0, 0x008E3720, and beh66..beh60.
