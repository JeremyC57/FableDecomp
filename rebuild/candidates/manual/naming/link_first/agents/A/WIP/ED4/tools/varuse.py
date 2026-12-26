"""varuse.py ADDR[:SIZE]=GOODNAME .. : all rows whose retail bytes hold ADDR..ADDR+SIZE-1 (default 4): landed ones whose source text does not have the word GOODNAME, and not landed ones"""
import os,struct,re,bisect,sys
d=open(os.environ['FABLE_EXE'],'rb').read()
F=sorted(int(l.split('\t')[0],16) for l in open('rebuild/manifest/functions.tsv',errors='replace') if re.match('[0-9a-fA-F]{8}\t',l))
land={p[-12:-4]:r+'/'+p for r,_,fs in os.walk('rebuild/src/compiled') for p in fs if p.endswith('.cpp')}
def text(k,deep=0):
    t=open(land[k],encoding='utf-8',errors='replace').read()
    for q in re.findall(r'#include "\.\./src/compiled/([^"]+)"',t): t+=open('rebuild/src/compiled/'+q,encoding='utf-8',errors='replace').read()
    return '\n'.join(l for l in t.split('\n') if not l.lstrip().startswith('//'))
for x in sys.argv[1:]:
    ad,g=x.split('='); a0,_,sz=ad.partition(':'); a0=int(a0,16); s={}
    for v in range(a0,a0+int(sz or 4),4):
        for m in re.finditer(re.escape(struct.pack('<I',v)),d):
            a=m.start()+0x400000
            if not 0x401000<=a<0x122b000: continue
            k='%08x'%F[bisect.bisect_right(F,a)-1]; s.setdefault(k,0)
    ok=[k for k in s if k in land and re.search(r'\b%s\b'%g,text(k))]
    print('%08x %s: %d rows, %d name it; other landed: %s; not landed: %s'%(a0,g,len(s),len(ok),' '.join(k for k in sorted(s) if k in land and k not in ok) or '-',' '.join(k for k in sorted(s) if k not in land) or '-'))
    if os.environ.get('DECL'):
        for k in sorted(s):
            if k in land and k not in ok:
                t=text(k).split('\n'); hit=[l.strip()[:150] for l in t if re.search(r'0x0*%x\b'%a0,l,re.I) and ';' in l.split('//')[0]]
                how=hit[0] if hit else ('header '+' '.join(sorted(set(re.findall(r'#include "engine/(\w+)\.h"','\n'.join(t))))[:9])[:120])
                print('   ',k,how)
    # full spellings (class, access letter, type) of the address with their rows, from the object symbol lists (symidx.pkl) and reloc_bindings
    pk=os.environ['L']+'/symidx.pkl'
    if os.path.exists(pk):
        import pickle
        if 'IDX' not in globals():
            IDX=pickle.load(open(pk,'rb')); TB={}
            for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
                q=l.split('\t')
                if len(q)>2: TB.setdefault(q[1],set()).add(q[0])
        for y in sorted(TB.get('%08x'%a0,())):
            r=sorted(set(IDX[0].get(y,[]))&set(land)); e=sorted(set(IDX[1].get(y,[]))&set(land)); m=re.match(r'\?\w+@(?:\w+@)+@([0-9])',y)
            print('    spelling %s | %s | %d rows %s%s'%(y[:120],{'0':'private','1':'protected','2':'public','3':'global'}.get(m[1],'') if m else '',len(r),' '.join(r[:16]),' | defined in '+' '.join(e[:5]) if e else ''))
