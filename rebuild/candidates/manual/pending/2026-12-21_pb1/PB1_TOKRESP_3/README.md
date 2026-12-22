# PB1_TOKRESP_3: Three selves take the spelling their callers bind by a bit-identical token rename of the row's own class model

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_TOKRESP_3.tsv`, `logs/edits.patch`). Built at 038dd02d61. Pre-check at 3a35be96cd: `KIT_PB1_TOKRESP_3_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (3).** 0x006D5AC0 `?InitCreaturePosition@CThingAICreature@@QAEXXZ` (was `?Run@T@@QAEXXZ`), 0x0070D510 `?ClearQueues@CAnimateThing@@QAEXXZ` (was `?Destroy@Pair@@QAEXXZ`), 0x008FCF30 `?Process@CAIStateGroupBase@@QAEXXZ` (was `?Run@T@@QAEXXZ`).

**Headers.** none. Rename-only edits of the row text (FZ2 tokresp rule).

**Row-local models (owner decision EXTRA_RULES b8b2bf130d, 'allow, mark for cleanup'; gate fix F1).** The rename gives the row's own local class model the real class name, and that class has a shared header. Each such model is listed in LOCAL_MODEL_CLEANUP.tsv (exact address and class pairs); the strict header regrade honours exactly those pairs since c1671c6605. Ship with SHIP_HDRMODEL_OK=1. The rows are on the cleanup list for a port onto the shared headers.
**Names.** 0x006D5AC0 takes the PDB spelling the tracker lists; 0x0070D510 and 0x008FCF30 take the caller's spelling as a best-evidence name (DESCRIPTIVE.tsv, one-source:caller-binding). No new self is the self of another address (census 41), and no landed object outside the kit defines any of the three new selves (self-definer census, selfdef_th1).

**Link items cleared (3).** each self stops defining a stand-in spelling and defines the spelling its caller binds (wrong-binding / unresolved items of groups 1 and 2).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 006d5ac0 split_fixable -> agree_pdb; 0070d510 split_unknown -> agree_descriptive; 008fcf30 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three selves take the spelling their callers bind by a bit-identical token rename of the row's own class model, 3 rows, 3 tracker moves (PB1 kit PB1_TOKRESP_3)`
- Body: `Three functions take the names their callers already use; only names change, the code is identical. Built at 038dd02d61: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
