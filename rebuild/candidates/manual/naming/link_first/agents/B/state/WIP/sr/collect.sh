#!/bin/bash
# collect.sh N "summary line" : verify SR<N>'s answers and copy them into the repo (no commit)
n=$1; s=/opt/fable_lane/sr/SR$n; T=/opt/fable_lane/wt_coord; R=/home/user/FableDecomp; D=$R/rebuild/candidates/manual/naming/link_first/agents/B/state/STRONG/research
(cd $T && python3 -B tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/name_proposal_check.py $s | tail -3)
echo "recheck: $(cut -f5 $s/RECHECK.tsv 2>/dev/null | sort | uniq -c | tr '\n' ' ')"; grep -P '\tBAD\t' $s/RECHECK.tsv | cut -c1-170
python3 - $s <<'E2'
import csv,sys,collections
csv.field_size_limit(10**9); s=sys.argv[1]; q=csv.QUOTE_NONE
rr={(r['address'],r['caller']) for r in csv.DictReader(open(s+'/ROUTE_ROWS.tsv'),delimiter='\t')}; R=list(csv.DictReader(open(s+'/ROUTES.tsv'),delimiter='\t',quoting=q)); have={(r['address'],r['caller']) for r in R}
print('routes missing:',sorted(rr-have)[:10],'| extra:',len(have-rr),'|',dict(collections.Counter(r['route']+' '+(r['tried'] or '')[:10] for r in R)))
import glob,os; ok={l.split('\t')[0] for l in open(s+'/RECHECK.tsv') if '\tOK\t' in l}
print('TRIED_OK without an OK recheck:',sorted({r['caller'] for r in R if (r['tried'] or '').startswith('TRIED_OK')}-ok-{'-'})[:20])
E2
grep -rlE "__asm|_emit|naked|\bvolatile\b" $s/recipes | sed 's/^/ASM or volatile: /' | head -5
(cd $T && git apply --check $s/recipes/headers.patch 2>&1 | head -3 || true); [ -f $s/recipes/headers.patch ] && echo "headers.patch: $(grep -c '^+++' $s/recipes/headers.patch) files, removed lines $(grep -cE '^-[^-]' $s/recipes/headers.patch)"
mkdir -p $D/SR$n; cp $s/{PROPOSALS,ROUTES,NAME_FIXES,RECHECK,AGREE}.tsv $s/README.md $D/SR$n/ 2>/dev/null; cp -r $s/recipes $D/SR$n/; find $D/SR$n -name '*.txt' -size +50k -delete
sed -i -E 's#/opt/fable_lane#$S#g' $(grep -rl "/opt/fable_lane" $D/SR$n) 2>/dev/null; [ -n "$2" ] && echo "- SR$n: $2" >> $D/README.md; du -sh $D/SR$n | cut -f1; find $D -size +390k
