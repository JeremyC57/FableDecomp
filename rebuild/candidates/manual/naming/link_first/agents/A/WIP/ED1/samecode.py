"""samecode.py [table.md] : each pair 'row ... same code as 0xHOME': retail bytes over the manifest size of the row, relative operands resolved to absolute targets. SAME = same length and code and the same targets; else the differing targets"""
import sys,os,struct,re,csv
import capstone
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SE=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(n)]
def rd(va,l):
    for vs,v,rs,ro in SE:
        if v<=va-0x400000<v+max(vs,rs): return E[ro+va-0x400000-v:][:l]
import bisect
AD=sorted({int(l[:8],16) for l in open('rebuild/manifest/functions.tsv',errors='replace') if re.match('[0-9a-f]{8}\t',l)})
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def dis(a):
    """reachable instructions from a (jump tables not followed); (offset, mnemonic, operands with near targets relative, far ones absolute)"""
    todo=[a]; seen={}; end=AD[bisect.bisect_right(AD,a)]
    while todo:
        v=todo.pop()
        while v not in seen and a<=v<end:
            q=next(md.disasm(rd(v,16),v),None)
            if q is None: break
            o=q.op_str; t=int(o,16) if o.startswith('0x') and q.mnemonic[0] in 'cj' else None
            if t is not None and q.mnemonic!='call' and a<=t<end: todo.append(t); o='IN+%x'%(t-a)
            seen[v]=(v-a,q.mnemonic,o,q.size)
            if q.mnemonic in('ret','jmp','int3'): break
            v+=q.size
    return [seen[k] for k in sorted(seen)]
for m in re.finditer(r'(?m)^\| 0x(\w{8}) .*?same code as 0x(\w{8})',open(sys.argv[1]).read()):
    x,y=[dis(int(q,16)) for q in m.groups()]; d=[(p,q) for p,q in zip(x,y) if p!=q]; b=lambda z:z[-1][0]+z[-1][3]
    print(m[1],m[2],b(x),b(y),'SAME' if x==y else 'DIFF %s'%d[:4])
