"""oraadd.py KIT : adds the lines of oraedit.py that extra/KIT/ORACLE_EDITS.tsv does not have yet (run by go.sh before the build; 2026-12-26: two pre-checks stopped at the tracker for one missing line)."""
import sys,subprocess,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2'; K=sys.argv[1]; p=f'{L}/extra/{K}/ORACLE_EDITS.tsv'
o=subprocess.run(['python3',L+'/tools/oraedit.py',K],capture_output=True,text=True,check=True).stdout.rstrip('\n').split('\n')
h=open(p).read().rstrip('\n').split('\n') if os.path.exists(p) else [o[0]]
have={(q[0],q[1]) for q in (l.split('\t') for l in h) if len(q)>1}
new=[l.replace("[thunk]: ","").replace('vector deleting dtor','vector deleting destructor') for l in o[1:] if tuple(l.split('\t')[:2]) not in have]
if new: os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write('\n'.join(h+new)+'\n')
print('ORACLE_EDITS',K,'had',len(h)-1,'added',len(new),[l.split('\t')[0] for l in new])
