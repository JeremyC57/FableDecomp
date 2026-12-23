"""users.py ADDR ... : functions whose code holds the address (data word, call or jump), with leaf and claims"""
import os,struct,sys,re,glob,bisect
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S={d[o+40*i:o+40*i+8].rstrip(b'\0').decode():struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)}; vs,va,rs,rp=S['.text']; T=d[rp:rp+rs]; b=0x400000+va
st=sorted(int(l[:8],16) for l in open('rebuild/manifest/functions.tsv',errors='replace') if re.match('[0-9a-f]{8}\t',l)); man={l[:8]:'::'.join(l.split('\t')[2:0:-1]) for l in open('rebuild/manifest/functions.tsv',errors='replace')}
src={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
def show(x):
    a='%08x'%x; f=src.get(a); m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()) if f else None; return '%s %s'%(a,(m[1] if m else '(no leaf line) '+os.path.basename(f) if f else 'NO ROW '+man.get(a,''))[:110])
for q in sys.argv[1:]:
    v=int(q,16); r={}; p=struct.pack('<I',v); i=T.find(p)
    while i>=0: r.setdefault(st[bisect.bisect_right(st,b+i)-1],set()).add('word'); i=T.find(p,i+1)
    for m in re.finditer(b'[\xe8\xe9]',T):
        i=m.start()
        if i+5<=len(T) and b+i+5+struct.unpack_from('<i',T,i+1)[0]==v: r.setdefault(st[bisect.bisect_right(st,b+i)-1],set()).add('call' if T[i]==0xe8 else 'jmp')
    print('==',show(v) if '%08x'%v in src else q); [print('   ',','.join(sorted(k)),show(x)) for x,k in sorted(r.items())]
