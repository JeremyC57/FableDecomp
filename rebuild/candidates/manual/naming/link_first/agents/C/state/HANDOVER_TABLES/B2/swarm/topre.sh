#!/bin/bash
# topre.sh KIT INFOLDER README.md [more files..]: final texts of a PREPARED kit (sources, tests, header diffs, tables, README) to B2/in/KIT for the coordinator; not built, no sha
S=SCRATCH; K=${1:?}; I=${2:?}; M=${3:?}; shift 3; B=/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2
[ -d $I/src ] && [ -f $M ] || { echo "STOP no src or README"; exit 1; }; D=$B/in/$K; [ -d $D/stage ] && { echo "STOP $K is built"; exit 1; }
rm -rf $D; mkdir -p $D/logs; cp -rL $I/src $I/tests $D/ 2>/dev/null; cp $I/*.tsv $I/rows.txt $D/ 2>/dev/null; cp $M $D/README.md; [ -d $S/swarm/hdr/$K ] && mkdir $D/hdr && cp $S/swarm/hdr/$K/*.diff $D/hdr/ 2>/dev/null; for f in "$@"; do cp $f $D/logs/; done
echo "PREPARED, NOT BUILT. Open tokens in the README are filled by the build." > $D/STATE.txt; find $D -name '*.obj' -delete; find $D -empty -delete
grep -rlE '/tmp/claud[e]|/s/[0-9]{9,}/' $D | xargs -r sed -i -E 's#/tmp/claud[e]-0/s/[0-9]{9,}/scratchpad#SCRATCH#g; s#/s/[0-9]{9,}/#/s/NNN/#g'
cp $S/swarm/NEW_UNUSED_COPIES.tsv $B/in/; bash $S/swarm/save.sh "docs: $K prepared, texts for reading"; find $D -type f | wc -l; du -sk $D | cut -f1
