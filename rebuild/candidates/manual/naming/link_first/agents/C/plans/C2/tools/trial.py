"""trial.py ROW NEWSRC [MAP] [--leaf NEWLEAF] : compile the row at W and NEWSRC with the row's flags; list symbol changes; leafeq of the row's own COMDAT.
A change of a header is tried with FABLE_TRIAL_INC=<dir put before the include path of the NEW compile>."""
import sys,subprocess
from common import *
sys.path.insert(0,W+'/tools/decomp_pipeline')
import verify_and_land as V
def flags(a):
    kv=catalog()[a];f=kv.get('CompilerFlags','')
    return f.split() or ['/O2','/Oy','/W3'],kv
def cc(src,obj,fl,inc=None):
    cmd=([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(['/nologo','/c']+(['/I'+inc] if inc else [])+fl+['/Fo'+obj,src])
    try:
        with open(obj+'.log','w') as o:r=subprocess.run(cmd,stdout=o,stderr=subprocess.STDOUT,env=V.env(),timeout=30)
    except subprocess.TimeoutExpired:print('cl hangs (stopped after 30 s)');return 1
    if r.returncode:print('\n'.join([l.split('\\')[-1][:220] for l in open(obj+'.log',errors='replace').read().splitlines() if 'error' in l][:4]))
    return r.returncode
def syms(obj):
    d={}
    for l in subprocess.run(['objdump','-t',obj],capture_output=True,text=True).stdout.splitlines():
        m=re.search(r'\(sec\s+(-?\d+)\).*0x[0-9a-f]+ (\S+)$',l)
        if m and m.group(2).startswith(('?','_','__')):d[m.group(2)]='def' if int(m.group(1))>0 else 'und'
    return d
if __name__=='__main__':
    a=sys.argv[1];new=sys.argv[2];rest=sys.argv[3:];leaf=None
    if '--leaf' in rest:i=rest.index('--leaf');leaf=rest[i+1];del rest[i:i+2]
    mp=rest[0] if rest else None
    T=ME+'/tmp/t1/';fl,kv=flags(a);src=src_index()[a];o=T+a+'_o';n=T+a+'_n'
    import shutil
    for f,t in((src,o),(new,n)):shutil.copy(f,t+'.cpp')
    if cc(o+'.cpp',o+'.obj',fl) or cc(n+'.cpp',n+'.obj',fl,os.environ.get('FABLE_TRIAL_INC')):sys.exit('compile failed '+' '.join(fl))
    A,B=syms(o+'.obj'),syms(n+'.obj')
    for k in sorted(set(A)|set(B)):
        if A.get(k)!=B.get(k):print('  %s  %s -> %s'%(k,A.get(k),B.get(k)))
    s=own(a);s2=leaf or s
    mpf=mp or n+'.map'
    if not mp:open(mpf,'w').write('old\tnew\n')
    K=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/'
    lm=subprocess.run(['python3',K+'lmap.py',o+'.obj',n+'.obj',mpf],capture_output=True,text=True).stdout
    open(n+'.gmap','w').write(open(mpf).read()+'\n'.join('\t'.join(l.split()) for l in lm.splitlines() if l.startswith('$'))+'\n');mpf=n+'.gmap'
    r=subprocess.run(['python3',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/leafeq.py','--retail-addr',a,o+'.obj',n+'.obj',s,s2,mpf],capture_output=True,text=True)
    print(a,'flags',' '.join(fl),'|',(r.stdout+r.stderr).strip()[-600:])
