# nestnames.py KIT: each added `virtual T F(args);` with its full class path (namespaces and outer classes by brace depth) and access, looked up exactly in both PDB lists
import re,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; K=S+'/codex_review/kits/%s/stage/'%sys.argv[1]
import difflib
P={x:open('ghidra_out/%s_obj_functions.tsv'%x,errors='replace').read() for x in('egor','fablewin')}
A={'':'XXZ','void':'XXZ','CPersistContext&':'XAAVCPersistContext@@@Z'}
n=0; hit={'egor':0,'fablewin':0}; miss=[]; nx=0
for l in open(S+'/research/ks.txt'):
    f=l.strip(); st=[]; pend=None; depth=0
    for g in difflib.unified_diff(open(f,encoding='latin1').read().splitlines(),open(K+f,encoding='latin1').read().splitlines(),n=99999,lineterm=''):
        if g[0]=='-' or g[:2] in('@@','++'): continue
        s=re.sub(r'"[^"]*"','',g[1:].split('//')[0])
        for t in re.finditer(r'\b(namespace|class|struct)\s+(?:__declspec\(\w+\)\s*)?(\w+)|\b(public|private|protected)\s*:(?!:)|virtual\s+(\w+)\s+(\w+)\(([^)]*)\)\s*(const)?\s*;|[{};]',s):
            x=t.group(0)
            if t.group(1): pend=[t.group(2),t.group(1)]
            elif x=='{': st.append([pend[0],{'class':'E','struct':'U','namespace':''}[pend[1]]] if pend else [None,'']); pend=None
            elif x=='}': st and st.pop()
            elif x==';': pend=None
            elif t.group(3): st and st[-1].__setitem__(1,{'public':'U','private':'E','protected':'M'}[t.group(3)]) if not pend else None
            elif g[0]=='+':
                n+=1; path='@'.join(c for c,_ in reversed(st) if c); a=t.group(6).strip()
                sym='?%s@%s@@%sAE%s'%(t.group(5),path,st[-1][1],A.get(a,'?'+a))
                h={p:sym in P[p] for p in P}
                for p in h: hit[p]+=h[p]
                if not h['fablewin']: miss.append((f[-12:-4],sym,t.group(4)))
print('declared',n,'exact symbol in',hit); print(*miss[:15],sep='\n')
