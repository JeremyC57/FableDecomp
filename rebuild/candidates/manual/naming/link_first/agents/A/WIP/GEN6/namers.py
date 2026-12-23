# namers.py: for the four variables, every referring row and how its source spells the variable (line with the name) -- rows whose source lacks the right name
import sys,os,re,glob
sys.argv=['x']; sys.path.insert(0,os.environ['L'])
from tiers import *
W=os.environ['W']+'/rebuild/src/compiled/'
F={os.path.basename(p)[-12:-4]:p for p in glob.glob(W+'*/*/*.cpp')}
V=[('g_SalCaps',0x139c988,0x139ca28),('CODA',0x143bb58,0x143bc00),('CODA_Buffers',0x143bc00,0x143bc14),('g_pSal',0x143bc2c,0x143bc30),('g_OpenAL',0x143bdb0,0x143bfa0)]
inflight={}
for p in glob.glob(os.environ['S']+'/p7_inflight/*.txt'):
    for a in open(p).read().split(): inflight.setdefault(a,[]).append(os.path.basename(p)[:-4])
def text(p,seen=()):
    t=open(p,encoding='utf-8',errors='replace').read()
    m=re.search(r'#include "(\.\./src/compiled/[^"]+)"',t)
    return t+(open(os.environ['W']+'/rebuild/include/'+m[1],errors='replace').read() if m else '')
for n,lo,hi in V:
    R={}
    for v in range(lo,hi):
        for nm,y in absrefs(v):
            if nm=='.text': R.setdefault(fn(y),set()).add(v-lo)
    print('##',n)
    for r in sorted(R,key=str):
        if r not in F: print('  ',r,'no source',sorted(map(hex,R[r]))); continue
        t=re.sub(r'//.*','',text(F[r])); ok=bool(re.search(r'\b%s\b'%n,t))
        if ok: continue
        ex=[l.strip()[:120] for l in t.splitlines() if re.match(r'\s*extern\b',l) and '(' not in l.split('//')[0][:60]]
        print('  ',r,','.join(inflight.get(r,['-'])),sorted(map(hex,R[r]))[:6],'|',' ; '.join(ex)[:400])
