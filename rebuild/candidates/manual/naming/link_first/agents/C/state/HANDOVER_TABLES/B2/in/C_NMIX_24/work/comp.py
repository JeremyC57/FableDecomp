"""comp.py [ROW..]: lays in/C_NMIX_24 into ov/n, compiles each row there (obj/n) and once at HEAD (obj/h) with cc.py, the catalog's flags and the kit's flag lines"""
import os,sys,re,subprocess,shutil
X=os.environ['X']+'/'; I=os.environ['I']+'/'; T=os.environ['T']; N=os.environ['N']; sys.path[:0]=[os.environ['LT']+'/naming_batch']; os.chdir(T); import census_pairs as CP
ent=CP.catalog('.'); rows=sys.argv[1:] or open(I+'rows.txt').read().split(); [os.makedirs(X+'obj/'+d,exist_ok=True) for d in'hn']
CE={q[0]:q[3] for q in(l.rstrip('\n').split('\t') for l in open(I+'CATALOG_EDITS.tsv')) if len(q)>3 and q[1]=='CompilerFlags'}
new={os.path.basename(p):p for p in open(I+'NEW').read().split()}
def lay(s,d):
    b=open(s,'rb').read()
    if not os.path.exists(d) or open(d,'rb').read()!=b: os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(b)
for f in os.listdir(I+'hdr'): lay(I+'hdr/'+f,N+'/'+new.get(f,'rebuild/include/engine/'+f))
for f in os.listdir(X+'in_accepted/hdr'):      # a header of the accepted input that left hdr/ : HEAD's text again
    if not os.path.exists(I+'hdr/'+f) and os.path.exists(T+'/rebuild/include/engine/'+f): lay(T+'/rebuild/include/engine/'+f,N+'/rebuild/include/engine/'+f)
for a in open(I+'rows.txt').read().split():
    p=I+'src/'+a+'.cpp'; q='/rebuild/src/compiled/'+ent[a]['Source']; lay(p if os.path.exists(p) else T+q,N+q)
def cc(t,a,o,fl):
    if os.path.exists(o): os.remove(o)
    p=subprocess.run(['timeout','90','nice','-n','19','python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+[f for f in fl.split() if f not in('none','(none)','-')],capture_output=True,text=True,errors='replace',cwd=t,env=dict(os.environ,FABLE_ROOT=t,FABLE_REPO=t,W=t,C32X_CC_TIMEOUT='80',C32X_TOOLSET=ent[a].get('Compiler','')) if ent[a].get('Compiler') else dict(os.environ,FABLE_ROOT=t,FABLE_REPO=t,W=t,C32X_CC_TIMEOUT='80'))
    if not os.path.exists(o): print(a,t[-1],'NOOBJ',p.returncode,'\n   '.join(x for x in (p.stdout+p.stderr).split('\n') if re.search(r"error [CLD]\d|Error:",x))[:900],flush=True)
n=0
for a in rows:
    F=ent[a].get('CompilerFlags') or ''
    if not os.path.exists(X+f'obj/h/{a}.obj'): cc(T,a,X+f'obj/h/{a}.obj',F)
    cc(N,a,X+f'obj/n/{a}.obj',CE.get(a,F)); n+=os.path.exists(X+f'obj/n/{a}.obj')
print('compiled',n,'of',len(rows),'toolset',[a for a in rows if ent[a].get('Compiler')])
