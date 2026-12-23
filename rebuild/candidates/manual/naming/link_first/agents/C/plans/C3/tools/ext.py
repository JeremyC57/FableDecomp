"""ext.py: C3's additions to C4's respell.py. Each replaces a refusal by a text change; the compile compare decides whether the change is right.
 nest       a class of the row's text goes into the class the PDB nests it in
 usehdr     the shared header's type (or template) replaces the row's stand-in
 merge      two local stand-ins of one class become one (function declarations of the first move into the second)
 selfmember a landed `R __fastcall F(C* self, ..)` definition becomes the member"""
import re,sys,os
sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))+'/c4']
import respell as RS
from respell import Hand,blank,sub,match,csplit,classdef,NAMES,commas
_mc,_rn,_sp,_tm,_tt,_ed=RS.moveclass,RS.rename,RS.specialise,RS.tomember,RS.tmpltype,RS.edit
def cut(t,A):
    """removes the definition(s) and forward declarations of the plain class A; returns (text, [(inherits, body)])"""
    out=[]
    while True:
        b=blank(t); L=classdef(b,A)
        if not L: break
        s,o,e=L[0]; j=b.index(';',e)
        if b[e+1:j].strip(): raise Hand('declarator behind the class %s'%A)
        out.append((t[s:o],t[o+1:e])); t=t[:s]+t[j+1:]
    t,_=sub(r'\b(?:class|struct)\s+%s\s*;'%re.escape(A),'',t); return t,out
def words(t,A,B,q=''):
    """A -> B where A stands unqualified"""
    t,n=sub(r'(?<![\w:])(?:(?:class|struct)\s+)?%s\b'%re.escape(A),lambda m:B,t); return t
def nest(t,K,O,ops,key='class'):
    b=blank(t); L=classdef(b,K); F=re.search(r'\b(class|struct)\s+%s\s*;'%re.escape(K),b)
    if not L and not F: raise Hand('nested class %s::%s without text here'%(O,K))
    inc=re.search(r'#[ \t]*include[^\n]*/%s\.h'%re.escape(O),t)
    if inc: raise Hand('nested class %s of the shared header %s'%(K,O))
    if L: s,o,e=L[0]; e=b.index(';',e)+1
    else: s,e=F.span()
    d=t[s:e]; t=t[:s]+'\x01'+t[e:]; t,_=sub(r'\b(?:class|struct)\s+%s\s*;'%re.escape(K),'',t); t,_=sub(r'(?<![\w:])(?:(?:class|struct)\s+)?%s\b(?!\s*::\s*~?%s\s*\()'%(re.escape(K),re.escape(K)),O+'::'+K,t); t,_=sub(r'(?<![\w:])%s(\s*::\s*~?%s\s*\()'%(re.escape(K),re.escape(K)),lambda m:O+'::'+K+m[1],t)
    b=blank(t); od=classdef(b,O)
    if od:
        s2,o2,e2=od[0]; k=b[s2:o2].split()[0]; t2=t[:o2+1]+' public: '+d+(' private:' if k=='class' else '')+t[o2+1:]
        if t.index('\x01')<s2 and re.search(r'\b%s::%s\b'%(re.escape(O),re.escape(K)),b[:s2]):   # used before the outer class: move that class up
            j=b.index(';',e2)+1; od_=t[s2:j]; t2=t[:s2]+t[j:]; od_=od_[:o2-s2+1]+' public: '+d+(' private:' if k=='class' else '')+od_[o2-s2+1:]; t2=t2.replace('\x01',od_)
        t=t2.replace('\x01','')
    else: t=t.replace('\x01','class %s { public: %s };'%(O,d)); 
    ops.append('%s nested in %s'%(K,O)); return t
def moveclass(t,p,q,ops,isns):
    if p==q: return t
    if len(q)==2 and not isns(q[0]) and '<' not in ''.join(p+q):
        if len(p)>1: 
            if not isns(p[0]) : 
                if p[0]!=q[0] and p[1]==q[1]: return _rn(t,p[0],q[0],ops)
                raise Hand('scope %s -> %s'%('::'.join(p),'::'.join(q)))
            for z in p[:-1]: t=RS.unwrap(t,z,ops)
        if p[-1]!=q[-1]: t=RS.rename(t,p[-1],q[-1],ops)
        return nest(t,q[1],q[0],ops)
    if len(p)==1 and len(q)==3 and isns(q[0]) and not isns(q[1]): raise Hand('scope %s'%'::'.join(q))
    if len(p)>=2 and not q[:-1] and all(isns(z) for z in p[:-1]) and len(p)>2:
        for z in p[:-1]: t=RS.unwrap(t,z,ops)
        return RS.rename(t,p[-1],q[-1],ops) if p[-1]!=q[-1] else t
    return _mc(t,p,q,ops,isns)
def stmts(bd):
    b=blank(bd); r=[];i=0;d=0
    for j,ch in enumerate(b):
        if ch=='{': d+=1
        elif ch=='}':
            d-=1
            if not d and not re.match(r'\s*;',b[j+1:]): r.append(bd[i:j+1]); i=j+1
        elif ch==';' and not d: r.append(bd[i:j+1]); i=j+1
    return r
def rename(t,A,B,ops,force=False):
    try: return _rn(t,A,B,ops,force)
    except Hand as e:
        m=str(e)
        if m.startswith('shared header of'):
            t,d=cut(t,A)
            if not d: raise
            ops.append('%s is the %s of the shared header'%(A,B)); return words(t,A,B)
        if m.startswith('the row has its own'):
            b=blank(t); ka=classdef(b,A)
            if not ka: ops.append('%s is the row\'s own %s'%(A,B)); return words(t,A,B)
            t,d=cut(t,A); b=blank(t); s,o,e2=classdef(b,B)[0]; body=t[o+1:e2]
            add=[]; nf=not any(z.strip() and '(' not in z and z.strip()!='}' for z in map(lambda q: re.sub(r'\b(public|private|protected)\s*:','',blank(q)).rstrip('; \n'),stmts(body)))   # B has no data member: A's come along
            key=lambda q: re.sub(r'\s+','',re.sub(r'(\w)\s+(?=[,)])|\bpublic:|\bprivate:|\bprotected:',lambda m:m[1] or '',re.sub(r'\(\s*void\s*\)','()',blank(q))))
            for h,bd in d:
                for l in stmts(bd):
                    z=blank(l).strip()
                    if z and ('(' in z or nf) and key(z).replace(A,B) not in key(body): add.append(l.strip()+('\n' if '//' in l else ''))
            vd=[z for z in add if re.match(r'(?:public:|protected:)?\s*virtual\s+~',blank(z).strip())]; ph=re.search(r'\bvirtual\s+void\s+\w*?0+\s*\(\s*\)\s*;',blank(body))
            if vd and ph:   # the placeholder of slot 0 is the destructor
                body2=body[:ph.start()]+vd[0].strip()+body[ph.end():]; add.remove(vd[0]); t=t[:o+1]+body2+t[e2:]
            t=t[:o+1]+' public: '+' '.join(add)+(' private: ' if b[s:o].split()[0]=='class' else ' ')+t[o+1:] if add else t
            ops.append('%s and %s are one class (%d declarations moved)'%(A,B,len(add))); return words(t,A,B)
        raise
FLD=re.compile(r'(\w+)\s*(?:\[[^\]]*\])?\s*;')
def usehdr(t,A,q,ops):
    t,d=cut(t,A)
    if not d: raise Hand('0 definitions of %s in the row text'%A)
    q2=re.sub(r'\b(class|struct|enum) ','',q); f=[]
    for h,bd in d:
        for l in blank(bd).split(';'):
            if '(' in l or not l.strip(): continue
            l=re.sub(r'\b(public|private|protected)\s*:','',l); f+=[re.sub(r'\W','',z.split('[')[0].split()[-1]) for z in l.split(',') if z.split()]
    t=words(t,A,q2)
    if re.search(r'\bpair<',q) and q2.startswith('std::pair<') and len(f)>=2:
        for a,c in zip(f,('first','second')): t,_=sub(r'(?<=[.>])%s\b'%re.escape(a),c,t)
    ops.append('%s is the header type %s'%(A,q2[:80])); return t
def specialise(t,x,n,ops,isns):
    try: return _sp(t,x,n,ops,isns)
    except Hand as e:
        if 'includes a header that defines' not in str(e): raise
        full='::'.join(n['path'][:-1]+[n['path'][-1]]); return usehdr(t,x['path'][-1],full,ops),n['path'][-1]
def selfmember(t,x,n,ops,isns):
    F,K=x['fn'],n['path'][-1]; G=n['fn']; b=blank(t)
    if '<' in K: raise Hand('free stand-in definition of a member of the template %s'%K[:60])
    if not x['args']: raise Hand('free stand-in definition without this')
    D=[]
    for m in re.finditer(r'(?:^|(?<=[;}\n]))[ \t]*(?:extern\s+"C"\s+)?([\w][\w\s*&:<>,]*?)\s*__(fastcall|thiscall)\s+%s\s*\('%re.escape(F),b,re.M):
        c=match(b,m.end()-1,'(',')')
        if re.match(r'\s*\{',b[c+1:]): D.append((m.start(),m.end()-1,c,m[1]))
    if len(D)!=1: raise Hand('%d definitions of the free %s'%(len(D),F))
    s,o,c,ret=D[0]; ar=csplit(t[o+1:c]); have=NAMES.findall(x['args'][0]); cls=have[0][1].split('::') if have else None
    sv=re.search(r'(\w+)\s*$',blank(ar[0])) ; sv=sv[1] if sv else None
    if cls and cls!=n['path']:
        t=moveclass(t,cls,n['path'],ops,isns); return selfmember(t,dict(x,args=[re.sub(re.escape('::'.join(cls)),'::'.join(n['path']),x['args'][0])]+x['args'][1:]),n,ops,isns)
    if not cls: raise Hand('free stand-in definition over void*: needs the class %s'%'::'.join(n['path']))
    off=2 if len(x['args'])==len(n['args'])+2 else 1
    if len(x['args'])-off!=len(n['args']): raise Hand('free stand-in definition: number of parameters differs')
    na=[];al=''
    for i,(z,c0) in enumerate(zip(ar[off:],n['args'])):
        a0=x['args'][i+off]; v=re.search(r'(\w+)\s*$',blank(z)); v=v[1] if v and v[1] not in ('int','long','char','bool','float') else ''
        if NAMES.sub('@',a0)==NAMES.sub('@',c0): na.append(z); continue
        if a0.endswith('*') and c0.endswith('&'): na.append(c0+' '+v+'_'); al+=' %s %s = (%s)&%s_;'%(a0,v,a0,v)
        else: na.append(c0+' '+v)
    cd=classdef(b,K); inc=re.search(r'#[ \t]*include[^\n]*[/_"]%s\.h'%re.escape(K),t); dec=RS.dstr(n,n['virtual'])
    if n['access']!='public': dec=n['access']+': '+dec
    ed=[]
    cv='const ' if n['const'] else ''; q='::'.join(n['path']); special=G.lstrip('~')==K
    be=match(b,b.index('{',c)); body=t[b.index('{',c)+1:be]
    if special or n['ret']=='void': body,_=sub(r'\breturn\s+(?:\(\s*[\w\s*]+\)\s*)?%s\s*;'%re.escape(sv or 'self'),'',body) if special else (body,0)
    hd='%s%s::%s(%s)%s\n{'%('' if special else n['ret']+' ',q,G,', '.join(na),' const' if n['const'] else '')
    nb=body
    if sv and re.search(r'\b%s\b'%re.escape(sv),blank(body)):
        nb,_=sub(r'(?<![\w])%s\s*->\s*'%re.escape(sv),'',body) if False else (body,0); nb=(' %s%s* %s = this;'%(cv,q,sv))+nb
    t=t[:s]+hd+al+nb+t[be:]; b=blank(t); cd=classdef(b,K)
    if cd:
        s1,o1,e1=cd[0]; k=b[s1:o1].split()[0]; t=t[:o1+1]+' public: '+dec+(' private:' if k=='class' else ' public:')+t[o1+1:]
    elif not inc:
        raise Hand('free stand-in definition: %s has no class text and no header here'%K)
    ops.append('definition as the member %s::%s'%(q,G)); return t,ops
def tomember(t,x,n,self_,ops,isns):
    return selfmember(t,x,n,ops,isns) if self_ else _tm(t,x,n,self_,ops,isns)
def tmpltype(t,p,k,q,ops,isns):
    try: return _tt(t,p,k,q,ops,isns)
    except Hand as e:
        if 'includes a header that defines' not in str(e): raise
        return usehdr(t,p.split('::')[-1],k+' '+q,ops)
def edit(t,X,N,self_,D,isns):
    r,ops=_ed(t,X,N,self_,D,isns)
    old=set(t.split('\n')); L=r.split('\n')
    for i,l in enumerate(L):
        if l not in old and re.search(r'[\w*&>]\s?>>',l) and '<' in l and not re.search(r'>>\s*\(?[\d(]',l):
            while re.search(r'>>',l): l=l.replace('>>','> >')
            L[i]=l
    return '\n'.join(L),ops
RS.moveclass,RS.rename,RS.specialise,RS.tomember,RS.tmpltype,RS.edit=moveclass,rename,specialise,tomember,tmpltype,edit
# --- destructor stand-ins of one base class, and the guard against renaming one retail class into another
import naming_status as _NS
_CL={m for n in _NS.pdb_sets() for m in re.findall(r'(?:\?\w+|\?\?[0-9A-Z_]{1,3})@?(\w+)@(?:\w+@)*@',n)}|{m[1] for n in _NS.pdb_sets() for m in [re.match(r'\?\?(?:0|1|_G|_E|_7)(\w+)@',n)] if m}
def basedtor(t,X,N,D,isns):
    """`K::Dtor()` of the row's own class K stands for the destructor of K's base B: K derives from B (shared header), the call names B's destructor"""
    x,n=RS.und(X,D),RS.und(N,D); B=n['path'][-1]
    if not x['path'] or '<' in x['path'][-1]: raise Hand('free stand-in')
    K=x['path'][-1]; F=x['fn']
    if K==B or re.search(r'@|_[0-9a-f]{8}$|Native$|^BaseInput$|^CBase$',K): raise Hand('not a retail class')
    b=blank(t); cd=classdef(b,K)
    if len(cd)!=1: raise Hand('%d definitions of %s'%(len(cd),K))
    s,o,e=cd[0]
    if ':' in b[s:o]: raise Hand('%s has a base in the row already'%K)
    if re.search(r'\bvirtual\b',b[o:e]): raise Hand('%s has virtual functions of its own in the row'%K)
    body=t[o+1:e]; bb=b[o+1:e]
    m=re.findall(r'(?:virtual\s+)?(?:void\s+)?%s\s*\(\s*(?:void)?\s*\)\s*;'%re.escape(F),bb)
    if len(m)!=1: raise Hand('%d declarations of %s'%(len(m),F))
    p=bb.index(m[0]); q=p+len(m[0]); nl=t.find('\n',o+1+q); tail=t[o+1+q:nl] if nl>0 else ''
    if tail.strip().startswith('//') and nl<e: q=nl-o-1
    body=body[:p].rstrip(' ')+body[q:]
    v=re.match(r'\s*(?:(?:public|private)\s*:)?\s*void\s*\*\s*\w*(?:vft|vtable|vtbl|vptr|table)\w*\s*;[^\n]*',body)
    if v: body=body[v.end():] if not re.match(r'\s*(public|private)',body) else re.sub(r'void\s*\*\s*\w+\s*;[^\n]*','',body,1)
    t2=t[:o].rstrip()+' : public '+B+' '+t[o:o+1]+body+t[e:]; b=blank(t2)
    t2,k=sub(r'(?:\bthis\s*->\s*|(?<![\w.>~:]))%s\s*\(\s*\)(?=\s*;)'%re.escape(F),(lambda m:'this->%s::~%s()'%(B,B)),t2)
    if not k: raise Hand('no call on this')
    inc='#include "engine/%s.h"\n'%B
    if inc.strip() not in t2:
        L=t2.split('\n'); i=0
        while i<len(L) and (not L[i].strip() or L[i].lstrip().startswith(('//','#pragma'))): i+=1
        t2='\n'.join(L[:i]+[inc.strip()]+L[i:])
    return t2,['%s derives from %s (shared header) and calls its destructor (%d)'%(K,B,k)]
_ed3=edit
_ENG=os.environ['FABLE_ROOT']+'/rebuild/include/engine/'
def edit(t,X,N,self_,D,isns):
    if self_ and N.startswith('??_G'): raise Hand('compiler-made ??_G: build it from the constructor row or a scaffold over the shared header')
    if not self_ and re.match(r'\?\?1(CBaseClass|CBaseClassNonCopyable)@@',N):
        try: return basedtor(t,X,N,D,isns)
        except Hand as e:
            x=RS.und(X,D); K=x['path'][-1] if x['path'] else ''
            if K and not re.search(r'@|_[0-9a-f]{8}|Native|^BaseInput$|^CBase$',K) and K not in('CBaseClass','CBaseClassNonCopyable'): raise Hand('%s is a class of its own (%s): its deleting destructor row should be the compiler-made ??_G'%(K,e))
    elif not self_ and N.startswith('??1') and re.match(r'\?(?!\?)\w+@\w+@@',X):
        n=RS.und(N,D)
        if len(n['path'])==1 and os.path.exists(_ENG+n['path'][0]+'.h'):
            try: return basedtor(t,X,N,D,isns)
            except Hand: pass
    return _ed3(t,X,N,self_,D,isns)
RS.edit=edit
# --- free stand-in of a static member; definition of a template function's instance
_ff=RS.freefn
def tostatic(t,x,n,ops,isns):
    K=n['path'][-1]; F,G=x['fn'],n['fn']
    if len(n['path'])!=1 or '<' in K: raise Hand('static member of %s'%'::'.join(n['path']))
    if len(x['args'])!=len(n['args']): raise Hand('number of parameters differs')
    t=RS.typeedits(x,n,t,ops,isns); b=blank(t)
    L=[m for m in re.finditer(r'(?:extern\s+)?[\w:]+(?:\s+const)?[\s*&]+__fastcall\s+%s\s*\([^;{}]*\)\s*;'%re.escape(F),b)]
    if len(L)!=1: raise Hand('%d declarations of %s in the row text'%(len(L),F))
    if re.search(r'#[ \t]*include[^\n]*/%s\.h'%K,t): raise Hand('static member of %s, which a shared header declares'%K)
    d='static %s __fastcall %s(%s);'%(n['ret'],G,', '.join(n['args'])); cd=classdef(b,K); ed=[]
    if cd: ed=[(L[0].start(),L[0].end(),''),(cd[0][1]+1,cd[0][1]+1,' public: '+d+(' private:' if b[cd[0][0]:].startswith('class') else ''))]
    else: ed=[(L[0].start(),L[0].end(),'class %s { public: %s };'%(K,d))]; ops.append('NEW small model of '+K)
    c=0
    for s,o,e in RS.calls(b,F,[(L[0].start(),L[0].end())]):
        if b[:s].rstrip().endswith('::'): s=b[:s].rstrip()[:-2].rstrip().__len__()
        ar=[RS.conv(z,x['args'][i],n['args'][i]) if x['args'][i]!=n['args'][i] and NAMES.sub('@',x['args'][i])!=NAMES.sub('@',n['args'][i]) else z for i,z in enumerate(csplit(t[o+1:e]))]; ed.append((s,e+1,'%s::%s(%s)'%(K,G,', '.join(ar)))); c+=1
    if not c: raise Hand('no call of %s in the row text'%F)
    for s,e,z in sorted(ed,reverse=True): t=t[:s]+z+t[e:]
    ops.append('static member: '+d[:140]); return t,ops
_tm2=RS.tomember
def tomember2(t,x,n,self_,ops,isns):
    if n['static'] and not self_: return tostatic(t,x,n,ops,isns)
    return _tm2(t,x,n,self_,ops,isns)
RS.tomember=tomember2
def freefn2(t,x,n,self_,ops,isns):
    if not(self_ and n['targs']): 
        if self_ and not n['targs'] and x['path']==n['path'] and len(x['args'])==len(n['args']) and all(NAMES.sub('@',a)==NAMES.sub('@',c) for a,c in zip(x['args'],n['args'])):
            t=RS.typeedits(x,n,t,ops,isns); b=blank(t)
            if re.search(r'\b%s\b'%re.escape(n['fn']),b) and n['fn']!=x['fn']: raise Hand('the row already uses %s'%n['fn'])
            t,k=sub(r'(?<![\w:.>])%s(?=\s*\()'%re.escape(x['fn']),n['fn'],t); ops.append('rename %s -> %s'%(x['fn'],n['fn'])); return t,ops
        if not self_:
            b=blank(t); L=[m for m in re.finditer(r'(?:(?<=[;{}\n])|^)[ \t]*(?:extern\s+)?[\w:]+[\s*&]+(?:__fastcall\s+|__cdecl\s+|__stdcall\s+)?%s\s*\([^;{}]*\)\s*;'%re.escape(x['fn']),b) if 'return' not in m[0]]
            for m in reversed(L[1:]): t=t[:m.start()]+t[m.end():]
        return _ff(t,x,n,self_,ops,isns)
    if len(x['args'])!=len(n['args']): raise Hand('number of parameters differs')
    if x['targs']: raise Hand('another template function')
    t=RS.typeedits(x,n,t,ops,isns); F,G=x['fn'],n['fn']; ns='::'.join(n['path']); b=blank(t)
    D=[]
    for m in re.finditer(r'(?:^|(?<=[;}\n]))[ \t]*((?:extern\s+"C"\s+)?[\w][\w\s*&:<>,]*?\s*__fastcall)\s+%s\s*\('%re.escape(F),b,re.M):
        c=match(b,m.end()-1,'(',')'); q=re.match(r'\s*([{;])',b[c+1:])
        if q: D.append((m.start(),m.end()-1,c,q[1],b[:m.start()].count('{')-b[:m.start()].count('}')))
    df=[z for z in D if z[3]=='{']
    if len(df)!=1: raise Hand('%d definitions of the free %s'%(len(df),F))
    s,o,c,_,depth=df[0]
    ar=csplit(t[o+1:c]); vs=[(re.search(r'(\w+)\s*(?:\[\])?\s*$',blank(z)) or [None,''])[1] for z in ar]
    na=['%s %s'%(a,v if v not in('long','int','char','bool','float','short','unsigned') else '') for a,v in zip(n['args'],vs)]
    dg,ds=RS.fwd(' '.join(n['args']+[n['ret'],n['targs']]),t,s,isns); g=RS.generic(n,isns)
    head=' '.join(dg)+' '+('namespace %s { %s %s }'%(ns,' '.join(ds),g) if ns else g)
    be=match(b,b.index('{',c)); body=t[b.index('{',c):be+1]
    if re.search(r'(?<![\w:.>])%s\s*\('%re.escape(F),blank(body)): raise Hand('the template function calls itself')
    new='%s\ntemplate <> %s __fastcall %s%s<%s >(%s)\n%s'%(head,n['ret'],ns+'::' if ns else '',G,n['targs'],', '.join(na),body)
    if depth: raise Hand('template function definition inside a namespace of the row')
    t=t[:s]+new+t[be+1:]
    for z in sorted(D,reverse=True):
        if z[3]==';' and z[0]<s: j=b.index(';',z[2])+1; t=t[:z[0]]+t[j:]
    ops.append('definition as the explicit specialisation %s<%s>'%(G,n['targs'][:80])); return t,ops
RS.freefn=freefn2
# --- moveup: the member is declared in a stand-in (or a derived class), the proven owner is a base of it in the same row: the declaration moves there
_ed4=RS.edit
def bases(b,A,seen=()):
    r=[]
    for s,o,e in classdef(b,A):
        for z in re.findall(r'\b(?!public\b|protected\b|private\b|virtual\b)(\w+)\s*(?:,|$)',b[s:o].partition(':')[2].rstrip()):
            if z not in seen: r+=[z]+bases(b,z,tuple(seen)+(A,z))
    return r
def moveup(t,X,N,self_,D,isns):
    x,n=RS.und(X,D),RS.und(N,D)
    if not x['path'] or not n['path'] or len(x['path'])!=1 or len(n['path'])!=1 or x['path']==n['path'] or '<' in x['path'][0]+n['path'][0]: return None
    A,B=x['path'][0],n['path'][0]; b=blank(t)
    if B not in bases(b,A) or self_ or 'deleting' in n['fn'] or x['fn'] in(A,'~'+A) or n['fn'] in (B,'~'+B): return None
    ops=['the declaration of %s moves from %s to its base %s'%(x['fn'],A,B)]
    if not classdef(b,B): raise Hand('the base %s of %s is declared in a shared header: %s belongs there'%(B,A,n['fn']))
    s,o,e=classdef(b,A)[0]; L=RS.decls(b,x['fn'],o,e)
    if len(L)!=1: raise Hand('%d declarations of %s in %s'%(len(L),x['fn'],A))
    k,a,p,c,z,body,cn=L[0]
    if body=='{': raise Hand('%s has a body in %s'%(x['fn'],A))
    st=t[k:z]; t=t[:k]+t[z:]; b=blank(t); s,o,e=classdef(b,B)[0]
    if RS.decls(b,n['fn'],o,e): return t,['%s already declares %s: the second declaration in %s goes'%(B,n['fn'],A)]
    key=b[s:o].split()[0]; q=b.rfind('}',o,e); t=t[:e]+' public: '+st+' '+t[e:]
    t,o2=RS.member(t,X,N,dict(x,path=n['path']),n,self_,ops,isns)
    return t,ops
def edit(t,X,N,self_,D,isns):
    r=moveup(t,X,N,self_,D,isns)
    return r if r else _ed4(t,X,N,self_,D,isns)
RS.edit=edit
