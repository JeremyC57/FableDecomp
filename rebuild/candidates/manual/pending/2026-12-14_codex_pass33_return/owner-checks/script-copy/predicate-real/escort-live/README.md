# 00e20600 physical predicate check

Both images pass 14,559 script cases using the existing Main, the new four-body pair object, staged 004abe90, 00cdf120, 00cdf130, and the supplemental driver. Production order reverses while the driver remains last. The driver supplies SetPredicate and the actor query. It invokes the actual virtual predicate, clones and deletes the pair, and separately clones and deletes both children. The original predicate and pair stand-ins have been removed.

REPLAY.tsv checks 12 complete bodies in order0 and 13 in order1. LIVE_FIELDS.tsv covers 697 and 701 fields including Main's 663 in each order. The +5f call goes to 00e24760, +85 and +91 go to 00e241b0, and +b0 and +ca go to 004aa840. SLOTS.tsv checks all nine pointers at 012c32f0, 012c2ff4 and 012e1b70 in each image. SELECTABLE.tsv compares the corresponding production copies, including losers. Both candidate owners for 00e245a0 have the correct 53 bytes and five fields. The script wins in order0 and the pair unit wins in order1.

DIFFERING.tsv records the actual two loaded fields in the failed selection. Slot 2 of 012c32f0 calls the 30-byte 00e20600.obj implementation of 00cdf160 in order0. In order1 the 45-byte implementation from 00cdf130.obj wins. The complete 84-byte 00e241b0 is present and exact in both orders. The pair object also emits the wrong 30 bytes. The frozen checker calls that sibling NOADDR. It reports 24 EQ, 18 NOADDR, two NEQ for the primary, and one EQ and ten NOADDR for 00e24760. The two prior NEQ are the movie cleanup methods. Both links have the existing LNK4078 mixed .rdata attributes warning.

This is a negative production-order test limited to the predicate group. The earlier five strong definitions, movie conflict, old escort name and compatibility holds in rows/00e20600/PROBES.md remain. See ../escort and ../conjunction for source controls. No proposed name change and no promotion.

Run agent33/pred_escort_live63.py, then pred_scripts_proof63.py and pred_scripts_evidence63.py via ../venv/bin/python from pass33. The latter two use both this and the guard directory.
