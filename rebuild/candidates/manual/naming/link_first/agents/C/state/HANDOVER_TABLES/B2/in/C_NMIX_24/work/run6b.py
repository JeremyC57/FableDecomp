"""run6b.py: gate step 6b, the head's own strongdef_check.py unchanged, on the trial objects, in the own tree ov/s (real files, an overlay over HEAD4) with the assembled kit's stage and self lines laid in (as swarm/names1c/ahead/run6b.py; only paths differ)"""
import os,sys,shutil,subprocess,time
X=os.environ['X']+'/'; S=os.environ['S']; K=os.environ['K']; T=X+'ov/s'; KD=X+'ahead/kit'; O=X+'out6b'; t0=time.time()
shutil.rmtree(O,ignore_errors=True); os.makedirs(O+'/own_head'); os.chdir(T); LT=T+'/tools/decomp_pipeline/linux_lane/lane_tools'
th=[l.split('\t')[0].strip() for l in open(KD+'/OPTION_S.tsv').read().split('\n')[1:] if l]; rows=sorted(set(open(KD+'/rows.txt').read().split())|set(th)); own=set(open(X+'out/rowsall.txt').read().split()); assert set(rows)==own,(set(rows)^own)
subprocess.run('git checkout -q -- rebuild/src rebuild/include rebuild/tests rebuild/oracles; git clean -fdq rebuild/src rebuild/include rebuild/tests rebuild/oracles',shell=True,check=True)
shutil.copytree(KD+'/stage/rebuild',T+'/rebuild',dirs_exist_ok=True)
if os.environ.get('LAY854'):      # the text of 0x0065B854 that C_NENGINE_1 brings
    import glob; shutil.copyfile(X+'out/x/b854.cpp',glob.glob('rebuild/src/compiled/00/65/*_0065b854.cpp')[0]); print('laid in: 0065b854 of C_NENGINE_1')
L=open('rebuild/oracles/self_symbols.tsv',encoding='latin1').read().split('\n'); new={l.split('\t')[0]:l for l in open(KD+'/SELF_SYMBOLS.tsv',encoding='latin1').read().split('\n') if l}
open('rebuild/oracles/self_symbols.tsv','w',encoding='latin1').write('\n'.join([l for l in L if l and l.split('\t')[0] not in new]+list(new.values()))+'\n')
for a in rows:
    d='%s/lv/%s/%s/%s'%(O,a[:2],a[2:4],a); os.makedirs(d); shutil.copy(X+f'obj/n/{a}.obj',d); shutil.copy(X+f'obj/h/{a}.obj',O+'/own_head/')
e=dict(os.environ,S=S,W=T,FABLE_ROOT=T,FABLE_REPO=T,GEN4_WT=T,LT=LT,ORPHAN_CACHE=S+'/orphan_cache',PP_CACHE=X+'pp_cache',LANDVERIFY_WORK=X+'lv6',PYTHONDONTWRITEBYTECODE='1',GATE_JOBS='2',ORPHAN_JOBS='2'); e.pop('FABLE_HDR_OVERLAY',None)
r=subprocess.run(['nice','-n','15','python3',LT+'/coordinator/kit/strongdef_check.py',KD,O]+rows,capture_output=True,text=True,errors='replace',env=e)
subprocess.run('git checkout -q -- rebuild/src rebuild/include rebuild/tests rebuild/oracles; git clean -fdq rebuild/src rebuild/include rebuild/tests rebuild/oracles',shell=True)
open(X+'out/6b.txt','w').write(r.stdout+r.stderr); print('6B rows',len(rows),'rc',r.returncode,'%ds'%(time.time()-t0)); print('\n'.join(l[:300] for l in (r.stdout+r.stderr).split('\n')[:40]))
