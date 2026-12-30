# pn.sh PATTERN : names in the three raw PDB files that contain the fixed string
S=SCRATCH
for f in Ego_r Ego_d FableWin; do p="$S/pdb/debug tlc/$f.pdb"; [ -s $S/lanes/CB3/ne1/$f.str ] || strings -n 6 "$p" | grep "@" | sort -u > $S/lanes/CB3/ne1/$f.str; grep -F -- "$1" $S/lanes/CB3/ne1/$f.str | sort -u | sed "s/^/$f /" | head -${2:-12} | cut -c1-420; done
