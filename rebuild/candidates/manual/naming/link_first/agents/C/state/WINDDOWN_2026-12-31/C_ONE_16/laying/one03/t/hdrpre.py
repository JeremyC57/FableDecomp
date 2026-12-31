# copy of research/hdreq.py that reads a trial stage HP/NAME/stage (headers) and HP/NAME/rows.txt; used by hdrpre.sh before a build; hdreq.py itself runs on the built kit as before
"""hdreq.py KIT : gate step 4b on its own, before a stage sha is accepted. Every landed row that reaches a changed header (through headers, tests and thin
rows) is preprocessed with HEAD's headers and with the kit's; rows outside the kit must not differ. Reads wt_coord, writes only to research/eq/KIT."""
import os,re,sys,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/wt_coord'; K=os.environ['HP']+'/'+sys.argv[1]; W=os.environ['HP']+'/eq_'+sys.argv[1]
os.chdir(R); sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import naming_status as NS
sh=lambda c: subprocess.run(c,capture_output=True,text=True).stdout.split('\n')
new=[os.path.relpath(os.path.join(r,f),K+'/stage') for r,_,fs in os.walk(K+'/stage/rebuild/include') for f in fs]
ch=[h for h in new if os.path.exists(h)]
if not ch: print('HDREQ',sys.argv[1],'no changed header, new',len(new)); sys.exit()
names={os.path.basename(h) for h in ch}
for _ in range(5):
    r=sh(['grep','-rlE','#include "[^"]*(%s)"'%'|'.join(re.escape(n) for n in names),'rebuild/include']); m=names|{os.path.basename(x) for x in r if x}
    if m==names: break
    names=m
files=set(x for x in sh(['grep','-rlE','#include "[^"]*(%s)"'%'|'.join(re.escape(n) for n in names),'rebuild/src/compiled','rebuild/tests']) if x)
rows={re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)[1] for f in files if re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)}
os.environ.setdefault('S',S)
lent=NS.landed_rows()
for f in list(files):
    if f.startswith('rebuild/src/compiled/'): rows|=set(NS.includers_of(f[21:],lent))
kit=set(open(K+'/rows.txt').read().split()); shutil.rmtree(W,ignore_errors=True); os.makedirs(W+'/old'); os.makedirs(W+'/new')
for d in ('old','new'): subprocess.run('git archive HEAD rebuild/include | tar x -C %s/%s'%(W,d),shell=True,check=True)
subprocess.run(['cp','-r',K+'/stage/rebuild/include/.',W+'/new/rebuild/include/'],check=True)
rows=sorted(rows); n=int(sys.argv[2]) if len(sys.argv)>2 else 3; ps=[]
for i in range(n):
    open(f'{W}/r{i}.txt','w').write('\n'.join(rows[i::n])+'\n')
    ps.append(subprocess.Popen(['nice','-n','5','python3','tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py',W+'/old/rebuild/include',W+'/new/rebuild/include',f'{W}/E{i}.tsv',f'{W}/r{i}.txt'],stdout=open(f'{W}/o{i}.txt','w'),stderr=subprocess.STDOUT))
rc=[p.wait() for p in ps]; d=set()
for i in range(n):
    if os.path.exists(f'{W}/E{i}.tsv'): d|={l.split('\t')[0].lower() for l in open(f'{W}/E{i}.tsv') if re.match(r'[0-9a-fA-F]{8}\t',l)}
o=sorted(d-kit); bad=[i for i in range(n) if rc[i] or not os.path.exists(f'{W}/E{i}.tsv')]
if bad: print('STOP HDREQ: comparison did not run in parts',bad)
print('HDREQ',sys.argv[1],'changed',len(ch),'new',len(new)-len(ch),'rows',len(rows),'differ in the kit',len(d&kit),'STOP outside' if o else 'outside',len(o),' '.join(o[:20]))
for i in range(n): print(' part',i,'rc',rc[i],open(f'{W}/o{i}.txt').read().strip().split('\n')[-1][:150])
for x in('old','new'): shutil.rmtree(W+'/'+x)
