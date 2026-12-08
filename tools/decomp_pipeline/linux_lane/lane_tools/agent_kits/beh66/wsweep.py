# wsweep.py <run> <lvw>: table lines witnessed by each run row vs the symbols its new object references/defines (?A0x merged); TABLE_CHANGES deletes/replaces excluded
import sys,subprocess,re,glob,os
R,L=sys.argv[1:3]; W=os.environ['W']; an=lambda s: re.sub(r'\?A0x[0-9a-f]{8}@','?A0x@',s)
gone=set()
for l in open(R+'/TABLE_CHANGES.tsv').read().splitlines()[1:]:
    f=l.split('\t'); s=f[1].split(' -> ')[0]; gone.add((s,f[2]))
rows=open(R+'/rows.txt').read().split(); tab=[l.split('\t') for l in open(W+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
for a in rows:
    o=glob.glob(f'{L}/*/*/{a}/{a}.obj')[0]
    syms={an(x.split()[-1]) for x in subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout.splitlines() if x.strip()}
    w=[t for t in tab if len(t)>2 and t[2]==a]; miss=[t for t in w if an(t[0]) not in syms and (t[0],t[1]) not in gone]
    print(a,'witnessed',len(w),'missing',len(miss)); [print('  MISS',t[1],t[0][:120]) for t in miss]
