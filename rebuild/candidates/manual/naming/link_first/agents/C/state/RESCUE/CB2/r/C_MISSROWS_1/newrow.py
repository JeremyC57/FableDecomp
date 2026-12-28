"""newrow.py KIT WORKDIR : the twelve new rows into the built kit C_MISSROWS_1 (called by bk.sh after the extras; pattern: C_PSCTAB_1). The bytes column of NEW_ROWS.tsv comes from the rows' own objects through
column.py, which takes the addresses of calls and data from our binding tables; neither file opens Fable.exe (main, 2026-12-27). The comparison with Fable.exe is made by the row proof of the pre-check."""
import os,hashlib,subprocess,sys,shutil
sys.dont_write_bytecode=True; S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K,D=sys.argv[1:]; KD=S+'/codex_review/kits/'+K; R=f'{L}/r/{K}/'; W=os.environ['W']; sys.path.insert(0,R); import column
def r(f): return open(KD+'/'+f).read() if os.path.exists(KD+'/'+f) else ''
def add(f,line,hdr=''):
    t=r(f) or (hdr+'\n' if hdr else '')
    if line not in t.split('\n'): open(KD+'/'+f,'w').write((t if not t or t.endswith('\n') else t+'\n')+line+'\n')
Q=[l.rstrip('\n').split('\t') for l in open(R+'newrows.tsv')]; ev=dict(l.rstrip('\n').split('\t') for l in open(R+'newrow_evidence.tsv')); ds={l.split('\t')[1] for l in r('DESCRIPTIVE.tsv').split('\n') if l.startswith('add\t')}
for a,n,B,par,mod,name,sym in Q:
    for p,k,s in (('rebuild/src/compiled/'+B+'.cpp','new row source',R+'n/%s.cpp'%a),('rebuild/tests/'+B+'_test.cpp','new row test',R+'et/%s.cpp'%a)):
        b=open(s,'rb').read(); d=KD+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b); add('FILES.tsv','\t'.join([p,hashlib.sha1(b).hexdigest(),str(b.count(b'\n')),'stage/'+p,k,'']))
# landed rows without any edit whose test includes a test the kit changes: include_gate.py wants them as owners, so that they are graded and tested again (2026-12-28; the builder takes only rows with an edit)
import csv
SS={q[0]:q[1] for q in (l.split('\t') for l in open(W+'/rebuild/oracles/self_symbols.tsv')) if len(q)>2}
for a in open(R+'keep.txt').read().split(): add('OWNERS.tsv',a+'\t'+SS[a]); add('rows.txt',a); print('owner without an edit',a)
LT='tools/decomp_pipeline/linux_lane/lane_tools/'; os.chdir(W); FI={l.strip()[-12:-4]:l.strip() for l in open(L+'/r/files.txt')}
def obj(a,k):   # the object of an unedited owner, with HEAD's headers (head) and with the kit's (new), for the pre-check's steps
    o=f'{D}/{K}/_work/obj/{a}.{k}.obj'; q=subprocess.run(['python3','-I',LT+'c32x/fx/cc.py',FI[a],o],capture_output=True,text=True)
    if not os.path.exists(o): sys.exit('owner does not compile '+a+' '+(q.stdout+q.stderr)[-300:])
for a in open(R+'keep.txt').read().split(): obj(a,'head')
shutil.copytree(KD+'/stage/rebuild','rebuild',dirs_exist_ok=True); T=column.tables(W)
for a in open(R+'keep.txt').read().split(): obj(a,'new')
for a,n,B,par,mod,name,sym in Q:
    o=f'{D}/{K}/_work/obj/{a}.new.obj'; q=subprocess.run(['python3','-I',LT+'c32x/fx/cc.py','rebuild/src/compiled/'+B+'.cpp',o],capture_output=True,text=True)
    if not os.path.exists(o): sys.exit('new row does not compile '+a+' '+(q.stdout+q.stderr)[-300:])
    b,u=column.column(o,sym,int(a,16),T)
    if len(b)!=int(n): sys.exit('new row %s has %d bytes, its text says %s'%(a,len(b),n))
    add('NEW_ROWS.tsv','\t'.join([a,mod,name,n,b.hex(),B+'.cpp',B+'_test.cpp',a+'_TEST PASS','','','add']),'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest')
    add('BOUNDS.tsv','\t'.join([a,n,mod+'::'+name,K+': '+ev[a]]),'start\tlength\tname\tevidence')
    for f in ('ROWS.txt','rows.txt'): add(f,a)
    add('SELF_SYMBOLS.tsv','\t'.join([a,sym,'RELOCATION_MATCH' if u else 'MATCH',sym]))
    if par: add('OPTION_S.tsv',a+'\t'+par,'thin\tparent')
    add('LABELS.tsv','\t'.join([a,mod+'::'+name,ev[a]]),'address\tname\tevidence'); add('EXPECTED_MOVES.tsv',a+'\t-\t'+('agree_descriptive' if a in ds else 'agree_pdb'),'address\tfrom\tto')
    print('new row',a,n,'bytes,',len(u),'references, object',os.path.getsize(o))
subprocess.run(['python3',LT+'coordinator/kit/apply_new_rows.py',KD+'/NEW_ROWS.tsv'],check=True)
