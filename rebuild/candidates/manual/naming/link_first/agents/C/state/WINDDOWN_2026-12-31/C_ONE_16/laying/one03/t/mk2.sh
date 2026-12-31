#!/bin/bash
# mk2.sh KIT [build options]: spec files, descriptive lines, patch in headtree, then drive2. New headers that the base commit already holds (hdrcommit.sh, BASE=) are left out of the patch and get their
# stage file and `add` line in FILES.tsv after the build.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; export W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree; cd $W || exit 1
[ -z "$(git status --porcelain | grep -v '^??')" ] || { echo dirty; exit 1; }
mkdir -p $L/out/$N; python3 $L/v12/one03/t/author.py $L/out/$N $L/k/$N.spec.tsv; [ -s $L/k/$N/DESCRIPTIVE.tsv ] && cp $L/k/$N/DESCRIPTIVE.tsv $L/out/$N/
NEW=""; X=(); for f in $(git apply --summary $L/k/$N.patch | sed -n 's/^ create mode [0-9]* \(rebuild\/include\/.*\.h\)$/\1/p'); do [ -e $f ] || continue; NEW="$NEW $f"; X+=(--exclude=$f); done; [ -n "$NEW" ] && echo "new headers in the base commit:$NEW"
git apply "${X[@]}" $L/k/$N.patch || exit 1
if [ -z "$NEW" ]; then bash $L/v12/one03/t/drive2.sh $N "$@"; exit; fi
bash $L/v12/one03/t/drive2.sh $N "$@" > $L/mk2h_$N.log 2>&1; cat $L/mk2h_$N.log
grep -q "build exit 0" $L/mk2h_$N.log && for f in $NEW; do for o in $L/out/$N $KITS/$N; do [ -d $o/stage ] || continue; grep -q "^$f	" $o/FILES.tsv && continue; mkdir -p $o/stage/$(dirname $f); git show HEAD:$f > $o/stage/$f; printf '%s\t%s\t%s\tstage/%s\tadd\t\n' $f $(git show HEAD:$f | sha1sum | cut -d' ' -f1) $(git show HEAD:$f | wc -l) $f >> $o/FILES.tsv; done; done; true
