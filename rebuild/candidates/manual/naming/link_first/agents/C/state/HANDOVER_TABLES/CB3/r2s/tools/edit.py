#!/usr/bin/env python3
"""edit.py: writes a class's proven virtual functions into one definition of the class, in a shared header or a row source.
rewrite(text, class, v, line=None) -> (new text, notes). Declarations without a body that the block replaces go; a body stays at the block's place (under
its old condition, with the plain declaration as the other branch); stand-ins (v00, vfunc_3, UnknownSlot..) go; members and other functions stay."""
import re,os,sys
KW={'return','if','while','for','switch','sizeof','operator'}
def strip(t):
    """t with comments, strings and preprocessor lines blanked, same length"""
    out=list(t); 
    for m in re.finditer(r'//(?:\\\n|[^\n])*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',t,re.S):
        for i in range(m.start(),m.end()):
            if out[i]!='\n': out[i]=' '
    s=''.join(out); st=[]; cut=[]
    for m in re.finditer(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|else|elif|endif)\b[^\n]*',s,re.M):
        k=m.group(1)
        if k.startswith('if'): st.append([[m.end(),None]])
        elif st:
            st[-1][-1][1]=m.start()
            if k!='endif': st[-1].append([m.end(),None])
            else:
                L=st.pop(); net=[s.count('{',a,b)-s.count('}',a,b) for a,b in L]
                if len(L)>1 and net[0]>0 and all(n==net[0] for n in net): cut+=L[1:]
    for a,b in cut:
        for i in range(a,b):
            if out[i] in '{}': out[i]=' '
    s=''.join(out)
    for m in re.finditer(r'^[ \t]*#(?:\\\n|[^\n])*',s,re.M):
        for i in range(m.start(),m.end()):
            if out[i]!='\n': out[i]=' '
    return ''.join(out)
def find(text,cls,line=None):
    """(start of `class`, position of `{`, position of `}`) of the definition of cls (short name) at or after the 1-based line's predecessor"""
    s=strip(text); short=cls.split('::')[-1]; c=[]
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\s*\(\s*\w+\s*\)\s*)?(?:FABLE_\w+\s+)?'+re.escape(short)+r'\s*(:(?!:)[^;{(]*)?\{',s): c.append(m)
    if not c: return None
    if line is not None:
        ln=[(abs(text.count('\n',0,m.end()-1)+1-line),m) for m in c]; m=min(ln,key=lambda z:z[0])[1]
    else: m=c[0]
    o=m.end()-1; d=0
    for i in range(o,len(s)):
        if s[i]=='{': d+=1
        elif s[i]=='}':
            d-=1
            if d==0: return m.start(),o,i
def items(text,o,e):
    """members of the class body text[o+1:e]: (kind, start, end, conditions)"""
    s=strip(text); i=o+1; out=[]; cond=[]
    pp=[(m.start(),m.end(),m.group(0)) for m in re.finditer(r'^[ \t]*#(?:\\\n|[^\n])*',text,re.M) if o<m.start()<e and s[m.start():m.end()].strip()=='']
    pi=0; st=None; d=p=0
    def flush():
        pass
    while i<e:
        if pi<len(pp) and i>=pp[pi][0]:
            a,b,t=pp[pi]; pi+=1; w=re.sub(r'//.*|/\*.*?\*/','',t.replace('\\\n',' ')).strip(); k=re.match(r'#\s*(\w+)\s*(.*)',w)
            if k and st is None:
                q,r=k.groups()
                if q=='ifdef': cond=cond+[('defined(%s)'%r.strip(),)]
                elif q=='ifndef': cond=cond+[('!defined(%s)'%r.strip(),)]
                elif q=='if': cond=cond+[('('+r+')',)]
                elif q in('else','elif') and cond:
                    prev=cond[-1]; neg='!('+(' || '.join(prev))+')' 
                    cond=cond[:-1]+[((neg if q=='else' else neg+' && ('+r+')'),)] if q=='else' else cond[:-1]+[(neg+' && ('+r+')',)]
                elif q=='endif' and cond: cond=cond[:-1]
                out.append(('pp',a,b,tuple(c[0] for c in cond),q))
            i=b; continue
        ch=s[i]
        if st is None:
            if ch.isspace() or ch==';': i+=1; continue
            m=re.match(r'(public|protected|private)\s*:(?!:)',s[i:i+40])
            if m: out.append(('label',i,i+m.end(),tuple(c[0] for c in cond),m.group(1))); i+=m.end(); continue
            st=i; d=p=0
        if ch in'([': p+=1
        elif ch in')]': p-=1
        elif ch=='{': d+=1
        elif ch=='}':
            d-=1
            if d==0 and p==0:
                head=s[st:i+1]
                if not re.match(r'\s*(class|struct|union|enum|typedef)\b',head) and '(' in head.split('{')[0]:
                    j=i+1; out.append(('member',st,j,tuple(c[0] for c in cond),'body')); st=None; i=j; continue
        elif ch==';' and d==0 and p==0:
            out.append(('member',st,i+1,tuple(c[0] for c in cond),'decl')); st=None
        i+=1
    return s,out
def fname(s):
    """name of the function a member declares, or None"""
    h=s.split('{')[0]; h=re.sub(r'__declspec\s*\([^)]*\)','',h)
    if re.match(r'\s*(typedef|friend|using|template|class\s+\w+\s*;|struct\s+\w+\s*;|enum|static)\b',h): return None
    m=re.search(r'(operator\s*[^\s\w(]+|operator\s*\(\s*\)|~?\s*[A-Za-z_]\w*)\s*\(',h)
    if not m: return None
    n=re.sub(r'\s','',m.group(1)); return None if n in KW else n
def nargs(s):
    h=s.split('{')[0]; m=re.search(r'\(',h)
    if not m: return 0
    d=0;c=1;b=''
    for ch in h[m.start():]:
        if ch in '(<[': d+=1
        elif ch in ')>]':
            d-=1
            if d==0: break
        elif ch==',' and d==1: c+=1
        b+=ch
    b=b[1:].strip(); return 0 if b in('','void') else c
STAND=re.compile(r'^(v|a|b|c|o|e|s|i|f|m|q|r|x|h|virt|vfunc|vf|vt|slot|Slot|Virtual|virtual|Unknown\w*|Unproven\w*|unk\w*|pad|Pad|_pad|dummy\w*|Dummy\w*|_?v_|Reserved|reserved|V|S|func|fn|Vfunc|VFunc|VSlot|vslot|Vtable\w*|_v|_vf|_vfunc|_slot|p|n|t|u|w|k|l|d|g|j|y|z)_?\d*[0-9A-Fa-f]*(_\w+)?$')
def rewrite(text,cls,v,line=None,known=(),why='',dtor=True):
    f=find(text,cls,line)
    if not f: return None,'definition not found'
    a,o,e=f; short=cls.split('::')[-1]; dl=v.decl(cls)
    if dl is None: return None,'no PDB record'
    s,it=items(text,o,e); notes=[]
    can=[(m,m['access']) for m,k,w in dl if k]; drop=[m for m,k,w in dl if not k]
    byname={}
    for m,_ in can: byname.setdefault(m['name'],[]).append(m)
    has={}; dele=[]; body={}
    for x in it:
        if x[0]!='member': continue
        t=text[x[1]:x[2]]; st=s[x[1]:x[2]]; n=fname(st)
        if n is None: continue
        isv=bool(re.match(r'\s*(?:inline\s+)?virtual\b',st)) or bool(re.search(r'\bvirtual\b',st.split('(')[0]))
        if n=='~'+short:
            has.setdefault(n,[]).append((x,t)); continue
        if n in byname:
            c=[m for m in byname[n] if (0 if not m['key'][1] else len(split(m['key'][1])))==nargs(st)] 
            cc=[m for m in c if m['key'][2]==bool(re.search(r'\)\s*(volatile\s*)?const\b',st.split('{')[0]))] or c
            if cc:
                if x[4]=='body': body.setdefault(id(cc[0]),[]).append((x,t))
                dele.append(x); continue
            if isv: dele.append(x); notes.append('other signature removed: '+' '.join(st.split())); 
            continue
        if isv:
            if x[4]=='body': notes.append('virtual with a body that retail\'s class does not declare: '+n); 
            dele.append(x); notes.append('removed '+n)
    # destructor: an existing one keeps its text
    lines=[]; acc=None
    def put(ac,l):
        nonlocal acc
        if ac!=acc: lines.append(ac+':'); acc=ac
        lines.append(l)
    dn='~'+short; moved=None
    order=[m for m,_ in can]
    # VC7.1 gives new overloads of one name their slots in the reverse order of their declaration
    for n in {m['name'] for m in order}:
        ix=[i for i,m in enumerate(order) if m['name']==n and m['slot'] is not None and not n.startswith('~')]
        for i,m in zip(ix,sorted((order[i] for i in ix),key=lambda m:-m['slot'])): order[i]=m
    if ':' not in re.sub('::','',s[a:o]): order.sort(key=lambda m:not (m['name'].startswith('~') and not m['prop'].endswith('intro')))   # the model has no base: the destructor holds slot 0
    own=sorted({(tg,n.split('::')[-1]) for m in order for tg,n in m['use'] if n.rpartition('::')[0]==cls and '<' not in n})
    fulldef=lambda n:any(x[0]=='member' and not x[3] and re.match(r'\s*(enum|class|struct)\s+'+n+r'\b',s[x[1]:x[2]]) and '{' in s[x[1]:x[2]] for x in it)
    if has.get(dn):
        un=[z for z in has[dn] if not z[0][3]]
        if un:
            moved=un[0]; 
    for tg,n in own: put('public','%s %s;'%(tg,n)) if not fulldef(n) else None
    for m in order:
        n=m['name']
        if n.startswith('~'):
            if moved: 
                tx=' '.join(moved[1].split()) if moved[0][4]=='decl' else moved[1]
                if not re.search(r'\bvirtual\b',tx.split('(')[0]): tx='virtual '+tx.strip()
                put('protected' if m['access']=='protected' else 'public',tx); dele.append(moved[0]); moved='done'
            elif has.get(dn):
                put(m['access'],'#if !('+' || '.join('('+' && '.join(z[0][3])+')' for z in has[dn])+')'); lines.append('virtual '+m['text']+';'); lines.append('#endif')
            elif dtor: put(m['access'],'virtual '+m['text']+';')
            continue
        d='virtual '+m['text']+(' = 0' if m['prop'].startswith('pure') else '')+';'
        d=shorten(d,cls)
        b=body.get(id(m))
        if b:
            un=[z for z in b if not z[0][3]]
            if un: put(m['access'],un[0][1].strip())
            else:
                put(m['access'],'')
                lines.pop(); first=True
                for x,t in b: lines.append(('#if ' if first else '#elif ')+' && '.join(x[3])); lines.append(t.strip()); first=False
                lines+=['#else',d,'#endif']
        else: put(m['access'],d)
    dflt='private' if text[a:a+5]=='class' else 'public'
    # access in force at the first member must not change
    blk='\n// Virtual functions as retail declares them (FableWin.pdb class record, one PDB'+(why and '; '+why)+').\n'+'\n'.join(l if l.startswith('#') or l.endswith(':') else '    '+l for l in lines)+'\n'+(dflt+':' if acc!=dflt and not re.match(r'\s*(public|protected|private)\s*:',s[o+1:e]) else '')
    # cut from the end
    cuts=[]
    for x in {(x[1],x[2]) for x in dele}: cuts.append(x)
    new=text
    for b0,e0 in sorted(cuts,reverse=True):
        le=new.find('\n',e0); le=len(new) if le<0 else le; rest=new[e0:le]
        if re.match(r'\s*(//.*)?$',rest): e0=le
        ls=new.rfind('\n',0,b0)+1
        if new[ls:b0].strip()=='' and e0==le and le<len(new): b0,e0=ls,le+1
        new=new[:b0]+new[e0:]
    r=new[:o+1]+blk+new[o+1:]
    return tidy(r,cls,o+len(blk)),notes
def tidy(text,cls,at):
    """takes out the `#if .. #endif` groups of the class body that hold no member any more, and labels with nothing behind them"""
    while True:
        s=strip(text); o=text.rfind('{',0,at); d=0; e=len(text)
        a,o,e=min((g for g in finds(text,cls)),key=lambda g:abs(g[1]-at) if g[1]<=at else 10**9)
        s,it=items(text,o,e); hit=None; st=[]
        for k,x in enumerate(it):
            if x[0]=='pp':
                if x[4] in('if','ifdef','ifndef'): st.append([x[1],True])
                elif x[4]=='endif' and st:
                    b,emp=st.pop()
                    if emp: hit=(b,x[2]); break
                    if st: st[-1][1]=False if not emp else st[-1][1]
            elif x[0]=='member':
                for z in st: z[1]=False
        if not hit: break
        b,q=hit; b=text.rfind('\n',0,b)+1; q=text.find('\n',q)+1
        text=text[:b]+text[q:]
    return text
def finds(text,cls):
    s=strip(text); short=cls.split('::')[-1]; out=[]
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\s*\(\s*\w+\s*\)\s*)?(?:FABLE_\w+\s+)?'+re.escape(short)+r'\s*(:(?!:)[^;{(]*)?\{',s):
        o=m.end()-1; d=0
        for i in range(o,len(s)):
            if s[i]=='{': d+=1
            elif s[i]=='}':
                d-=1
                if d==0: out.append((m.start(),o,i)); break
    return out
def split(a):
    d=0;o=[];c=''
    for ch in a:
        if ch in'<(': d+=1
        if ch in'>)': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    return o+[c] if (c.strip() or o) else []
def shorten(d,cls):
    if cls.startswith('NUISystem::'): d=re.sub(r'(?<![\w:])CFontBank\b','::CFontBank',d)       # NUISystem has a stand-in of the same name
    return d.replace('<::','< ::')
def forwards(v,classes):
    """forward declarations the blocks of these classes need: text to stand before the first of them"""
    use=set(); out=[]; inc=set(); nested=set()
    for c in classes:
        for m,k,w in v.decl(c) or []:
            if k: use|=m['use']
    names=set()
    def add(tag,n):
        if '<' in n:
            h=n.split('<')[0]
            if h.startswith('std::'): inc.add('#include "stlport/fable_containers.h"')
            else: names.add(('template',h))
            for x in re.findall(r'(?<![\w:])([A-Za-z_]\w*(?:::\w+)*)(?=\s*(?:const|\*|,|>))',n.split('<',1)[1]):
                if x.split('::')[0] not in('std','long','unsigned','char','bool','float','int','const','allocator','less','pair','short','double'): add('class',x)
            return
        names.add((tag,n))
    for t,n in use: add(t,n)
    by={}
    for t,n in names:
        p=n.split('::'); q='::'.join(p[:-1])
        if q and (q in v.P.full): nested.add((t,n)); continue
        by.setdefault(q,set()).add((t,p[-1]))
    for q in sorted(by):
        l=' '.join({'template':'template <class T> class %s;','class':'class %s;','struct':'struct %s;','enum':'enum %s;','union':'union %s;'}[t]%n for t,n in sorted(by[q],key=lambda z:(z[0]=='enum',z[1])))
        for z in q.split('::')[::-1] if q else []: l='namespace %s { %s }'%(z,l)
        out.append(l)
    return sorted(inc),out,nested
def outer(text,pos):
    """start of the line of the outermost namespace that holds pos, or of the class itself"""
    s=strip(text); st=[]
    for m in re.finditer(r'\bnamespace\b\s*\w*\s*\{|extern\s+"?\s*\{|\{|\}',s):
        if m.start()>=pos: break
        if m.group(0).endswith('{'): st.append(m.start())
        elif st: st.pop()
    p=st[0] if st else pos
    p=text.rfind('\n',0,p)+1
    return p
