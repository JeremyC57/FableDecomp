# usage (repo root): python3 catalog_flags.py <run CATALOG_CHANGES.tsv>  -- sets CompilerFlags per address in rebuild/build_candidates.ps1 (adds the field before PassPattern if missing). Run as a run_template.sh hook BEFORE the land step (the lander compiles with the catalog flags).
import sys,re
p='rebuild/build_candidates.ps1'; L=open(p,newline='').read().split('\n')
ch={}
for l in open(sys.argv[1]).read().splitlines()[1:]:
    f=l.split('\t')
    if len(f)>1 and f[1].strip(): ch[f[0].lower()]=f[1].strip()
n=0
i=0
while i<len(L):
    m=re.match(r"\s*Address = '([0-9a-f]{8})'",L[i])
    if m and m.group(1) in ch:
        a=m.group(1); j=i+1; done=False
        while j<len(L) and not L[j].strip().startswith('}'):
            if L[j].strip().startswith('CompilerFlags ='):
                ind=L[j][:len(L[j])-len(L[j].lstrip())]; L[j]=f"{ind}CompilerFlags = '{ch[a]}'"+('\r' if L[j].endswith('\r') else ''); done=True; break
            j+=1
        if not done:
            j=i+1
            while not L[j].strip().startswith('PassPattern'): j+=1
            ind=L[j][:len(L[j])-len(L[j].lstrip())]; L.insert(j,f"{ind}CompilerFlags = '{ch[a]}'"+('\r' if L[j].endswith('\r') else ''))
        n+=1
    i+=1
open(p,'w',newline='').write('\n'.join(L)); print('flags set',n,'of',len(ch))
