#!/bin/bash
# repairs.sh : re-read every sweep chunk's relocation pairs with the current reloc_identity (no compile)
for G in $S/naming/sweep/c*; do python3 $S/naming/tools/pairs.py $G new >/dev/null 2>&1; python3 $S/naming/tools/pairs.py $G head > /dev/null 2>&1; done; echo REPAIRED > $S/naming/sweep/repaired
