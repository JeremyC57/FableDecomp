# comp.py [ROW..]: compiles src/ROW.cpp (and HEAD's text once) with the row's flags -> obj/n, obj/h ; rows with a host are compiled as they stand
import os,sys,re,subprocess
S='SCRATCH';L=S+'/lanes/CB3/';X=L+'ne1/';H=S+'/wt_cb3_t/';LT=H+'tools/decomp_pipeline/linux_lane/lane_tools'
os.chdir(H);sys.path[:0]=[LT+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.');ONLY=1;rows=sys.argv[1:] or [l.strip() for l in open(X+'rows0.txt')]
CE={q[0]:q[3].split() for q in(l.rstrip('\n').split('\t') for l in open(X+'ce.tsv')) if len(q)>3 and q[1]=='CompilerFlags'}
for f in os.listdir(X+'hdr'):
    d=X+'t/rebuild/include/engine/'+f
    if os.path.lexists(d):os.remove(d)
    open(d,'w').write(open(X+'hdr/'+f).read())
for f in os.listdir(X+'src'):
    r=f[:8];d=X+'t/rebuild/src/compiled/'+ent[r]['Source']
    t=open(X+'src/'+f,errors='surrogateescape').read()
    if not os.path.islink(d) and os.path.exists(d) and open(d,errors='surrogateescape').read()==t:continue
    if os.path.lexists(d):os.remove(d)
    open(d,'w',errors='surrogateescape').write(t)
def cc(tree,r,o,fl):
    if os.path.exists(o):os.remove(o)
    p=subprocess.run(['timeout','90','nice','-n','19','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+[f for f in fl if f not in('none','(none)','-')],capture_output=True,text=True,errors='replace',cwd=tree,env=dict(os.environ,FABLE_ROOT=tree,W=tree,C32X_CC_TIMEOUT='80'))
    if not os.path.exists(o):print(r,tree[-6:],'NOOBJ',p.returncode,'\n   '.join(x for x in (p.stdout+p.stderr).split('\n') if re.search(r"error [CLD]\d|Error:",x))[:900],flush=True)
for r in rows:
    F=(ent[r].get('CompilerFlags') or '').split()
    if not os.path.exists(X+'obj/h/%s.obj'%r):cc(H,r,X+'obj/h/%s.obj'%r,F)
    cc(X+'t',r,X+'obj/n/%s.obj'%r,CE.get(r,F))
