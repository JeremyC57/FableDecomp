# splitkit.py KIT NEWKIT addr...: moves the given rows (with their HAND/HOME_CHANGE/... lines, sources, tests) from in/KIT to in/NEWKIT; headers and README by hand
import os,sys,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/in/'; K,N,*A=sys.argv[1:]; A=set(A); os.makedirs(L+N+'/src',exist_ok=True)
for f in sorted(os.listdir(L+K)):
    p=L+K+'/'+f
    if not os.path.isfile(p): continue
    if f=='KIT.tsv': shutil.copy(p,L+N+'/'+f); continue
    t=[l for l in open(p).read().split('\n') if l]; hd=[t[0]] if t and f not in('rows.txt',) and not t[0][:8].strip('0123456789abcdef')=='' else []
    b=t[len(hd):]; mv=[l for l in b if l.split('\t')[0] in A]; st=[l for l in b if l.split('\t')[0] not in A]
    if mv or f=='MODEL.tsv': open(L+N+'/'+f,'a' if os.path.exists(L+N+'/'+f) else 'w').write('\n'.join(([] if os.path.exists(L+N+'/'+f) else hd)+mv)+'\n')
    if mv: open(p,'w').write('\n'.join(hd+st)+'\n'); print(f,len(mv),'moved',len(st),'stay')
for s in('src','tests'):
    for a in A:
        p=f'{L}{K}/{s}/{a}.cpp'
        if os.path.exists(p): os.makedirs(f'{L}{N}/{s}',exist_ok=True); shutil.move(p,f'{L}{N}/{s}/{a}.cpp')
