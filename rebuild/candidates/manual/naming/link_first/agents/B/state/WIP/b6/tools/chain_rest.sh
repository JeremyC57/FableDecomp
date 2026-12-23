#!/bin/bash
# chain_rest.sh kNN : the rest of kNN/chain.sh after a tracker stop that needed only fix.py (wt2 still holds the built state): runs the lines from trkcheck on
d=/opt/fable_lane/p9_b6; (sed -n '1,3p' $d/$1/chain.sh; sed -n '/^python3 tools\/trkcheck.py/,$p' $d/$1/chain.sh) > $d/$1/chain_rest.sh; bash $d/$1/chain_rest.sh
