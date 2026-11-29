#!/usr/bin/env bash
# ctl508.sh <tag>: NF508 R507-3 control on ONE tree: stamp, regroup the two control classes (gcen508), compile the full 246-row control set
# incrementally (cen507 cache), read the member and class-wide patterns over the full set, the R507-3 grouped lists (key A, key B) and the
# sound list, compare, then fail if anything under rebuild/include, rebuild/src/compiled or the catalog changed after the stamp, or if any
# read has NOT_COMPILED > 0. Heavy (one compile job); launch with nohup.
: ${S:?}; W=$S/w22/agentNF510; R=/home/user/FableDecomp; t=$1; cd $W; export PYTHONDONTWRITEBYTECODE=1
O=work/ctl_$t; mkdir -p $O; touch $O/stamp; bash tools/setup489.sh > $O/setup.log 2>&1
for c in CTCTrapBase CStringAndCageBase; do python3 tools/tpcensus506.py $c work/sets/${c}_$t.txt > /dev/null; python3 tools/gcen508.py $c work/sets/${c}_$t.txt work/g_${c}_$t > $O/g_$c.log 2>&1; done
sort -u work/sets/CTCTrapBase_$t.txt work/sets/CStringAndCageBase_$t.txt > $O/full.txt
( cd $R && find rebuild/include -type f | sort | xargs sha1sum | sha1sum | sed 's/ .*/  rebuild\/include (all files)/'
  python3 $W/tools/src508.py $(cat $O/full.txt) | awk '{print "rebuild/src/compiled/"$2}' | sort | xargs sha1sum | sha1sum | sed 's/ .*/  the full set'"'"'s 246 sources/'
  sha1sum rebuild/build_candidates.ps1 ) > $O/tree_hash.txt
for k in A B sound; do
  case $k in A) f=compile.txt;; B) f=repsB.txt;; sound) f=compile_sound.txt;; esac
  if [ $k = B ]; then for c in CTCTrapBase CStringAndCageBase; do d=work/g_${c}_$t; python3 -c "
m={}
for l in open('$d/keys.tsv').read().splitlines()[1:]:
    a,ka,kb,fl=l.split('\t');m[kb]=min(m.get(kb,a),a)
open('$d/repsB.txt','w').write(''.join(x+'\n' for x in sorted(m.values())))"; done
    cat work/g_CTCTrapBase_$t/naming.txt work/g_CStringAndCageBase_$t/naming.txt work/g_CTCTrapBase_$t/repsB.txt work/g_CStringAndCageBase_$t/repsB.txt | sort -u > $O/list_B.txt
  else cat work/g_CTCTrapBase_$t/$f work/g_CStringAndCageBase_$t/$f | sort -u > $O/list_$k.txt; fi
done
timeout 900 python3 -u tools/cen507.py ctl${t}full $O/full.txt --chunk 150 > $O/compile.log 2>&1
for p in m c; do pf=work/sets/ctl_member_pat.txt; [ $p = c ] && pf=work/sets/ctl_class_pat.txt
  for k in full A B sound; do l=$O/full.txt; [ $k != full ] && l=$O/list_$k.txt
    python3 tools/cen507.py ctl${t}_${k}_$p $l --read $pf 2>/dev/null | head -1 > $O/read_${k}_$p.txt
    tail -n +2 work/cen_ctl${t}_${k}_$p/HITS.tsv | cut -f1-3 | sort -u > $O/hits_${k}_$p.tsv
  done
  for k in A B sound; do cmp -s $O/hits_full_$p.tsv $O/hits_${k}_$p.tsv && echo "$p $k IDENTICAL $(wc -l < $O/hits_full_$p.tsv) lines" || echo "$p $k DIFFER"; done
done > $O/compare.txt
nc=$(cat work/cen_ctl${t}_*/NOT_COMPILED.txt | wc -l)
ch=$(find $R/rebuild/include $R/rebuild/src/compiled $R/rebuild/build_candidates.ps1 -newer $O/stamp -type f | wc -l)
echo "NOT_COMPILED_total $nc changed_after_stamp $ch" >> $O/compare.txt
[ $nc -eq 0 ] && [ $ch -eq 0 ] && echo "SAME_TREE_OK" >> $O/compare.txt || echo "RERUN" >> $O/compare.txt
echo done > $O/done
