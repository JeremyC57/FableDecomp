"""leaf.py OUT: own functions of the trial objects against Fable.exe (bytes, targets), selection against HEAD's"""
import sys; OUT=sys.argv[1]
exec(open('SDIR/lanes/CB3/d1/leaf.py').read().split("V=S+'/lanes")[0])
P=S+'/lanes/CB3/script1/'
for l in open(P+'own.tsv'): a,n=l.rstrip('\n').split('\t'); homes[n].add(int(a,16))
ok=0; tot=0
for f in sorted(glob.glob(P+f'try/{OUT}/n/*.obj')):
    r=os.path.basename(f)[:8]; t=open(P+f'src/{r}.cpp').read(); lf=re.search(r'^// Leaf: *(\S+)',t,re.M)[1]; tot+=1
    sy,SC=load(f); c=[y for y in filter(None,sy) if y[2]>0 and y[3]==2 and y[0]==lf]
    if not c: print(r,'NO LEAF',lf[:80]); continue
    code,R,ch,se=SC[c[0][2]]; m=bytearray(code); q=bytearray(b_(int(r,16),len(code))); e=[]
    for a,nm,ty in R:
        add=struct.unpack_from('<i',code,a)[0]; va=struct.unpack_from('<i',q,a)[0]; tg=(int(r,16)+a+4+va)&0xffffffff if ty==0x14 else (va-add)&0xffffffff
        if tg not in homes.get(nm,()) and not nm.startswith(('??_C@','__real@')): e.append('%x %s -> %08x'%(a,nm[:70],tg))
        m[a:a+4]=q[a:a+4]=b'\0'*4
    d=[i for i in range(len(m)) if m[i]!=q[i]]
    if d or e: print(r,len(m),'DIFF at %x (%d)'%(d[0],len(d)) if d else 'EQ',' | '.join(e[:4]))
    ok+=not d
print('equal',ok,'of',tot)
