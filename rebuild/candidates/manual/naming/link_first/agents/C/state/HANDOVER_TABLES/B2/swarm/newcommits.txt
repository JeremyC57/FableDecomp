#!/bin/bash
# newcommits.sh BASESHA INPUTFOLDER: fetches the two remote branches (moves only remote refs) and lists what changed since BASE outside docs/ and rebuild/candidates/, and which of these files the kit has (rows, headers). Last line NEWCOMMITS 0 = build may start.
I=$(cd "$2" 2>/dev/null && pwd) && [ -s "$I/rows.txt" ] || { echo "STOP no input folder $2"; exit 1; }; set -- "$1" "$I"; git -C /home/user/FableDecomp cat-file -e "$1^{commit}" 2>/dev/null || { echo "STOP base $1"; exit 1; }; R=/home/user/FableDecomp; cd $R || exit 1; git fetch -q origin FullDecomp FullDecomp-C || { echo "STOP fetch"; exit 1; }; T=$(mktemp); n=0
for b in FullDecomp FullDecomp-C; do git diff --name-only $1...origin/$b; done | sort -u | grep -vE '^(docs/|rebuild/candidates/)' > $T
echo "files changed outside docs and candidates: $(grep -c . $T)"; for h in $(find $2 -name '*.h' -printf '%f\n' | sort -u); do grep -E "(^|/)$h$" $T | sed 's/^/SHARED /'; done > $T.s
for r in $(cat $2/rows.txt); do grep -i "$r" $T | sed 's/^/SHARED /'; done >> $T.s; cat $T.s; echo "NEWCOMMITS $(grep -c . $T.s)"; rm -f $T $T.s
