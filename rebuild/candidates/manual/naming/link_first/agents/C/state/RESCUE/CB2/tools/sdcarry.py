"""sdcarry.py KIT SRCDIR OLDBASE : objects of landed rows in SRCDIR (a pre6 run's sd/, or an sdcache folder) made on OLDBASE -> sdcache/KIT_<present base> when neither the row's source, nor any header it can reach, nor the catalog flags changed between the two bases"""
import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; G=S+'/wt_cb2_g'; K,D,O=sys.argv[1:4]
g=lambda *a: subprocess.run(['git','-C',G]+list(a),capture_output=True,text=True,errors='replace').stdout
N=(sys.argv[4] if len(sys.argv)>4 else g('rev-parse','origin/FullDecomp-C').strip())[:10]; ch=g('diff','--name-only',O,N).split('\n'); rows={m[1] for f in ch for m in [re.search(r'_([0-9a-f]{8})\.\w+$',f)] if m and '/src/compiled/' in f}
hd={f.split('/')[-1] for f in ch if f.startswith('rebuild/include/')}
ps=g('diff',O,N,'--','rebuild/build_candidates.ps1'); rows|={x.lower() for x in re.findall(r'(?m)^[+-].*?([0-9a-fA-F]{8})\.cpp',ps)}|{x.lower() for x in re.findall(r"(?m)^[+-].*?0x([0-9a-fA-F]{8})",ps)}
flagonly=[l for l in ps.split('\n') if re.match(r'[+-] ',l) and 'Flags' in l]
if hd:   # every header or source that names a changed header, transitively (by file name)
    T={}
    for l in g('grep','-hn','-o','-E',r'#include "[^"]+"',N,'--','nothing').split('\n'): pass
    out=g('grep','-o','-E',r'#include +"[^"]+"',N,'--','rebuild/include','rebuild/src/compiled').split('\n')
    for l in out:
        m=re.match(r'[^:]+:([^:]+):#include +"([^"]+)"',l)
        if m: T.setdefault(m[2].split('/')[-1],set()).add(m[1].split('/')[-1])
    todo=list(hd); seen=set(hd)
    while todo:
        for u in T.get(todo.pop(),()):
            if u not in seen: seen.add(u); todo.append(u)
    rows|={m[1] for f in seen for m in [re.search(r'_([0-9a-f]{8})\.cpp$',f)] if m}
out=f'{L}/sdcache/{K}_{N}'; os.makedirs(out,exist_ok=True); n=0
if flagonly: print('catalog flag lines changed:',len(flagonly),flagonly[:3])
for f in os.listdir(D):
    if f.endswith('.obj') and f[:8] not in rows: shutil.copy2(f'{D}/{f}',out); n+=1
print('carried',n,'of',len(os.listdir(D)),'changed rows',len(rows),'headers',sorted(hd),'->',out)
