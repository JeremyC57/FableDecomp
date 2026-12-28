"""nohome.py ROW DRAFT [INC|-] [FLAGS|-] : used copies whose name has no home: masked search of their bytes in Fable.exe (0 hits = the body is in no form in the game)"""
import sys,os,re,struct
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):
    os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export S CP_ENV=1; cd %s/tmp1/cp; exec nice -n 12 python3 "$@"'%(S,S),'x',os.path.abspath(__file__)]+sys.argv[1:])
CP=S+'/tmp1/cp/';W=os.environ['W'];A=sys.argv[1:];r,p=A[:2];inc=A[2] if len(A)>2 and A[2]!='-' else None;fl=A[3] if len(A)>3 and A[3]!='-' else None
TDO=CP+'mech/nh%d'%os.getpid();sys.argv=['x','/dev/null',TDO,'1'];sys.path.insert(0,CP)
import mech;from neqx import read,rd;os.makedirs(mech.TD,exist_ok=True);t=mech.t
os.environ['FABLE_HDR_OVERLAY']=os.pathsep.join(x for x in (inc,CP+'out/drafts/inc_merged',W+'/rebuild/include') if x);mech.E=mech.V.env()
mech.comp([(r+'_d',open(p,errors='surrogateescape').read(),tuple(f for f in fl.split() if f not in mech.DROP) if fl is not None else mech.flg(r))])
s,Y=read(mech.TD+'/%s_d.obj'%r);ref={sn for q in s.values() if q[0][:6]!='.debug' for k,sn,ty in q[2]}
IMG=rd(0x401000,0xe00000) or b''
for y in Y:
    n=y[0]
    if y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and n in ref and not t.get(n) and not mech.M.get(mech.mk(n)) and '?A0x' not in n:
        b=s[y[2]][1][y[1]:];R=[(k-y[1],sn,ty) for k,sn,ty in s[y[2]][2] if k>=y[1]];m=set()
        for k,_,_ in R:m|=set(range(k,k+4))
        rx=b''.join(b'[\\x00-\\xff]' if i in m else re.escape(b[i:i+1]) for i in range(len(b)))
        H=[0x401000+x.start() for x in re.finditer(b'(?s)'+rx,IMG)]
        good=[]
        for h in H:
            ok=1
            for k,sn,ty in R:
                e=struct.unpack('<I',IMG[h-0x401000+k:h-0x401000+k+4])[0];tg=(e+h+k+4)&0xffffffff if ty==20 else (e-struct.unpack_from('<I',b,k)[0])&0xffffffff
                hh=set(t.get(sn,()))|mech.M.get(mech.mk(sn),set())
                if hh and '%08x'%tg not in hh:ok=0
            if ok:good.append(h)
        print(r,len(b),n[:120],'| same bytes at',len(H),'| with right callees',len(good),['%08x'%h for h in (good or H)[:6]],[x[1][:60] for x in R] if not good else '')
import shutil;shutil.rmtree(TDO)
