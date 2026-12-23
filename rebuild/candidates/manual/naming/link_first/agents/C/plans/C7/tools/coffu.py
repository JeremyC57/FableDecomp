"""coffu.py: COFF reader, compile helper (counts the compiled rows in tmp/compiled.txt), compare of a function with retail and of two objects"""
import struct,os,subprocess,re,sys
from base import W,S,ME
T=ME
class Exe:
    def __init__(s): s.b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
CC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
def coff(p):
    b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
    nm=lambda x: b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
    sy={}; i=0; sel={}
    while i<n:
        o=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); sy[i]=dict(name=nm(b[o:o+8]).decode('latin1'),sec=s,val=v,cls=c)
        if c==3 and a and v==0 and s>0: sel.setdefault(s,b[o+18+14])
        i+=1+a
    F={}
    for j in range(ns):
        h=20+40*j; sz,po,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16); fl=struct.unpack_from('<I',b,h+36)[0]
        F[j+1]=dict(data=b[po:po+sz] if po else b'',rel=[struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr)],fl=fl,name=b[h:h+8].rstrip(b'\0').decode('latin1'),sel=sel.get(j+1) if fl&0x1000 else None)
    return F,sy
def funcs(p):
    """{name: (bytes with zeroed relocs, [(offset,type,symbol,addend)], selection)} of the external function symbols"""
    F,sy=coff(p); R={}
    for i,s in sy.items():
        if s['sec']>0 and s['cls']==2 and F[s['sec']]['name'].startswith('.text'):
            q=F[s['sec']]; o=s['val']; end=min([t['val'] for t in sy.values() if t['sec']==s['sec'] and t['cls']==2 and t['val']>o] or [len(q['data'])])
            d=bytearray(q['data'][o:end]); L=[]
            for a,si,ty in q['rel']:
                if o<=a<end:
                    ad=struct.unpack_from('<i',q['data'],a)[0]; d[a-o:a-o+4]=b'\0'*4; L.append((a-o,ty,sy[si]['name'],ad))
            while d and d[-1]in(0x90,0xcc): d.pop()
            R[s['name']]=(bytes(d),L,q['sel'])
    return R
def refs(p):
    F,sy=coff(p); return {s['name'] for s in sy.values() if s['cls']==2}
def cc(src,obj,flags=(),root=W,toolset=None):
    open(T+'/data/compiles.txt','a').write(os.path.basename(src)+'\n')
    e=dict(os.environ,FABLE_ROOT=root,C32X_CC_TIMEOUT='25')
    if toolset is not None: e['C32X_TOOLSET']=toolset
    r=subprocess.run(['nice','-n','15','python3','-I',CC,src,obj]+list(flags),capture_output=True,text=True,env=e)
    return r.returncode==0 and os.path.exists(obj), r.stdout+r.stderr
def flags_of(kv): return [f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3','none','(none)')]
def vs_retail(fn,va,exe):
    """'' when the function's bytes equal retail at va (relocations left out), else the first difference; and {symbol: retail target}"""
    d,L,_=fn; raw=bytearray(exe.b[va-0x400000:va-0x400000+len(d)]); tg={}
    for o,ty,s,ad in L:
        v=struct.unpack_from('<i',raw,o)[0]; tg.setdefault(s,set()).add(((va+o+4+v-ad) if ty==0x14 else v-ad)&0xffffffff); raw[o:o+4]=b'\0'*4
    if bytes(raw)==d: return '',tg
    return next(('+%x'%i for i in range(len(d)) if i>=len(raw) or raw[i]!=d[i])),tg
