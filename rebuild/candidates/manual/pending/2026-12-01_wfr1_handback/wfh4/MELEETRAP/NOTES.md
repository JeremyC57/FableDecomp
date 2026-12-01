# WH4B-MELEETRAP (wfh4, 2026-12-01): F-WB1-MELEETRAP

One unit, `UNITS/MT1` (README.md there has every gate): engine/CTCMeleeTrap.h gets the add-only opt-in
`FABLE_RETAIL_CTCMELEETRAP_INITIALISECONTINUOUSPLAY` (private `InitialiseContinuousPlay()`), 0x00788198 is re-modelled on the header and
becomes the owner of an Option S unit with the STrapCycle definer 0x0121F074 (thin row), and the two binders 0x00788555 / 0x007883C3 are
respelled inside their kept models so the new self does not split. Verdict ACCEPT x 4; tracker 2 moves (00788198, 0078809b -> agree_pdb),
0 new splits; no table line is added by hand (2 deletes + 1 replace, all PDB spellings or stand-ins leaving).

Shape decision: both shapes of the unit (owner 00788198 or owner 0121f074) give the same table outcome, because the `?A0x` hash follows
the compile path of the main file and each row is its own compile; the owner is 00788198 by the lowest-address rule for a newly authored
owner. The table question (RN-B4-5) does not arise: the reader's relocation now binds a datum its own object defines, line 19768 still
reproduces under the hash merge, and nothing is added by hand.

Probes used: 1 failed compile (missing `engine/ETCInterfaceType.h` include, fixed), then every grade passed first time.
Operational note: one early wait on a background job used a polling loop with a Python timer; every later wait used the job
notification only.
Files: HEADERS/ + HEADERS.diff (the unit's copy is UNITS/MT1/HEADERS + HEADERS_MT1.diff), DEBT.tsv, HEADER_QUEUE_ADD.tsv, FOLLOWUPS.tsv,
T3_PULL.tsv, T3_CLOSED.tsv, DESCRIPTIVE.tsv, EXPECTED_MOVES.tsv, ITEM_YIELD.tsv, VERDICTS.tsv, LOCKS.txt, tools/ (ANIMFILTER's kit with
the folder name changed, + jobA.sh, jobB.sh, jobC.sh, rederive_anon.py).
