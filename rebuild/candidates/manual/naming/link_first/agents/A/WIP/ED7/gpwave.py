"""gpwave.py : GETPITEM_WAVE.tsv = every source or header that declares a GetPItem() member returning another type than CBaseObject*, or whose lp5 object defines a 5-byte copy of such a name: file, row, class with that member, spellings in the object, text"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
from multiprocessing import Pool
pat=re.compile(r'[^;{}]*?\b(const\s+)?(\w+(?:::\w+)*)\s*\*\s*GetPItem\s*\(\s*(?:void)?\s*\)\s*const'); O=S+'/lanes/LK2/lp5/obj/'
def go(f):
    b=open(O+f,'rb').read()
    if b'GetPItem@' not in b: return None
    F=funcs(O+f); r=[k for k,(s,c,T) in F.items() if k.startswith('?GetPItem@') and 'CBaseIntelligentPointer@@' not in k and len(c)==5]
    return (f[:8],r) if r else None
if __name__=='__main__':
    with Pool(3) as p: D=dict(x for x in p.imap_unordered(go,sorted(os.listdir(O)),chunksize=300) if x)
    R=[]; seen=set()
    for p in subprocess.run(['grep','-rlE','GetPItem *\\(','rebuild/src/compiled','rebuild/include'],cwd=W,capture_output=True,text=True).stdout.split():
        t=re.sub(r'//[^\n]*','',open(W+p,encoding='latin1').read()); H=[]
        for m in pat.finditer(t):
            if m[2] in('CBaseObject','return'): continue
            c=[x for x in re.finditer(r'\b(?:class|struct)\s+(\w+)[^;{}()]*\{',t[:m.start()])]; H.append((c[-1][1] if c else '?')+': '+(m[1] or '')+m[2]+'*')
        a=p[-12:-4] if p.endswith('.cpp') else '-'
        if H or a in D: R.append((p,a,' | '.join(sorted(set(H))) or '(from an included file)',' '.join(D.get(a,[])))); seen.add(a)
    for a in sorted(set(D)-seen): R.append((C()[a]['Source'] if a in C() else '?',a,'(from an included file)',' '.join(D[a])))
    open(K7+'GETPITEM_WAVE.tsv','w').write('file\trow\tclass: return type of the local GetPItem\tunused copies in the object of lp5\n'+''.join('\t'.join(x)+'\n' for x in sorted(R)))
    print(len(R),'files;',sum(1 for x in R if x[0].endswith('.h')),'headers;',sum(x[2][0]!='(' for x in R),'declare one;',len(D),'objects with a copy;',collections.Counter(h.split(':')[0] for x in R for h in x[2].split(' | ')).most_common(12))
