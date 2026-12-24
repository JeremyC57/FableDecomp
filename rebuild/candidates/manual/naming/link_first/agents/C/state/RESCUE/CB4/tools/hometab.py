"""hometab.py KIT: README table for a signature kit: every own name that changes, old and new, address in Ego_r / FableWin, all call sites of Fable.exe (function that holds the site, * = row of the kit, + = landed outside and already uses the new name, ! = landed outside with another name, ? = not landed), data references"""
import sys,os,struct,bisect,re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/'; K=sys.argv[1]
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
git=lambda p: subprocess.run(['git','show','HEAD:'+p],cwd=G,capture_output=True,text=True,errors='replace').stdout
selfs={}; size={}
for l in git('rebuild/oracles/self_symbols.tsv').split('\n'):
    c=l.split('\t')
    if len(c)>1 and re.fullmatch('[0-9a-f]{8}',c[0]): selfs[int(c[0],16)]=c[1]
P=[{},{}]
for d,f in zip(P,('egor_pdb_names','fablewin_pdb_names')):
    for l in git('ghidra_out/'+f+'.tsv').split('\n'):
        c=l.split('\t')
        if len(c)>1: d.setdefault(c[1],c[0])
N=dict(l.rstrip('\n').split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l); rows=set(open(L+f'in/{K}/rows.txt').read().split())
T={int(a,16):a for a in N}; starts=sorted(selfs); calls={t:[] for t in T}; data={t:[] for t in T}
def own(v):
    i=bisect.bisect_right(starts,v)-1; return starts[i]
vs,va,rs,rp=S[0]; b=x[rp:rp+rs]; base=0x400000+va
for m in re.finditer(b'[\xe8\xe9]',b):
    i=m.start()
    if i+5>len(b): break
    t=(base+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
    if t in calls: calls[t].append(base+i)
for vs,va,rs,rp in S:
    b=x[rp:rp+rs]
    for t in T:
        k=struct.pack('<I',t); i=b.find(k)
        while i>=0: data[t].append(0x400000+va+i); i=b.find(k,i+1)
sys.path.insert(0,L+'tools')
U=subprocess.run(['python3',L+'tools/users.py']+sorted(N),capture_output=True,text=True,env=os.environ).stdout; used={}; cur=None
for l in U.split('\n'):
    if ' SELF ' in l: cur=l[:8]
    elif l.startswith('    ') and cur:
        c=l.split(); 
        for r in c[2:]: used[(cur,r)]=c[0]
print('`*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.\n')
print('| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |\n|---|---|---|---|---|---|')
for t,a in sorted(T.items()):
    out=[]
    for s in calls[t]:
        f='%08x'%own(s); u=used.get((a,f))
        out.append(('0x%08X'%int(f,16))+('*' if f in rows else '+' if u==N[a] else '!') if f in rows or u else 'at 0x%08X?'%s)
    d=['data 0x%08X'%v for v in data[t]]
    q=lambda e:'0x'+e.upper() if e else 'none'
    print(f"| 0x{a.upper()} | {chr(96)+selfs[t]+chr(96) if t in selfs else 'none'} | `{N[a]}` | {q(P[0].get(N[a]))} | {q(P[1].get(N[a]))} | {', '.join(sorted(set(out))+d) or 'none'} |")
