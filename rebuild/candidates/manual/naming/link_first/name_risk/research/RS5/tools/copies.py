"""For a symbol an object defines: compare its code with retail at an address, relocation fields masked, and list where its relocations lead.
result: ('equal'|'relocs'|'bytes@off'|'none', kind)"""
from db import *
pe=L.PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe')
_o={}
def obj(a):
    if a not in _o:
        p=LP+'/obj/%s.obj'%a
        _o[a]=L.Obj(open(p,'rb').read()) if os.path.exists(p) else None
    return _o[a]
def func(o,name):
    """(section, offset, end, storage class)"""
    b=bl(name)
    for i,(nm,sec,val,scl,isf) in o.syms.items():
        if sec>0 and scl in(2,3) and bl(nm)==b:
            code=o.secs[sec-1][9]&0x20
            cut=[v for n,s,v,c,f in o.syms.values() if s==sec and v>val and c in(2,3) and (not code or f)]
            return sec,val,min(cut,default=o.secs[sec-1][3]),scl
    return None
def comdat(o,sec):
    return bool(o.secs[sec-1][9]&0x1000)
def relocs(o,name):
    f=func(o,name)
    if not f: return []
    sec,off,end,_=f
    return [(ra-off,o.syms[si][0],rt) for ra,si,rt in o.relocs(sec) if off<=ra<end]
def cmp(a,name,va):
    o=obj(a)
    if not o: return ('noobj','')
    f=func(o,name)
    if not f: return ('none','')
    sec,off,end,scl=f
    kind='static' if scl==3 else 'pick' if comdat(o,sec) else 'strong'
    d=o.data(sec)[off:end]; mask=set(); R=[]
    for ra,si,rt in o.relocs(sec):
        if off<=ra<end:
            n=L.REL_SIZE.get(rt,4); mask.update(range(ra-off,ra-off+n)); R.append((ra-off,o.syms[si][0],rt,o.syms[si]))
    e=len(d)
    while e and e-1 not in mask and d[e-1] in(0xcc,0x90): e-=1
    r=pe.read(va,e)
    bad=next((i for i in range(e) if i>=len(r) or (i not in mask and d[i]!=r[i])),None)
    if bad is not None: return ('bytes@%x/%x'%(bad,e),kind)
    # relocation targets: known name -> address must agree
    wrong=[]
    for ro,nm,rt,sy in R:
        if rt not in(6,0x14): continue
        add=int.from_bytes(d[ro:ro+4],'little'); hold=int.from_bytes(r[ro:ro+4],'little')
        t=(hold+va+ro+4-add if rt==0x14 else hold-add)&0xffffffff
        ks=rowsof.get(bl(nm),[])
        if len(ks)==1 and int(ks[0],16)!=t: wrong.append('%s->%08x'%(nm,t))
    return ('equal' if not wrong else 'callee:'+';'.join(wrong)[:200],kind)
