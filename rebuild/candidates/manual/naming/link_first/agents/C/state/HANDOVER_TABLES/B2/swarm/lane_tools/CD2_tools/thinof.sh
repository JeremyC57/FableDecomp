# thinof.sh COMMIT ROWS.txt: landed rows outside the kit that include a source of the kit, at any depth
cd SCRATCH/wt_cd2; python3 - $1 $2 <<'P'
import subprocess,re,sys
c,f=sys.argv[1:]; K=set(open(f).read().split()); o=subprocess.run(['git','grep','-hE','--full-name','-n',r'^\s*#\s*include\s+".*_[0-9a-f]{8}\.cpp"',c,'--','rebuild/src/compiled'],capture_output=True,text=True).stdout
o=subprocess.run(['git','grep','-E',r'^\s*#\s*include\s+".*_[0-9a-f]{8}\.cpp"',c,'--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True).stdout
I={}
for l in o.splitlines():
    m=re.match(r'[^:]*:([^:]*):.*_([0-9a-f]{8})\.cpp"',l); p=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',m[1]); I.setdefault(m[2],set()).add((p[1] if p else m[1])+(' (test)' if '/tests/' in m[1] else ''))
S=set(K); T=list(K); n=0
while T:
    a=T.pop()
    for b in sorted(I.get(a,())):
        if b not in S: S.add(b); T.append(b); print(b,'includes',a); n+=1
print('kit rows',len(K),'include lines read',len(o.splitlines()),'outside the kit',n)
P
