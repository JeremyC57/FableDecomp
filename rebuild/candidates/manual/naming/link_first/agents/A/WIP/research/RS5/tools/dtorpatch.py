"""dtorpatch.py: the class model of a row gets the declaration `virtual ~X();` that retail's class has (X's own destructor is another row), so that the
deleting-destructor copies call ??1X instead of the base's destructor. One patched file per row; proof by compile."""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
from callcls import *
import proof,ccrow,difflib,time
def block(t,X):
    for m in re.finditer(r'\b(class|struct)\s+(?:\w+\s+)?%s\b(?!\s*;)[^;{()]*\{'%X,t):
        d=0
        for i in range(m.end()-1,len(t)):
            if t[i]=='{': d+=1
            elif t[i]=='}':
                d-=1
                if not d: return m,i
    return None
def patch(t,X):
    b=block(t,X)
    if not b: return None,'no local class'
    m,e=b; body=t[m.end():e]
    code=re.sub(r'//[^\n]*','',body)
    d=re.search(r'(virtual\s+)?~%s\s*\(\s*(void)?\s*\)\s*(\{[^}]*\})?;?'%X,code)
    if d:
        if d.group(3) is not None:
            k=re.search(r'(virtual\s+)?~%s\s*\(\s*(?:void)?\s*\)\s*\{[^}]*\};?'%X,body)
            nb=body[:k.start()]+'virtual ~%s();'%X+body[k.end():]; return t[:m.end()]+nb+t[e:],'body removed'
        return None,'already declared'
    ln=body.rfind('\n'); 
    one='\n' not in body
    ins=(' public: ' if one else '    public: ')+'virtual ~%s();'%X
    if one: return t[:e]+ins+' '+t[e:],'declared'
    return t[:m.end()]+body.rstrip()+'\n'+ins+'   // its own function in retail\n'+t[e:],'declared'
def vd(n): # class whose destructor the row at the address is
    m=re.match(r'\?\?1(\w+)@',n); return m.group(1) if m else None
FIX={'00456fd8':'COpinionPersonalityDef','00458a4f':'CGlobalDef','004e3c6e':'CTCSearchableContainer','00781ce0':'CTCFlammable','0066a4f0':'CCombatAction_GenericStrikeResponseBase','0066a510':'CCombatAction_GenericStrikeResponseBase'}
if __name__=='__main__':
    jobs=collections.OrderedDict()
    for q in F:
        if cat(q)!='helperdtor' or q[3]>='00c00000' : continue
        X=FIX.get(q[3]) or vd(q[5])
        for s in SI[int(q[0])]: jobs.setdefault(s[3],[]).append((int(q[0]),q[3],X,s[6]))
    todo=[r for r in jobs if ('dtor',r) not in proof.P or ARG[:1]==['again']]
    os.makedirs(ME+'/patches',exist_ok=True); t0=time.time(); n=0
    for r in todo:
        if time.time()-t0>100: print('more'); break
        t=T=open(src[r],encoding='utf-8',errors='surrogateescape').read(); how=[]
        for X in sorted({x[2] or '?' for x in jobs[r]}):
            u,h=patch(t,X); how.append(X+': '+h)
            if u: t=u
        if t==T: proof.note('dtor',r,'class model gets its destructor','no patch','',' ; '.join(how),''); print(r,how); continue
        o,err=ccrow.compile(r,t,'dtor')
        if not o: proof.note('dtor',r,'class model gets its destructor','no',' '.join(err)[-160:],'',''); print(r,'not compiled',[e[-150:] for e in err][:2]); continue
        own=proof.check(r,o); oth=[]
        copies=proof.copies
        for i,a,X,ins in sorted(set(jobs[r])):
            want=[x[0] for x in [ (y[1],) for y in copies.relocs(o,ins)]]
            ok=any(re.match(r'\?\?1%s@'%X,w) for w in want)
            home=rowsof.get(bl(ins),[]); c=copies.cmp('new',ins,int(home[0],16))[0] if home else 'no home row'
            oth.append('%s calls ~%s: %s, copy v home: %s'%(ins[:50],X,'yes' if ok else 'NO',c[:80]))
        proof.note('dtor',r,'class model gets its destructor','yes',own,' ; '.join(oth),'patches/%s.dtor.diff'%r)
        open(ME+'/patches/%s.dtor.diff'%r,'w',errors='surrogateescape').write(''.join(difflib.unified_diff(T.splitlines(1),t.splitlines(1),'a/'+os.path.relpath(src[r],W),'b/'+os.path.relpath(src[r],W))))
        if own!='equal' or 'NO' in ' '.join(oth): print(r,own[:100],how,oth)
        n+=1
    proof.save(); print(n,'compiled;',collections.Counter((v[1],v[2][:9]) for k,v in proof.P.items() if k[0]=='dtor'))
