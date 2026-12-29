import re,os,csv
S=os.environ['S']
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
exe={}
for m in re.finditer(rb'\.\?A[VUW][ -~]*?\?A0x([0-9a-f]{8})[ -~]*?\x00',d): exe.setdefault(m[1].decode(),set()).add(m[0][:-1].decode())
pdb={}
for f in ('egor_obj_functions','fablewin_obj_functions','egod_carved_names'):
    t=open('ghidra_out/%s.tsv'%f,errors='replace').read()
    for h in re.findall(r'\?A0x([0-9a-f]{8})',t): pdb.setdefault(h,{}).setdefault(f,0); pdb[h][f]+=1
print('exe hashes',len(exe),'pdb hashes',len(pdb))
for h in ('0ef6cb01','e2035276'): print(h,'EXE',sorted(exe.get(h,[]))[:4],'PDB',pdb.get(h))
for w in ('Summoner','Kraken'):
    print(w,'in exe RTTI:',[(h,x) for h,v in exe.items() for x in v if w in x][:12])
n={'pdb':0,'exe':0,'both':0,'neither':0,'bare':0}; ex=[]
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if '?A0x' not in p[0]: continue
    hs=set(re.findall(r'\?A0x([0-9a-f]{8})',p[0]))
    if not hs: n['bare']+=1; print('BARE',p); continue
    a=all(h in pdb for h in hs); b=all(h in exe for h in hs)
    k='both' if a and b else 'pdb' if a else 'exe' if b else 'neither'; n[k]+=1
    if k=='neither': ex.append(p[0][:90])
print(n); print('\n'.join(ex[:5]))
