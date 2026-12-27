# ehsc_chk.py FLAGS.tsv: (row, parent, symbol, tie) lines: parent has /EHsc at HEAD and an EH frame; how each row is tied to its parent
import sys,re,os,struct,collections,capstone
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+min(max(vs,rs),rs): return ro+va-0x400000-rv
W=lambda a: struct.unpack_from('<I',d,off(a))[0]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
fl={m.group(1).lower():m.group(0) for m in re.finditer(r"\[pscustomobject\]@\{[^}]*?Address = '([0-9a-fA-F]{8})'.*?\n    \}",ps,re.S)}
siz={}
for f in ('rebuild/oracles/auto-re-candidates.tsv',):
    for l in open(f,encoding='utf-8',errors='replace'):
        c=l.split('\t')
        if len(c)>2 and c[2].isdigit(): siz[c[0].lower()]=int(c[2])
def body(a):
    k='%08x'%a; n=siz.get(k); r=[]
    for x in md.disasm(d[off(a):off(a)+(n or 0x400)],a):
        r.append(x)
        if not n and x.mnemonic=='ret': break
    return r
tx=[s for s in sec if s[0].startswith(b'.text')]
def unwind(par):
    b=body(par); h=[int(x.op_str,16) for x in b[:6] if x.mnemonic=='push' and re.fullmatch('0x1[0-9a-f]{6}',x.op_str)]
    fr=any('fs:' in x.op_str for x in b[:8])
    out=set(); tabs=set()
    for x in b:
        m=re.match(r'dword ptr \[e\w+(?: \+ 0x[0-9a-f]+)?\], (0x1[23][0-9a-f]{5})$',x.op_str)
        if x.mnemonic=='mov' and m: tabs.add(int(m.group(1),16))
    if h:
        H=list(md.disasm(d[off(h[0]):off(h[0])+16],h[0])); fi=[int(x.op_str.split(', ')[1],16) for x in H if x.mnemonic=='mov' and x.op_str.startswith('eax, 0x')]
        if fi and W(fi[0])&0xffffff00==0x19930500:
            for i in range(W(fi[0]+4)):
                a=W(W(fi[0]+8)+8*i+4)
                if a:
                    for y in md.disasm(d[off(a):off(a)+32],a):
                        if y.mnemonic=='jmp' or y.mnemonic=='call': out.add(int(y.op_str,16) if y.op_str.startswith('0x') else 0)
                        if y.mnemonic in('jmp','ret'): break
    return fr,out,tabs
cache={}; tie=collections.Counter(); bad=0
for l in open(sys.argv[1]):
    c=l.rstrip('\n').split('\t'); row,par=int(c[0],16),int(c[1],16)
    if par not in cache:
        cache[par]=unwind(par); e='/EHsc' in fl.get(c[1],''); fr,uw,tb=cache[par]
        print('parent',c[1],'EHsc' if e else 'NO /EHsc','frame' if fr else 'NO FRAME','unwinds',len(uw),'tables',['%x'%t for t in sorted(tb)]); bad+=not(e and fr)
    fr,uw,tb=cache[par]; w=[]
    if row in uw: w.append('unwound')
    for t in tb:
        for i in range(64):
            v=W(t+4*i)
            if not 0x401000<=v<0x1230000: break
            if v==row: w.append('slot %d of %x'%(i,t))
    b=body(row); calls=[int(x.op_str,16) for x in b if x.mnemonic in('call','jmp') and x.op_str.startswith('0x')]
    if not w:
        q=[k for k in calls if k in uw]; w=['calls an unwound destructor'] if q else []
    pb=[int(x.op_str,16) for x in body(par) if x.mnemonic=='call' and x.op_str.startswith('0x')]
    if row in pb: w.append('called by the file')
    if any('fs:' in x.op_str for x in b[:8]): w.append('ROW HAS FRAME'); bad+=1
    m=re.search(r'calls 0x(\w+) at 0x(\w+)',c[3])
    if m:
        X=[x for x in b if x.address==int(m.group(2),16)]
        if not X or int(X[0].op_str,16)!=int(m.group(1),16): w.append('WRONG CALL'); bad+=1
    for k,ad in re.findall(r"(call|jmp) ([0-9a-f]+)'",c[3]):
        x=next(md.disasm(d[off(int(ad,16)):off(int(ad,16))+8],int(ad,16)))
        if x.mnemonic!=k or int(x.op_str,16)!=row: w.append('WRONG '+ad); bad+=1
    tie[tuple(re.sub(r'slot .*','slot',z) for z in w)]+=1; print(' ',c[0],c[2][:44],w or 'NO TIE')
print(tie); print('bad',bad)
