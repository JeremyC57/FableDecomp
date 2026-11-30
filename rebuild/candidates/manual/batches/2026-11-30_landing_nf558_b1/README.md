# NF558 landing (2026-11-30): CGameScriptInterface thunk callee / target name fixes and the first two virtual-class-move ports

The hand-back is in `pending/2026-11-30_nf558_handback/`. Rulings NF558-1..5 (with the coordinator's pe.py identity checks) are in
BRIEF_NF_BATCH.md. Batches: `_b1/` (this one), `_b2/`, `_b3/`. 10 rows; agree_pdb 32,540 -> 32,545 (8 moves: 0x006BD890, 0x0082A300,
0x008901E0, 0x008A0B10, 0x00895ED0 to agree_pdb; 0x004B0540, 0x006B8390, 0x006E5660 narrow split_unknown -> split_fixable). Landed
with `land_all.sh` against NF556's post rec dump; every stage passed on the first run.

## Runs
- **B1 (7 rows):** 0x00893030 (callee QAE -> QBE GetActiveExclusiveQuestName), 0x0088E4C0 (callee -> EndFadeScreen), 0x00891B20 (callee
  AddCounter_0064f93f placeholder -> AddTimer, F557-3), 0x00892030 (onto CPlayerGui.h / CMiniMapDisplay.h; closes 0x0082A300
  RemoveAllMarkers), 0x008901E0 (self -> slot 674 DisplacementMonochromeEffectColourFadeOut; callee 0x006B8390 respelled),
  0x00891310 + 0x006BD890 (callee and self -> `?CacheMusicSet@CMusicManager@@QAEXJ@Z`, catalog relabel). Tests of 0x00893030 and
  0x00891B20 respell their callee mocks.
- **B2 (1 row):** 0x008907D0, the callee respelled to `CScriptConversationManager::IsConversationActive` const inside HEAD's
  row-local model (NF558-1, DEBT).
- **B3 (2 pilots):** 0x008A0B10 (slot 480) and 0x00895ED0 (slot 432) move onto engine/CGameScriptInterface.h + CScriptThing.h
  (NSCRIPT), keeping HEAD's row-local CThing view with LowerBound out of line (NF558-4). The other CGSI family rows follow this
  recipe (NF560).

## T3 / queues
nf309 0x0082A300 and nf324 0x008901E0 closed into `naming/T3_CLOSED_NF558.tsv`; nf309 0x00437CE0, nf431 / nf435 family, nf340, nf301
pulled and restored (matched by tag, address and text). NAME_FIXES_QUEUE's nf318 0x013B8790 PClass line is answered by B1
(`naming/NAME_FIXES_CLOSED_NF558.tsv`).

## Not landed
Header lane (10): 0x00891870, 0x00891510, 0x004AFDB0, 0x004B14F0, 0x004AF6D0, 0x006E5660, 0x00890180, 0x006B8390, 0x006B8310,
0x0064F7FC (F558-1..9 in HEADER_QUEUE).
