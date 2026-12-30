#!/bin/bash
# hdrold.sh KIT...: every whole header of the kit's input against origin/FullDecomp: lines the kit takes away from HEAD that its accepted diff (swarm/hdr/KIT) does not take away. 0 = no landed line is lost
S=SCRATCH; cd /home/user/FableDecomp; for K in $*; do n=0; I=$(ls -d $S/lanes/CD2/in/$K $S/swarm/names1*/in/$K 2>/dev/null | head -1); [ -n "$I" ] || { echo "STOP no input of $K"; continue; }
for f in $(find $I/hdr $I/NEW -name '*.h' 2>/dev/null); do b=$(basename $f); p=$(git ls-tree -r --name-only origin/FullDecomp rebuild/include | grep -v _quarantine | grep "/$b$" | head -2); [ $(echo "$p" | grep -c .) = 1 ] || { echo "$K $b: new file or two of the name: $(echo $p)"; continue; }
 diff <(git show origin/FullDecomp:$p) $f | grep '^<' | sed 's/^< //' | sort > /tmp/nm24ho.$$; find $S/swarm/hdr/$K -name "$b.diff" 2>/dev/null | xargs -r cat | grep '^-' | grep -v '^---' | sed 's/^-//' | sort > /tmp/nm24hd.$$
 x=$(comm -23 /tmp/nm24ho.$$ /tmp/nm24hd.$$ | grep -c .); [ $x = 0 ] || { n=$((n+x)); echo "$K $b: $x landed lines lost, not in the accepted diff"; }; done; echo "HDROLD $K $n"; done; rm -f /tmp/nm24ho.$$ /tmp/nm24hd.$$
