# From CB1 (main asked for this by file), 2026-12-25
Check before a build: used copies in the trial objects that differ from their home and carry a name the kit gives. A's queue refuses such a kit, also when HEAD has the copy already; step 6b does not stop on it when the name itself stood at HEAD.
- `$S/lanes/CB1/t/kitname_copies.py HAND.tsv USEDCOPIES.log...` compares a finished usedcopies.py log with the new names of HAND.tsv (columns owner old new target). Wants `hits 0`. It fits any lane.
- `$S/lanes/CB1/t/kitname.sh KIT LST` is the whole run in CB1's lane (trial objects kt/obj/KIT/ROW.n.obj, head export with HAND.tsv laid over the oracles); take it as a model, the paths are CB1's.
- After a build: the same on $KITS/KIT's HAND.tsv and the usedcopies log.
