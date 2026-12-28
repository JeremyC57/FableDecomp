"""hdrnew.py KIT SINCE [HEADERDIR] : the header proof again for the rows that landed after it. Every row whose source or test changed in SINCE..HEAD of wt_coord, and every row that is built
from such a source, is preprocessed with HEAD's headers and with the kit's (lane_merge/equiv_check.py, as gate step 4b); a row outside the kit must not differ. HEADERDIR: folder with the kit's
include tree (default: the stage of codex_review/kits/KIT). 2026-12-28: 005790fc took a switch after the proof of C_FILLINSERT_1 and the gate stopped after 16 minutes."""
import os,re,sys,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/wt_coord'; K=sys.argv[1]; since=sys.argv[2]; H=sys.argv[3] if len(sys.argv)>3 else S+'/codex_review/kits/%s/stage/rebuild/include'%K
W=S+'/lanes/CB2/tmp/eq/new_'+K; os.chdir(R); os.environ.setdefault('S',S)
sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import naming_status as NS
fs=subprocess.run(['git','diff','--name-only',since,'HEAD','--','rebuild/src/compiled','rebuild/tests','rebuild/include'],capture_output=True,text=True,check=True).stdout.split('\n')
rows={m[1] for f in fs for m in [re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)] if m and os.path.exists(f)}; lent=NS.landed_rows()
for f in fs:
    if f.startswith('rebuild/src/compiled/') and os.path.exists(f): rows|=set(NS.includers_of(f[21:],lent))
hd=[f for f in fs if f.startswith('rebuild/include/')]; both=[h for h in hd if os.path.exists(H+'/'+h[16:])]
p=S+'/codex_review/kits/%s/rows.txt'%K; kit=set(open(p if os.path.exists(p) else S+'/lanes/CB2/r/%s/in.txt'%K).read().split())
if not rows: print('HDRNEW',K,'rows 0 outside 0'); sys.exit()
shutil.rmtree(W,ignore_errors=True); os.makedirs(W+'/old'); os.makedirs(W+'/new')
for d in ('old','new'): subprocess.run('git archive HEAD rebuild/include | tar x -C %s/%s'%(W,d),shell=True,check=True)
subprocess.run(['cp','-r',H+'/.',W+'/new/rebuild/include/'],check=True); open(W+'/r.txt','w').write('\n'.join(sorted(rows))+'\n')
q=subprocess.run(['nice','-n','5','python3','tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py',W+'/old/rebuild/include',W+'/new/rebuild/include',W+'/E.tsv',W+'/r.txt'],capture_output=True,text=True)
if q.returncode or not os.path.exists(W+'/E.tsv'): print('HDRNEW STOP',K,'the comparison did not run',(q.stdout+q.stderr)[-300:]); sys.exit(1)
d={l.split('\t')[0].lower() for l in open(W+'/E.tsv') if re.match(r'[0-9a-fA-F]{8}\t',l)}; o=sorted(d-kit)
print('HDRNEW',K,'since',since,'rows changed since',len(rows),'differ in the kit',len(d&kit),'STOP outside' if o else 'outside',len(o),' '.join(o[:20])); print('  headers changed since',len(hd),'of them also in the kit',both)
for x in('old','new'): shutil.rmtree(W+'/'+x)
sys.exit(1 if o else 0)
