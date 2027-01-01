"""sieve.py SCAN OBJDIR OUT : for each used pair that differs: what the copy has too much or too little against Fable.exe, by machine:
 callees (as a multiset, by address; a name without an address is reported), constants (numbers that are no stack place, and the values of the float constants read), places read/written outside the stack, number of conditional jumps and loops.
 Result 'form' = nothing found (still to be read), otherwise the list of findings (to be read first)."""
import sys,os,csv,re,struct,hashlib; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used')
import show; from show import *
def num(t): return [int(x,16) if x.startswith('0x') else int(x) for x in re.findall(r'(?<![\w.])(0x[0-9a-f]+|\d+)(?![\w.])',t)]
def fv(mn,a):
    b=rd(a,8 if 'qword' in mn else 4); return 'f'+(b or b'').hex()
def feat(L,home,o=None,n=None):
    c=collections.Counter(); k=collections.Counter(); d=collections.Counter(); j=0; fo=[]
    rel={p:(y,t) for p,y,t in o.code(n)[1]} if o else {}
    data=o.code(n)[0] if o else None
    it=list(M.MD.disasm(data,0)) if o else [L[p] for p in sorted(L)]
    for i in it:
        m=i.mnemonic
        if re.match(r'f(add|sub|mul|div|com|ucom|sqrt|abs|chs|patan|sin|cos|ist)',m): fo.append(re.sub(r'(com|ucom|ist).*',r'\1',m)+('' if 'ptr' in i.op_str else '(st)'))
        q=next((p for p in rel if i.address<=p<i.address+i.size),None) if o else None; sym=None
        if q is not None:
            y,ty=rel[q]; ad=struct.unpack_from('<I',data,q)[0]; sym=(y,ty,ad)
        if m in('call','jmp') and i.operands and i.operands[0].type==x86.X86_OP_IMM:
            if o:
                if sym:
                    nme=ah(sym[0][0]); h=min(T[nme]) if T.get(nme) else 'NONE:'+nme; c[h]+=1
            else:
                t=i.operands[0].imm
                if m=='call' or '%08x'%t in BY and not(home<t<home+0x3000 and m=='jmp' and '%08x'%t not in BY): c['%08x'%t]+=1
            continue
        if i.group(M.capstone.CS_GRP_JUMP):
            if m!='jmp': j+=1
            continue
        for op in i.operands:
            if op.type==x86.X86_OP_IMM:
                v=op.imm&0xffffffff
                if sym and v==sym[2] and sym[1]!=20: nme=ah(sym[0][0]); k['@'+(min(T[nme]) if T.get(nme) else 'own:'+('' if nme.startswith('$') else nme))+('+%x'%v if v else '')]+=1; continue
                r=i.operands[0]
                if r.type==x86.X86_OP_REG and i.reg_name(r.reg)=='esp' or m=='ret': continue
                if not o and 0x401000<=v<0x1c00000: k['@%08x'%v]+=1
                else: k['%x'%v]+=1
            elif op.type==x86.X86_OP_MEM:
                b=i.reg_name(op.mem.base) if op.mem.base else ''; v=op.mem.disp&0xffffffff
                if b in('esp','ebp') and not(b=='ebp' and False): 
                    if b=='esp' or -0x400<op.mem.disp<0x60: continue
                if sym and v==sym[2]:
                    nme=ah(sym[0][0])
                    if T.get(nme): k['@%08x'%((int(min(T[nme]),16)+v)&0xffffffff)]+=1
                    elif nme.startswith('__real@'): x=bytes.fromhex(nme[7:7+(8 if len(nme)<16 else 16)])[::-1]; k['f'+x.hex()]+=1
                    else: k['@own:'+nme]+=1
                elif not o and 0x401000<=v<0x1c00000:
                    k[fv(i.op_str,v) if m.startswith('f') and v>=0x1220000 and v<0x1370000 else '@%08x'%v]+=1
                else: d['%x'%v]+=1
    return c,k,d,j,fo
if __name__=='__main__':
    SC=list(csv.DictReader(open(X[0],encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); out=['home\trow\tgroup\tfinding\tfunction']; cn=collections.Counter(); ce={}
    for r in SC:
        if r['state']=='equal' or r['used_now'] not in('by the row','through others'): continue
        h,a=r['home'],r['row']; o=Ob(X[1]+'/%s.obj'%a); n=ah(r['function_RS4']); n=n if n in o.fn else r['function_RS4']
        if h not in ce: L,seen=flen(int(h,16)); ce[h]=feat(seen,int(h,16))
        e=ce[h]; f=feat(None,int(h,16),o,n); F=[]
        for w,x,y in(('calls',e[0],f[0]),('constants',e[1],f[1]),('places',e[2],f[2])):
            if w=='places': x,y=({z for z in t if z!='0'} for t in(x,y)); m1,m2=sorted(x-y),sorted(y-x)
            elif w=='constants': m1,m2=sorted(z for z in x if z not in y and z not in('0','1')),sorted(z for z in y if z not in x and z not in('0','1'))
            else: m1,m2=['%s*%d'%q for q in sorted((x-y).items())],['%s*%d'%q for q in sorted((y-x).items())]
            if m1 or m2: F.append(w+': Fable.exe '+(' '.join(m1) or '-')+' / copy '+(' '.join(z[:80] for z in m2) or '-'))
        if e[3]!=f[3]: F.append('jumps: %d / %d'%(e[3],f[3]))
        if e[4]!=f[4]: F.append('float order: %d / %d steps'%(len(e[4]),len(f[4])))
        d,R,_,_=o.code(n); g=hashlib.md5(d+repr([(p,min(T[ah(y[0])]) if T.get(ah(y[0])) else re.sub(r'\$T?\d+','$',y[0]),t) for p,y,t in R]).encode()).hexdigest()[:8]
        cn['form' if not F else 'finding']+=1; out.append('\t'.join((h,a,g,'; '.join(F) or 'form',r['function_RS4'][:200])))
    open(X[2],'w',encoding='latin1',errors='replace').write('\n'.join(out)+'\n'); print(cn)
