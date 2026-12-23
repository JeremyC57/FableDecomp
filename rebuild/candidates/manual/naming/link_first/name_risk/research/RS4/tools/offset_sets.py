# offset_sets.py: used copies of ANY shape that read a member offset (0x10 and up, not through esp or ebp) which Fable.exe does not read, and the other way round.
# Most hits are inlining (the copy passes the address of a member, retail reads inside it). Uses const_diff.py. Result: $S/pd/offs2.tsv.
import sys,os,csv,re,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from const_diff import *
def homef(a):
    b=ret(a,6000); far=0; out=[]
    for i in md.disasm(b,0):
        out.append(i)
        if X.X86_GRP_JUMP in i.groups and i.operands and i.operands[0].type==X.X86_OP_IMM:
            t=i.operands[0].imm
            if 0<t<6000 and i.mnemonic!='jmp': far=max(far,t)
            elif i.mnemonic=='jmp' and i.address<t<i.address+2000: far=max(far,t)
        if (i.mnemonic.startswith('ret') or i.mnemonic=='jmp') and i.address>=far: break
    return out
ST={X.X86_REG_ESP,X.X86_REG_EBP}
def ds(ins,rel=()):
    c=collections.Counter()
    for x in ins:
        if any(x.address<=r<x.address+x.size for r in rel): continue
        for p in x.operands:
            if p.type==X.X86_OP_MEM and p.mem.base and p.mem.base not in ST and p.mem.disp>=0x10: c[p.mem.disp]+=1
    return c
def job2(a):
    row,items=a; p=S+'/lanes/LK2/lp4/obj/%s.obj'%row
    if not os.path.exists(p): return []
    f=load(p); out=[]
    for sym,home,beh,used in items:
        if sym not in f: continue
        cb,rel=f[sym]; A=ds(dis(cb),rel); B=ds(homef(int(home,16)))
        co=set(A)-set(B); ho=set(B)-set(A)
        if co and ho:
            sh={c-h for c in co for h in ho}; best=[d for d in sh if d%4==0 and abs(d)<=0x40 and all((c-d) in B for c in co)]
            out.append((home,row,beh,used,sym,len(co),len(ho),'shift %s'%sorted(best,key=abs)[:2] if best else '-',' '.join(hex(x) for x in sorted(co)[:8]),' '.join(hex(x) for x in sorted(ho)[:8])))
    return out
if __name__=='__main__':
    by=collections.defaultdict(list)
    for x in csv.DictReader(open(S+'/research/RS4/COPIES_CAUSES.tsv'),delimiter='\t',quoting=3):
        if re.fullmatch('[0-9a-f]{8}',x['retail_address']) and x['used_in_the_object']!='no': by[x['row_with_the_copy']].append((x['function'],x['retail_address'],x['behaviour'],x['used_in_the_object']))
    with Pool(2) as P: R=[y for z in P.imap_unordered(job2,by.items(),chunksize=20) for y in z]
    print(len(R),collections.Counter((r[2],r[7]!='-') for r in R))
    with open(S+'/pd/offs2.tsv','w') as f:
        for r in sorted(R,key=lambda r:(r[7]=='-',r[2]!='same',r[4])): f.write('\t'.join(map(str,r))+'\n')
