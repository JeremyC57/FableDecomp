"""triage.py AFTER.tsv OUT : doubles that stand behind their home and differ (or unknown): call targets, constants and size of the copy (lp5 object, older than the head) against Fable.exe's function at the home"""
import sys,os,re,collections; AR=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
import capstone
def consts(ins,skip):   # immediates and displacements that are no address and no stack slot
    c=collections.Counter()
    for i in ins:
        if i.address in skip or i.group(capstone.CS_GRP_JUMP) or i.group(capstone.CS_GRP_CALL) and i.op_str.startswith('0x'): continue
        t=re.sub(r'\[e[sb]p[^\]]*\]','',i.op_str)
        if re.match(r'(esp|ebp),',t): continue
        for m in re.findall(r'(?<![\w])(-? ?0x[0-9a-f]+|-? ?\d+)\b',t):
            v=int(m.replace(' ',''),0)
            if abs(v)>1 and not 0x401000<=v<0x1c00000: c[v]+=1
    return c
out=[]
for l in open(AR[0]):
    q=l.rstrip('\n').split('\t'); row,home,st,n=q[0],q[1],q[4],q[6]
    if st=='equal': continue
    try:
        o=Ob(os.environ['S']+'/lanes/LK2/lp5/obj/%s.obj'%row); f=ah(n); d,R,sc,v=o.code(f); d=d.rstrip(b'\xcc'); L,seen=flen(int(home,16))
    except Exception as e: out.append((0,row,home,'?','?','-','-','not read: %r'%e,n)); continue
    H=int(home,16); ex=[seen[p] for p in sorted(seen)]; size=L
    ec=collections.Counter('%08x'%int(i.op_str,16) for i in ex if i.op_str.startswith('0x') and (i.mnemonic=='call' or i.mnemonic[0]=='j' and not H<=int(i.op_str,16)<H+L))
    rest=ec.copy(); extra=[]; M.MD.detail=True
    for p,y,t in R:
        if t!=20 or y[2]==sc: continue
        z=T.get(ah(y[0]),set()); g=next((a for a in z if rest[a]>0),None)
        if g: rest[g]-=1
        else: extra.append((y[0][:70]+(' (%s)'%'/'.join(sorted(z)[:2]) if z else ' (own body)' if y[0] in o.def_ and o.def_[y[0]][0]>0 else ' (NOWHERE)')))
    miss=['%s %s'%(a,nm(a)[:60]) for a,k in rest.items() if k>0]
    rl={p for p,_,_ in R}; oi=list(M.MD.disasm(d,0)); so={i.address for i in oi if any(i.address<=p<i.address+i.size for p in rl)}
    a,b=consts(ex,set()),consts(oi,so); dc=sorted(set(a)-set(b)),sorted(set(b)-set(a))
    half=len(d)*2<size; cls='1 call to a name without address' if any('NOWHERE' in e for e in extra) else '2 less than half' if half else '3 other callees' if extra and miss else '4 calls missing or added' if extra or miss else '5 constants' if dc[0] or dc[1] else '6 same calls and constants'
    out.append((cls,row,home,size,len(d),'; '.join(sorted(set(miss)))[:300] or '-','; '.join(sorted(set(extra)))[:300] or '-','exe only %s, copy only %s'%(','.join('%x'%x for x in dc[0][:12]),','.join('%x'%x for x in dc[1][:12])) if dc[0] or dc[1] else '-',n))
out.sort(key=lambda x:(str(x[0]),x[2]))
open(AR[1],'w').write('class\trow\thome\tsize_exe\tsize_copy\tcalls only in Fable.exe\tcalls only in the copy\tconstants\tname\n'+''.join('\t'.join(map(str,x))+'\n' for x in out))
print(collections.Counter(str(x[0]) for x in out))
