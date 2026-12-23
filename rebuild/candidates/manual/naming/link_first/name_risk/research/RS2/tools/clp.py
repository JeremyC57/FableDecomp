#!/usr/bin/env python3
"""clp.py: the edited copy of a row through the lane's cl (prefix2, one at a time). judge(addr, text) -> dict: rc, own (own function: every byte
outside relocations equal to retail's exe, relocations at the same places, every relocation's symbol the name of retail's target), tabs {table: verdict}.
Tables are read slot by slot against retail (truth.pkl). `clp.py <addr> ...` = judge the unedited rows (all must be right in 'own')."""
import os,sys,re,pickle,subprocess
from pathlib import Path
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'
os.environ.update(FABLE_ROOT=S+'/wt_gen',WINEPREFIX=S+'/wine/prefix2',WINEARCH='win32',WINEDEBUG='-all',WINEDLLOVERRIDES='mscoree,mshtml=',FABLE_VC71=S+'/wine/vc71rtm',VC71_QFE=S+'/wine/vc71',
 FABLE_VC71_VS2003=S+'/wine/vc71rtm_vs2003',FABLE_OBJDUMP='objdump',FABLE_WINE='wine',LANDVERIFY_WORK=S+'/research/RS2/work/lv',FABLE_VS2003_LIB=S+'/wine/vs2003lib',FABLE_THIRDPARTY=S+'/thirdparty',FABLE_SDK=S+'/sdk',FABLE_VS2003_INCLUDE=S+'/sdk/vs2003/include',
 FABLE_EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe',FABLE_DXSDK_SUM2004=S+'/sdk/dxsdk_sum2004',FABLE_PSDK=S+'/sdk/psdk_feb2003',FABLE_WINDDK_INC=S+'/wine/winddk/3790.1830/inc/wnet',PYTHONDONTWRITEBYTECODE='1'); os.environ.pop('LINK',None)
os.makedirs(R+'lv',exist_ok=True); os.makedirs(R+'cl',exist_ok=True)
sys.dont_write_bytecode=True
sys.path.insert(0,W+'tools/decomp_pipeline'); sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import verify_and_land as V, lkcommon as L, ct
def rt(exe,args,e,_t=100):
    cmd=['nice','-n','10']+([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    try: return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd,124,'','TIMEOUT')
V.run_tool=rt
DB=pickle.load(open(R+'db.pkl','rb')); PE=L.PE(os.environ['FABLE_EXE'])
ROW={}
for l in open(S+'/lanes/LK2/lp4/rows.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); ROW[w[0]]=w
SELF=DB['self']; ADDR={k:{int(x,16) for x in v} for k,v in DB['addr'].items() }
E=lambda n:n and re.sub(r'\?A0x[0-9a-fA-F]{8}','?A0x',n.replace('??_E','??_G'))
def compile(a,text,tag='new',inc=(R+'ov',)):
    p=f'{R}cl/{a}.{tag}.cpp'; o=f'{R}cl/{a}.{tag}.obj'
    open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(text)
    if os.path.exists(o): os.remove(o)
    ts=ROW[a][2]; V.use_toolset(ts); fl=[f for f in ROW[a][3].split() if f not in('/O2','/Oy','/W3','/D_USE_ANSI_CPP') or f=='/O2' and ROW[a][3].split().count('/O2')>1]
    b=list(V.BASE_FLAGS)
    flags=b+fl+['/IZ:'+os.path.abspath(i).replace('/','\\') for i in list(inc)+[os.path.dirname(ct.path(a))]]
    env=V.env(); 
    if inc: env=dict(env); env['INCLUDE']=';'.join('Z:'+i.replace('/','\\') for i in inc)+';'+env.get('INCLUDE','')
    r=V.cl(['/nologo','/c']+flags+V.row_defines(flags)+[f'/Fo{o}',p],env)
    return (r.returncode,(r.stdout or '')+(r.stderr or ''),o)
def func(ob,names):
    for nm,sec,val,scl,_ in ob.syms.values():
        if sec>0 and (nm in names or L.blank(nm) in names):
            d=ob.data(sec); ends=sorted(s[2] for s in ob.syms.values() if s[1]==sec and s[4] and s[2]>val); e=ends[0] if ends else len(d)
            return nm,d[val:e],[(r[0]-val,ob.syms[r[1]][0],r[2]) for r in ob.relocs(sec) if val<=r[0]<e]
def own(a,ob,oldob,new=None):
    me=SELF[a]; nn=new or me; f=func(ob,{nn,L.blank(nn)}); g=func(oldob,{me,L.blank(me)})
    if not f: return 'own function missing'
    _,d,rl=f
    if not g: return 'old object has no own function'
    if len(d)!=len(g[1]): return 'length %d, landed %d'%(len(d),len(g[1]))
    va=int(a,16); ret=PE.read(va,len(d)); m=bytearray(len(d))
    for o,_,_ in rl:
        for k in range(4): m[o+k]=1
    bad=[i for i in range(len(d)) if not m[i] and d[i]!=ret[i]]
    if bad and d!=g[1]: return 'bytes differ at +0x%x (%d)'%(bad[0],len(bad))
    if [(o,t) for o,_,t in rl]!=[(o,t) for o,_,t in g[2]]: return 'relocations differ'
    ch=[]
    for (o,n,t),(_,n0,_) in zip(rl,g[2]):
        if L.blank(n)==L.blank(n0) or re.match(r'\$|__real|\?\?_C',n) : continue
        add=int.from_bytes(d[o:o+4],'little'); v=int.from_bytes(ret[o:o+4],'little'); tg=(va+o+4+v)&0xffffffff if t==0x14 else (v-add)&0xffffffff
        ok=tg in ADDR.get(n,()) or (n.startswith('??_7') and tg in {int(z,16) for z in DB['tables'].get(n,{'addr':[]})['addr']}) or tg in NEW.get(n,()) or (n.startswith('??_7') and (vk(n)==vk(RT.get('%08x'%tg,'')) or REAL.get(RT.get('%08x'%tg),(0,))[0]==n or tg in PT.get(n,())))
        if not ok and n in PDBN:                              # the landed name of the target is no PDB name, the new one is, same class and function
            s0=SELF.get('%08x'%tg,''); pre=lambda q:re.match(r'(\?\?[01]|\?\w+@)([^@]+)@',q)
            if s0 not in PDBN and pre(s0) and pre(n) and pre(s0).groups()==pre(n).groups(): ok=True; CALLEE['%08x'%tg]=(s0,n)
        ch.append(('ok ' if ok else 'BAD ')+n0+' -> '+n+' @%08x'%tg)
    b=[c for c in ch if c.startswith('BAD')]
    return ('call target: '+b[0]) if b else 'same'+(' ('+'; '.join(ch)+')' if ch else '')
NEW={}; CALLEE={}
PDBN=set().union(*[set(v) for v in pickle.load(open(R+'pdbvt.pkl','rb'))[1].values()])
for _t,_x in pickle.load(open(R+'truth.pkl','rb')).items():
    for _a,_l,_p,_s in _x['slots']:
        if _p and _l!=_p: NEW.setdefault(_p,set()).add(int(_a,16))
def tabs(ob):
    out={}
    for nm,sec,val,scl,_ in list(ob.syms.values()):
        if sec>0 and scl==2 and nm.startswith('??_7'):
            rel={r[0]:r for r in ob.relocs(sec)}; n=(len(ob.data(sec))-val)//4
            out[nm]=[ob.syms[rel[val+4*k][1]][0] if val+4*k in rel else None for k in range(n)]
    return out
TR=pickle.load(open(R+'truth.pkl','rb')); REAL=pickle.load(open(R+'real.pkl','rb'))
import virt
RT=pickle.load(open(R+'rtti.pkl','rb')); PT={}
for _t,_x in DB['tables'].items():
    for _z in {_t,(REAL.get(_t) or (None,))[0]}: PT.setdefault(_z,set()).update(int(q,16) for q in _x['addr'])
def vk(n):
    """class and base of a table name, whatever way the base's namespace is abbreviated"""
    n=re.sub(r'\?A0x[0-9a-fA-F]{8}@','',n); a,_,b=n.partition('@6B'); return (a,re.sub(r'\W.*','',b.replace('@','',0).split('@')[0].lstrip('C') and b.split('@')[0]))
INV={v[0]:k for k,v in REAL.items() if v[0] and v[0]!=k}
def want(t): return [E(p or l) for a,l,p,s in TR[t]['slots']]
def tabjudge(a,tb):
    """every wrong or right table the row emitted before, against retail; the table may now have FableWin's name"""
    out={}
    for t,x in DB['tables'].items():
        if a not in x['emit']: continue
        q=REAL.get(t,(None,))[0]; nm=t if t in tb else q if q in tb else None
        if nm is None and q:
            c=[z for z in tb if virt.tcls(z)==virt.tcls(q)]; nm=c[0] if len(c)==1 else None
        if nm is None: out[t]='not emitted'; continue
        w=want(t); em=tb[nm]
        if len(em)!=len(w): out[t]='length %d/%d'%(len(em),len(w)); continue
        b=[k for k in range(len(w)) if E(em[k])!=w[k] and not ((em[k] or '').replace('__purecall','_purecall')==(w[k] or '').replace('__purecall','_purecall'))]
        out[t]='right' if not b else 'slot %d: %s want %s (%d)'%(b[0],em[b[0]],w[b[0]],len(b))
        if out[t]=='right' and nm!=t: out[t]='right as '+nm
    return out
def anytab(tb):
    """every table of the object that retail has and the truth list knows"""
    out={}
    for nm,em in tb.items():
        t=nm if nm in TR else INV.get(nm)
        if not t: continue
        w=want(t); b=[k for k in range(len(w)) if k>=len(em) or E(em[k])!=w[k] and (em[k] or '').lstrip('_')!=(w[k] or '').lstrip('_')]
        out[nm]='length %d/%d'%(len(em),len(w)) if len(em)!=len(w) else 'right' if not b else 'slot %d: %s want %s (%d)'%(b[0],em[b[0]],w[b[0]],len(b))
    return out
def judge(a,text,tag='new',inc=(R+'ov',),new=None,tj=False):
    rc,msg,o=compile(a,text,tag,inc)
    if rc or not os.path.exists(o): return dict(rc=rc or 1,own='',tabs={},msg=(re.search(r'.*error [^\n]*',msg) or [msg[-300:]])[0].strip())
    ob=L.Obj(open(o,'rb').read()); old=L.Obj(open(f'{S}/lanes/LK2/lp4/obj/{a}.obj','rb').read())
    return dict(rc=0,own=own(a,ob,old,new),tabs=tabjudge(a,tabs(ob)) if tj or not new else anytab(tabs(ob)),msg='')
def good(z): return z['rc']==0 and z['own'].startswith('same') and all(v.startswith('right') for v in z['tabs'].values())
if __name__=='__main__':
    for a in sys.argv[1:]:
        t=open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read(); print(a,judge(a,t,'old',()))
