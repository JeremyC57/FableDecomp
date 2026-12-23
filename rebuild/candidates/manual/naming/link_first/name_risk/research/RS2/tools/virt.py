#!/usr/bin/env python3
"""virt.py: the virtual functions each class declares in retail, in order, as C++: FableWin.pdb's class record, minus what retail's table of the
class does not have (editor functions, overrides that only the debug build has). block(cls) -> (forward lines, body lines). Program: writes blocks."""
import os,sys,re,pickle,collections,struct
S=os.environ['S']; R=S+'/research/RS2/work/'; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import lkcommon as L, rtti, pdbtypes, truth
E=lambda n:n and n.replace('??_E','??_G')
def tcls(t):
    m=re.match(r'\?\?_7((?:[^?@]\w*@|\?A0x\w+@)+)@6B',t)
    return '::'.join(x for x in reversed(m.group(1).split('@')[:-1]) if not x.startswith('?A0x')) if m else None
class V:
    def __init__(s):
        s.P=pdbtypes.T(); (vt,pn)=pickle.load(open(R+'pdbvt.pkl','rb')); s.vt=vt['FableWin']; s.names=pn
        d=pickle.load(open(R+'db.pkl','rb')); s.self=d['self']; pe=L.PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe'); s.pe=pe
        nm,starts=rtti.tables(pe); st=rtti.stored(pe)|set(starts); known={int(x,16) for x in L.read_rows(S+'/lanes/LK2/lp4/rows.tsv')}
        an=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',rtti.expand(n) or n)
        fw={an(k):k for k in s.vt}; fw2={}
        for k in s.vt:
            if '@6B' in k and not k.endswith('@6B@'): fw2.setdefault(an(k).split('@6B')[0],[]).append(k)
        s.ret=collections.defaultdict(list)        # class -> [(address, pdb table, [(retail slot, pdb slot)...])]
        for n,a in nm.items():
            k=fw.get(an(n))
            if not k and n.endswith('6BCBaseClass@@@'): 
                c=[z for z in fw2.get(an(n).split('@6B')[0],[]) if re.search(r'6BC(TC|Base|Creature)',z)]; k=c[0] if len(c)==1 else None
            if not k: continue
            m=rtti.length(pe,a,st,known); ad=['%08x'%pe.u32(a+4*i) for i in range(m)]
            La=[E(s.self.get(x)) or ('__purecall' if x=='00bfea08' else None) for x in ad]
            p=[{E(q) for q in z} for z in s.vt[k]]
            al=truth.align(La,p) if len(p)!=len(La) else list(range(m))
            s.ret[tcls(k) or k].append((a,k,ad,La,p,al))
        s.cache={}; s.edit=self_editor(s)
    def rec(s,c):
        r=s.P.cls(c)
        if not r and "`anonymous-namespace'::"+c in s.P.full: r=s.P.cls("`anonymous-namespace'::"+c)
        return r
    def decl(s,c):
        """[(method dict, keep?, why)] of the virtuals the PDB class record has"""
        r=s.rec(c)
        if not r: return None
        short=c.split('::')[-1]; out=[]
        ts=s.ret.get(c,[])
        for m in r[1]:
            if m['prop'] in('','static','friend') or m['name']=='__vecDelDtor': continue
            keep,why=True,''
            if m['name'].startswith('~'):
                out.append((m,not m['artificial'],'compiler made' if m['artificial'] else '')); continue
            pat=('?%s@%s@'+('' if c in s.P.full else '?A0x'))%(m['name'],'@'.join(reversed(c.split('::')))) if not m['name'].startswith('operator') else None
            hit=drop=0; seen=False
            for a,k,ad,La,p,al in ts:
                inv={j:i for i,j in enumerate(al) if j is not None}
                for j,q in enumerate(p):
                    if pat and any(z.startswith(pat) for z in q):
                        seen=True; i=inv.get(j)
                        if i is None: drop+=1
                        elif La[i] in q or not (La[i] and any(La[i] in s.names[b] for b in s.names)): hit+=1
                        else: drop+=1
            if seen: keep=hit>0; why='' if keep else 'not in retail\'s table'
            if not keep and pat and any(z and z.startswith(pat) for a,k,ad,La,p,al in ts for z in La): keep=True; why='in retail\'s table'
            elif m['prop'] in('virtual','pure','pureintro','intro') and (m['name'] in s.edit): keep=False; why='editor function'
            elif 'CGuiVarTransferStruct' in m['text'] and 'CameraPoint' not in c: keep=False; why='editor function'
            elif ts and not m['prop'].startswith('pure'): why='not seen in the PDB table'
            out.append((m,keep,why))
        return out
def self_editor(s):
    """method names whose slot retail dropped in every table"""
    d=collections.Counter(); k=collections.Counter()
    for c,ts in s.ret.items():
        for a,t,ad,La,p,al in ts:
            u={j for j in al if j is not None}
            for j,q in enumerate(p):
                n=re.match(r'\?(\w+)@',sorted(q)[0]) if q else None
                if n: (k if j in u else d)[n.group(1)]+=1
    return {n for n in d if not k[n]}
if __name__=='__main__':
    v=V(); print(len(v.ret),'classes with a retail table;',len(v.edit),'editor methods',sorted(v.edit)[:60])
    for c in sys.argv[1:]:
        for m,k,w in v.decl(c) or []: print(c,'KEEP' if k else 'drop',w,'|',m['access'],m['prop'],m['slot'],m['text'])
