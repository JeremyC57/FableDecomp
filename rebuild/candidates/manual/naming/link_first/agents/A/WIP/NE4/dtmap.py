"""dtmap.py ADDR ... : for destructor-like rows: the body's calls and stored tables, who calls / jumps to it, and the .rdata cells that hold it (with the table start guessed by the landed ??_7 bindings)"""
import os,struct,sys,re,glob
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
sec={s[0]:s for s in S}; tx=sec['.text']; rd=sec['.rdata']; T=d[tx[4]:tx[4]+tx[3]]; tb=0x400000+tx[2]; D=d[rd[4]:rd[4]+rd[3]]; db=0x400000+rd[2]
def at(a,k): return T[a-tb:a-tb+k]
bind={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7') and len(q)>1:
        try: bind.setdefault(int(q[1],16),set()).add(q[0])
        except ValueError: pass
man={l.split('\t')[0]:'::'.join(l.split('\t')[2:0:-1]) for l in open('rebuild/manifest/functions.tsv',errors='replace')}
leaf={}
for f in glob.glob('rebuild/src/compiled/00/c[0-9a-f]/*.cpp')+glob.glob('rebuild/src/compiled/01/21/*.cpp'):
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); leaf[f[-12:-4]]=m[1] if m else '-'
starts=sorted(int(a,16) for a in man if re.fullmatch('[0-9a-f]{8}',a)); import bisect
def fn(a): i=bisect.bisect_right(starts,a)-1; x='%08x'%starts[i]; return x+'='+leaf.get(x,man.get(x,'?'))[:60]
want=[int(a,16) for a in sys.argv[1:]]; ref={a:[] for a in want}
for m in re.finditer(b'[\xe8\xe9]',T):
    i=m.start()
    if i+5<=len(T):
        t=tb+i+5+struct.unpack_from('<i',T,i+1)[0]
        if t in ref: ref[t].append(('call' if T[i]==0xe8 else 'jmp',tb+i))
for a in want:
    k=min([s for s in starts if s>a] or [a+64])-a; b=at(a,min(k,160)); tabs=[]; calls=[]
    for i in range(len(b)-3):
        v=struct.unpack_from('<I',b,i)[0]
        if v in bind or (db<=v<db+len(D) and v%4==0 and b[i-1:i] in (b'\x06',b'\x01',b'\x07') and i>1): tabs.append('%08x %s'%(v,'/'.join(sorted(bind.get(v,['?'])))[:80]))
        if b[i] in(0xe8,0xe9) and i+5<=len(b):
            t=a+i+5+struct.unpack_from('<i',b,i+1)[0]
            if tb<=t<tb+len(T) and '%08x'%t in man: calls.append(fn(t))
    cells=[]; pat=struct.pack('<I',a); i=D.find(pat)
    while i>=0:
        if i%4==0:
            c=db+i; s=c
            while s not in bind and s>c-400: s-=4
            cells.append('%08x slot %d of %08x %s'%(c,(c-s)//4,s,'/'.join(sorted(bind[s]))[:80]) if s in bind else '%08x'%c)
        i=D.find(pat,i+1)
    print('%08x %s | %s'%(a,leaf.get('%08x'%a,'-')[:44],b[:24].hex())); print('   stores',tabs,'calls',calls); print('   used by',[t+' '+fn(x) for t,x in ref[a]][:8],len(ref[a])); print('   cells',cells)
