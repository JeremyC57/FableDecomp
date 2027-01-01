# flagsync.sh : flags of the head for tc.sh -> lanes/ED2/snapflags.tsv
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; cp $W/rebuild/build_candidates.ps1 $S/lanes/ED2/snap/rebuild/build_candidates.ps1
(export W=$S/lanes/ED2/snap; . ./env1.sh; export W=$S/lanes/ED2/snap/; python3 -B - <<'P'
import sys,os; src=open('setup.py').read(); exec(src[:src.index('ent=C.catalog')]); new=C.catalog(os.environ['W'].rstrip('/')); p=S+'/lanes/ED2/snapflags.tsv'; old=dict(l.rstrip('\n').split('\t') for l in open(p)) if os.path.exists(p) else {}
N={a:(new[a].get('CompilerFlags','') or '-') for a in new}; open(p,'w').write(''.join(a+'\t'+N[a]+'\n' for a in N)); print('flags',len(N),'changed:',[(a,old.get(a),N[a]) for a in N if old.get(a)!=N[a]][:40])
P
)
