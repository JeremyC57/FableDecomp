# cmp.py <groupdir> : objcmp HEAD v new for every units.tsv row -> groupdir/objcmp/<addr>.txt + OBJCMP.tsv (addr verdict n_renames)
import sys,json,os,subprocess,re,io,contextlib
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
os.environ.setdefault('FABLE_ROOT','/home/user/FableDecomp')
import verify_and_land as V
def gsym(obj,leaf):
    try:
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()): return V.obj_text(obj,leaf)[2]
    except Exception: return leaf
G=sys.argv[1]; R='/home/user/FableDecomp'; OC=R+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/work/objcmp.py'
selfs={}
for l in open(R+'/rebuild/oracles/self_symbols.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); 
    if len(q)>1 and q[1]: selfs[q[0]]=q[1]
hp={e['address']:e for e in json.load(open(G+'/head/payload.json'))['result']['authored']}
np_={e['address']:e for e in json.load(open(G+'/new/payload.json'))['result']['authored']}
os.makedirs(G+'/objcmp',exist_ok=True); out=['address\tverdict\told_sym\tnew_sym\trenames']
def syms(obj):
    r=subprocess.run(['python3','-I',OC,obj,obj],capture_output=True,text=True); return r.stdout+r.stderr
for a in np_:
    ho=f'{G}/whead/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; no=f'{G}/wnew/{a[:2]}/{a[2:4]}/{a}/{a}.obj'
    if not (os.path.exists(ho) and os.path.exists(no)): out.append(f'{a}\tNO_OBJECT\t\t\t'); continue
    olds=gsym(ho,hp[a]['leaf']); news=gsym(no,np_[a]['leaf'])
    def run(o,n): return subprocess.run(['python3','-I',OC,ho,no,o,n],capture_output=True,text=True)
    r=run(olds,news)
    if r.returncode==2 and not olds.startswith('?'):
        # HEAD leaf is a bare name: find the single symbol containing it
        import struct
        pass
    txt=r.stdout+r.stderr; open(f'{G}/objcmp/{a}.txt','w').write(txt)
    v='SAME' if r.returncode==0 else ('DIFF' if r.returncode==1 else 'USAGE')
    out.append(f'{a}\t{v}\t{olds}\t{news}\t{len(re.findall(r"^rename",txt,re.M))}')
open(G+'/OBJCMP.tsv','w').write('\n'.join(out)+'\n'); print('\n'.join(x[:160] for x in out))
