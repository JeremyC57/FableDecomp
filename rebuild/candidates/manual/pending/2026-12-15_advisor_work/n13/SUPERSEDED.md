# n13 is superseded and must not be landed

- **Held 2026-12-15** by the coordinator. Each of the six rows adds a row-local subclass model where a shared header exists, which breaks the shared-header rule. The gate missed it because the rows were HDR_AS_HEAD.
- **Superseded by PLAN3 kit K02** (`pending/2026-12-15_plan3/K02`). K02 lands 0x00A3A360 (CWADBankStateBlock) as an Option S thin row of 0x00A3A410.
- **n13's Font row is wrong.** K02 measured that 0x00A63320's unit copy stores CFontBankStateBlock's table where retail stores the base table 0x0129C82C. That row and the other four go to K02b's shared-header route.
- **Its gate offers no protection.** n13's `land_check.sh` is byte-identical to n12's fork, which `coordinator/kit/LEGACY_FORKS.txt` lists, so land_followon would still accept it. This note and its removal from the landing queue are what keep it out.
