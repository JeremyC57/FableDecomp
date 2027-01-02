"""statics.py OUT : file-static variables (writable sections) that own functions of two or more separate objects use at the same address of Fable.exe: in a link each object gets its own variable"""
import sys; OUT=sys.argv[1]; sys.argv=['x','y']
exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0]); import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
G=collections.defaultdict(dict); E=collections.defaultdict(dict); n=0
for a in sorted(UN):
    if not os.path.exists(UN[a]): continue
    o=Obj(UN[a]); n+=1; wr={k for k,s in o.sec.items() if s[0].startswith(('.bss','.data'))}
    for r in [a]+THIN.get(a,[]):
        for f in [x for x in BY.get(r,()) if x in o.fn]:
            d,R,sc,v=o.code(f); h=int(r,16); use={}
            for off,sy,t in R:
                nm,sv,ss,cl=sy
                if t!=6 or off<0 or off+4>len(d): continue
                if ss in wr and cl==3 or (ss>0 and ss in wr): use[off]=(nm,sv,cl,'def')
                elif ss==0 and cl==2 and sv: use[off]=(nm,0,cl,'common')
                elif ss<=0 and cl==2: use[off]=(nm,0,cl,'extern')
            if not use: continue
            W={}
            for i in md.disasm(d,h):
                for p in (i.disp_offset,i.imm_offset):
                    if p and i.address-h+p in use: W[i.address-h+p]=bool(p==i.disp_offset and i.operands and i.operands[0].type==3 and i.operands[0].access&2)
            for off,(nm,sv,cl,k) in use.items():
                w=struct.unpack('<I',rd(h+off,4))[0]; x=(w-struct.unpack_from('<I',d,off)[0])&0xffffffff
                if cl==3: x-=0 if not nm.startswith(('.bss','.data')) else 0; L=G
                else: L=E
                e=L[x].setdefault(a,[nm,False,set(),k]); e[1]|=W.get(off,False); e[2].add(r)
print('objects',n)
pickle.dump((dict(G),dict(E)),open(OUT+'.pkl','wb')); c=collections.Counter(); out=open(OUT+'.tsv','w')
for x,D in sorted(G.items()):
    ext=E.get(x,{}); k=(len(D)>1)*1+(len(ext)>0)*2
    if not k: c['one object only']+=1; continue
    wrt=any(e[1] for e in list(D.values())+list(ext.values())); c[('several objects' if k&1 else 'one static, others extern',' written' if wrt else ' not written by these functions')]+=1
    out.write('\t'.join(('%08x'%x,'/'.join(sorted({e[0] for e in D.values()}))[:120],'written' if wrt else '-','static in: '+' '.join(sorted('%s%s'%(a,'*' if e[1] else '') for a,e in D.items())),'extern in: '+' '.join(sorted('%s%s'%(a,'*' if e[1] else '') for a,e in ext.items()))[:400]))+'\n')
for k,v in c.items(): print(v,k)
