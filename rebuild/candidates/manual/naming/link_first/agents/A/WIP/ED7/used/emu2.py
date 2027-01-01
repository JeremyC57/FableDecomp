"""emu2.py : RS4's emulator (research/RS4/tools/emu.py) over the pairs of SCAN.tsv that still differ: objects of L/w/used/obj, names and addresses of today's tables. -> EMU.tsv: home row verdict runs coverage difference; and the sizes, callees, field offsets, constants that only one side has"""
import sys,os,csv,collections,re,struct; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); S=os.environ['S']
import scan; from scan import T,BY,Ob,ah,rd,L7,K7
H=S+'/research/RS4/'; sys.path[:0]=[H+'work/py',H+'tools']; import emu as M, copies2 as K
K.D=L7+'w/used/obj/'
M.names=lambda: {n:int(min(a),16) for n,a in T.items() if len(a)==1}
import pickle; from capstone import x86
E=M.Emu(); E.defs={}                                  # no body from another object of December
def flen(h):
    """length of Fable.exe's function: flow from the entry to the last reached instruction"""
    code=rd(h,0x4000); seen={}; todo=[0]; end=0
    while todo:
        p=todo.pop()
        while p not in seen and p<len(code)-16:
            i=next(M.MD.disasm(code[p:p+16],h+p,1),None)
            if not i: break
            seen[p]=i; end=max(end,p+i.size); o=i.operands
            if i.group(M.capstone.CS_GRP_JUMP):
                if o and o[0].type==x86.X86_OP_IMM:
                    t=o[0].imm-h
                    if i.mnemonic=='jmp':
                        if 0<=t<0x4000 and '%08x'%(t+h) not in BY: p=t; continue
                        break
                    if 0<=t<0x4000: todo.append(t)
                else: break
            elif i.mnemonic in('ret','int3'): break
            p+=i.size
    return end,seen
def facts(ins,tgt):
    c=collections.Counter(); 
    for i in ins:
        for o in i.operands:
            if o.type==x86.X86_OP_MEM and o.mem.base not in(x86.X86_REG_ESP,x86.X86_REG_EBP,0) and o.mem.disp: c['+%x'%(o.mem.disp&0xffffffff)]+=1
            if o.type==x86.X86_OP_IMM and not i.group(M.capstone.CS_GRP_JUMP) and not i.group(M.capstone.CS_GRP_CALL) and abs(o.imm)>1 and i.mnemonic not in('ret',) and not (i.mnemonic in('add','sub') and i.operands[0].type==x86.X86_OP_REG and i.operands[0].reg==x86.X86_REG_ESP): c['#%x'%(o.imm&0xffffffff)]+=1
    for t in tgt: c['@'+t]+=1
    return c
if __name__=='__main__':
    R=list(csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)); D=[r for r in R if r['state'] in('differs','unknown')]; out=[('home','row','state','used_now','copy_size','retail_size','emu','runs','coverage','emu_detail','only_retail','only_copy','function')]
    fs=sorted({r['function_RS4'] for r in D}); und={}
    for blk in M.subprocess.run(['llvm-undname'],input='\n'.join(fs)+'\n',capture_output=True,text=True).stdout.split('\n\n'):
        w=blk.strip().split('\n'); 
        if len(w)>1: und[w[0]]=w[1]
    nm=lambda a: sorted(BY.get('%08x'%a,['%08x'%a]))[0]
    for r in D:
        h=int(r['home'],16); o=Ob(L7+'w/used/obj/%s.obj'%r['row']); n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; d,Rl,sc,v=o.code(n); L,seen=flen(h); real=next((x for x in E.ob(r['row']).ext if ah(x.decode('latin1'))==n),None)
        hc=[i for i in seen.values()]; ht=[nm(i.operands[0].imm) for i in hc if i.operands and i.operands[0].type==x86.X86_OP_IMM and (i.group(M.capstone.CS_GRP_CALL) or (i.mnemonic=='jmp' and not h<=i.operands[0].imm<h+L))]
        rel={p for p,_,_ in Rl}; ci=[i for i in M.MD.disasm(d,0) if not any(p in rel for p in range(i.address,i.address+i.size))]; ct=[(sorted(BY[min(T[ah(y[0])])])[0] if T.get(ah(y[0])) else y[0]) for p,y,t in Rl if t==20 and y[2]!=sc]
        hi=[i for i in hc if not any(0x400000<=(o_.imm if o_.type==x86.X86_OP_IMM else o_.mem.disp if o_.type==x86.X86_OP_MEM else 0)<0x1c00000 for o_ in i.operands)]
        a,b=facts(hi,ht),facts(ci,ct)
        try: vd,us,cv,df=M.compare(E,h,r['row'],real.decode('latin1'),rd(h,L),d,M.rkind(und.get(r['function_RS4'],'')))
        except Exception as x: vd,us,cv,df='error',0,'',repr(x)[:120]
        f=lambda c:' '.join('%s%s'%(k[:70],'*%d'%q if q>1 else '') for k,q in sorted(c.items(),key=lambda x:x[0]))
        out.append((r['home'],r['row'],r['state'],r['used_now'],r['copy_size'],L,vd,us,cv,df.replace('\t',' ')[:300],f(a-b)[:900],f(b-a)[:900],r['function_RS4']))
    open(K7+'used/EMU.tsv','w').write('\n'.join('\t'.join(str(c) for c in l) for l in out)+'\n'); print(collections.Counter((l[6],l[2]) for l in out[1:]))
