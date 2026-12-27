"""both.py: rows (bc's list + its unwind rows from the pt list) whose include closure holds CLoadLog.h and/or CScriptHost.h (text closure, conditions ignored = the strict side)"""
import os,re,glob
L=os.environ['L'];V=L+'/v12/';H=glob.glob(V+'kt/head_*')[0]+'/rebuild/'
B=[V+x+'/inc/' for x in 'bc am ev pk7 pk4 pkl3 pk5 rv dt pk3'.split()]+[H+'include/']
S=[V+x+'/src/' for x in 'bc am ev pk7 pk4 pkl3 pk5 rv'.split()]
idx={f[-12:-4]:f for f in glob.glob(H+'src/compiled/*/*/*.cpp')}
def src(a):
    for s in S:
        if os.path.exists(s+a+'.cpp'): return s+a+'.cpp'
    return idx.get(a)
def clo(p,seen,ch):
    for i in re.findall(r'(?m)^\s*#\s*include\s+"([^"]+)"',open(p,encoding='latin-1').read()):
        if i.startswith('../src'): q=src(i[-12:-4])
        else: q=next((b+i for b in B if os.path.exists(b+i)),None)
        if q and i not in seen: seen[i]=os.path.basename(p); clo(q,seen,ch)
    return seen
R=[x.strip() for x in open(L+'/pm/pt_C_BANK_CLASS_1.lst') if x.strip()]+[x.strip() for x in open(V+'bc/all.lst')]
b=l=c=0;miss=[]
for a in sorted(set(R)):
    p=src(a)
    if not p: miss.append(a); continue
    s=clo(p,{},0); x='libpk/CLoadLog.h' in s; y='libpk/CScriptHost.h' in s; l+=x;c+=y
    if x and y: b+=1; print('BOTH',a,'CScriptHost.h via',s['libpk/CScriptHost.h'])
print('rows',len(set(R)),'CLoadLog.h',l,'CScriptHost.h',c,'both',b,'no source',miss)
