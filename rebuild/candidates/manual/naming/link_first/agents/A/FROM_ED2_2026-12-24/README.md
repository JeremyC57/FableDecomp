# Drafts of ED2 for account C (2026-12-24)

ED2 stands still by the owner's word; no kit of these comes from A any more. All are drafts: nothing here passed a gate, compile everything again on the present head.

| Folder | What | State |
|---|---|---|
| `E2_GETDEF_1/` | 38 rows, GetDef instances on the shared template; `E2_GETDEF_1.trial.patch` | trial 5 passed the pre-check and 6b except for the three rows 005b4eba, 00646dbd, 00706b50, which waited for E2_GETSUBDEF_2 and E2_LISTNAMES_1 (both landed). Step 7b then showed the constructor of _List_base<long> strong in 005b43a2; `gd11.py` makes it pick-any |
| `kit_E2_CURE_1/` | 71 rows whose used copies differ from the home: patch, model, table | built never; 0047f58b and 00597228 have left (cured by C) |
| `kit_E2_CLASSTAB_1/`, `rs3/state/` | 47 rows, class tables of the refused rows of RS3 | texts need a clean-up (empty `public:` lines); 004ae8a0 004a6ab0 00456ffe 0046649a 004fa277 0061a500 005066e0 0051cdf0 00838a00 had no cure |
| `fit/` | texts of the cure pass that kit_E2_CURE_1 is made of | |

`STATE_ED2.md` is ED2's own log.
