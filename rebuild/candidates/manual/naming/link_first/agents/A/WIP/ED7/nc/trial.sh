S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; N=$L/nc; mkdir -p $N/one $N/w; J=${J:-2}
python3 - ${1:+$1} > $N/jobs.txt <<'P'
import re,sys,os
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); D='rebuild/candidates/manual/naming/link_first/agents/C/state/WINDDOWN_2026-12-31/C_NCURE_14/'
R=open(sys.argv[1] if len(sys.argv)>1 else D+'in.txt').read().split(); F={}
for l in open(D+'flags.tsv'):
    q=l.rstrip('\n').split('\t'); F[q[0]]=q[1]
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); a=k.get('Address','').lower()
    if a in R: print(a,'rebuild/src/compiled/'+k['Source'],*([x for x in k.get('CompilerFlags','').split() if x not in('/O2','/Oy','/W3')]+([F[a]] if a in F else [])))
P
one() { a=$1; f=$2; shift 2; mkdir -p $N/w/$a; nice -n 10 timeout 400 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py $f $a $N/w/$a "$@" > $N/one/$a.txt 2>&1; }
export -f one; export N; xargs -P $J -L1 bash -c 'one "$@"' _ < $N/jobs.txt; echo TRIALEND $(date +%T)
