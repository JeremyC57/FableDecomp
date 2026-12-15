# Advisor kit t11: 0x009363D0 CAIStateGroup_MinionWatchFires::Update constructs CCreatureAction_ShowFear, the class retail's 0x00842270 builds (respell)

Audit line: `../t03/TWO_NAMES_ONE_ADDRESS.tsv` (??0CCreatureAction_AlertToPlayer at 0x00842270, WITNESS_WRONG). Two sources:
- **Retail body:** 0x00842270 stores vftable 0x0127344C, which retail RTTI (rtti-vtables.tsv) gives to CCreatureAction_ShowFear
  (AlertToPlayer's is 0x0127357C). It pushes the action name "STANDARD_SCARED".
- **Table / header:** the table's ShowFear line (witness 0x009810B0) agrees, and `engine/CCreatureAction_ShowFear.h` (opt-in
  FABLE_RETAIL_CCREATUREACTION_SHOWFEAR_DERIVED) already names 0x00842270 as the Ego_r ShowFear constructor.

Change:
- the row includes `engine/CCreatureActionBase.h` + `engine/CCreatureAction_ShowFear.h` (derived opt-in) in place of the AlertToPlayer header, and constructs `CCreatureAction_ShowFear(GetCreature())`;
- the test's fixture is respelt the same way;
- the `// Flags: (none)` line now reads `// Flags: /O2 /Oy`. The row has no catalog flags, and c32book's flags check reads `(none)` as a flag.

Bytes unchanged. The constructor call and the implicit destructor's COMDAT change names (`RENAME.tsv`).

## Gates (`land_check.sh`, last line `T11_GATES_PASS`; results `logs/land_check.log`)
As t04: regrade of the owner with its test (strict leaf; `HDR_AS_HEAD.txt` lists the owner, whose other local models are the landed
row's), byte purity, pk_all (no NEQ gained over HEAD), owner link, **7c rename equality** (`objeq_rename.py`: the recompiled
owner equals its HEAD object under `RENAME.tsv`, symbol table, section bytes and relocations), tracker moves == `EXPECTED_MOVES.tsv`
(none), booking. Passed at aab8f80fa0.

## Landing
**After t02** (this kit changes a row source, and t02's base check stops on any source change since its BASE). No table line; no
tracker move. Lander: `land_followon.sh` with `t11_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv t11`
(about 30 s).
