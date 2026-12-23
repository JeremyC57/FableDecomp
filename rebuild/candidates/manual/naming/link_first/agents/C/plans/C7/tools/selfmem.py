"""selfmem.py: selfmem(t, X, P, D, isns, ov): the row's definition of X (a free function on a pointer, or a member of a stand-in class S) becomes the member P of the real class:
 head from P's signature, the old body kept with `S* self = (S*)this` / `T* p = (T*)this`, the declaration added to the row's own class, or as a guarded add-only opt-in to the
 shared header, or (no header) to a declaration-only class. Returns (text, ops, optins[(header, macro, access, declaration)])"""
import re,os
import respell as RS
from fixes import blank
def anyc(t): return re.sub(r'\b(class|struct|enum|union) ','',t)
def hdr_classes(h,C):
    b=blank(h); return RS.classdef(b,C)
def selfmem(t,X,P,D,isns,OV,addr,bodyless=False):
    x,n=RS.und(X,D),RS.und(P,D); b=blank(t); ops=[]; opt=[]
    if '<' in n['fn'] or n['targs'] or any('<' in z for z in n['path']) or not n['path']: raise RS.Hand('template member')
    C=n['path'][-1]; ns=n['path'][:-1]
    if any(not isns(z) for z in ns): raise RS.Hand('nested class member')
    dtor=n['fn'].startswith('~'); ctor=n['fn']==C
    free=not x['path'] or not isns(x['path'][-1])==False and x['path'][-1] not in ('',) and not RS.classdef(b,x['path'][-1]) and x['cc']!='__thiscall'
    S=None if x['cc']!='__thiscall' else x['path'][-1]
    q=(re.escape(S.split('<')[0])+r'\s*::\s*' if S else '')+re.escape(x['fn'])
    H=[]
    for m in re.finditer(r'(?<![\w:~])%s\s*\('%q,b):
        e=RS.match(b,m.end()-1,'(',')'); k=re.match(r'\s*(const)?\s*(:[^{;]*)?\{',b[e+1:])
        if k: H.append((m,e,e+1+k.end(),k))
    if len(H)!=1: raise RS.Hand('%d definitions of %s'%(len(H),x['fn']))
    m,e,bo,k=H[0]
    if k[2]: raise RS.Hand('initialiser list')
    s=max(b.rfind(';',0,m.start()),b.rfind('}',0,m.start()),b.rfind('\n#',0,m.start()))
    if b[s:s+2]=='\n#': s=b.index('\n',s+1)
    s+=1
    while b[s].isspace(): s+=1
    oldret=b[s:m.start()].strip(); pr=[z for z in RS.commas(t[m.end():e]) if z and z!='void']; pr=[re.sub(r'/\*.*?\*/|//[^\n]*','',z).strip() for z in pr]
    end=RS.match(b,bo-1); body=t[bo:end]
    pro=''; 
    if not S and not n['static']:
        z=pr[0]; w=re.search(r'(\w+)$',z)
        if x['cc']=='__fastcall' or 1:
            if '*' in z or '&' in z:
                if x['cc']=='__stdcall': raise RS.Hand('stdcall stand-in with a pointer first')
                ty=z[:w.start()].strip() if w and not z.endswith('*') else z; nm=w[1] if w and not z.endswith('*') else ''
                if nm: pro+='    %s %s = (%s)this;\n'%(ty,nm,ty) if '*' in ty else '    %s %s = *(%s*)this;\n'%(ty,nm,ty.replace('&',''))
                pr=pr[1:]
            elif x['cc']=='__stdcall': pass
            else: raise RS.Hand('first parameter is no pointer')
        if x['cc']=='__fastcall' and pr and len(pr)==len(n['args'])+1: pr=pr[1:]      # the dummy edx parameter
    if len(pr)!=len(n['args']): raise RS.Hand('parameters: %d in the row, %d in %s'%(len(pr),len(n['args']),n['fn']))
    par=[]
    for i,(o,a) in enumerate(zip(pr,n['args'])):
        w=re.search(r'(\w+)$',o); nm=w[1] if w and not re.fullmatch(r'(unsigned |signed |const |long |short )*(int|long|char|short|bool|float|double|__int64)',o) and not re.search(r'(class|struct|enum) \w+$',o) and ' ' in o or w and re.search(r'[*&]\w+$',o) else ''
        oty=o[:w.start()].strip() if nm else o; nt=RS.pname(a)[0] if False else a
        if not nm: par.append(a); continue
        same=anyc(oty).replace(' ','').replace('const','')==anyc(a).replace(' ','').replace('const','') or re.fullmatch(r'(unsigned )?int',oty) and a.replace('long','int')==oty
        cq=lambda z: bool(re.search(r'\bconst\b',z))
        if same and cq(oty)==cq(a): par.append(a+' '+nm); continue
        if a.endswith(']') or '(' in a: raise RS.Hand('parameter '+a)
        par.append(a+' '+nm+'_')
        if a.endswith('&') and oty.endswith('*'): pro+='    %s %s = (%s)&%s_;\n'%(oty,nm,oty,nm)
        elif a.endswith('&') and oty.endswith('&'): pro+='    %s %s = (%s)%s_;\n'%(oty,nm,oty,nm)
        elif a.endswith('&'): pro+='    %s %s = *(%s*)&%s_;\n'%(oty,nm,oty,nm)
        elif oty.endswith('&'): pro+='    %s %s = (%s)*%s_;\n'%(oty,nm,oty,nm)
        elif re.search(r'\b(class|struct) [\w:<>, ]+$',a): pro+='    %s& %s = *(%s*)&%s_;\n'%(oty,nm,oty,nm)
        else: pro+='    %s %s = (%s)%s_;\n'%(oty,nm,oty,nm)
    keep=False
    if S:
        sd=RS.classdef(b,S); o=len(sd)==1
        inner=b[sd[0][1]+1:sd[0][2]] if o else ''; members=set(re.findall(r'\b(\w+)\s*(?:\[[^\]]*\])*\s*[;,(]',inner))-{'if','while','for','return','sizeof','void','char','int','long','bool','float','unsigned'}
        members-={x['fn'],S}
        base=re.search(r'\b%s\s*:\s*(?:public\s+)?%s\b'%(S,C),b)
        bb=blank(body)
        locals_=set(re.findall(r'[\w>*&]\s+[*&]*(\w+)\s*[=;,\[(]',bb))|set(re.findall(r'(\w+)$','\n'.join(pr),re.M))
        used={w for w in members if re.search(r'(?<![\w.>:])%s\b'%w,re.sub(r'this\s*->\s*','',bb))}
        need=o and S!=C and (not base or any(re.search(r'\b%s\b'%w,bb) for w in members))
        if need and S!=C:
            keep=True; pro='    %s* const self = (%s*)this;\n'%(S,S)+pro
            out='';i=0
            for g in re.finditer(r'\bthis\b\s*(->)?|(?<![\w.>:])([A-Za-z_]\w*)\b',bb):
                if g[0].startswith('this'): out+=body[i:g.start()]+'self'+(g[1] or ''); i=g.end(); continue
                w=g[2]
                if w in members and w not in locals_ and not re.search(r'(\.|->|::)\s*$',bb[:g.start()]) : out+=body[i:g.start()]+'self->'+w; i=g.end()
            body=out+body[i:]
    if bodyless: pass
    cst=' const' if n['const'] else ''
    if cst: pro=pro.replace('* const self = (%s*)this'%S,'* const self = (%s*)this'%S)
    full='::'.join(ns+[C]); r='' if dtor or ctor else n['ret']+' '
    cc='' if n['cc'] in('__thiscall',) or (n['static'] and n['cc']=='__fastcall') else n['cc']+' '
    cc='__fastcall ' if n['static'] and n['cc']=='__fastcall' else cc
    fnn=n['fn']
    decl='%s%s%s%s(%s)%s;'%('static ' if n['static'] else 'virtual ' if n['virtual'] else '',r,cc,fnn,', '.join(par),cst)
    if r and r.strip()!='void' and oldret and 'void' in oldret and '*' not in oldret: raise RS.Hand('the row returns nothing, the name %s'%n['ret'])
    head='%s%s%s::%s(%s)%s\n{\n'%(r,cc,full,fnn,', '.join(par),cst)
    rr=anyc(re.sub(r'\b(FABLE_\w+|__\w+call|static|inline|extern\s+"C"|extern)\b','',oldret)).strip()
    if r and rr and anyc(n['ret']).replace(' ','')!=rr.replace(' ','') and rr!='void':
        body=re.sub(r'\breturn\s+([^;]+);',lambda z:'return (%s)(%s);'%(n['ret'],z[1]) if not n['ret'].endswith('&') else 'return *(%s*)(%s);'%(n['ret'][:-1].strip(),z[1]),body)
    new=head+pro+body.lstrip('\n')+t[end]
    t2=t[:s]+new+t[end+1:]; shift=s
    ops.append('definition %s -> %s'%(x['fn'],full+'::'+n['fn']))
    # old declarations
    if S:
        b2=blank(t2); sd=RS.classdef(b2,S)
        for g in sd[:1]:
            mm=re.search(r'[ \t]*(?:virtual\s+)?[\w:*& <>,]*?\b%s\s*\([^;{}]*\)\s*(?:const)?\s*;[^\n]*\n?'%re.escape(x['fn']),b2[g[1]+1:g[2]])
            if mm: t2=t2[:g[1]+1+mm.start()]+t2[g[1]+1+mm.end():]
    b2=blank(t2)
    if S and S!=C and not keep:
        sd=RS.classdef(b2,S)
        if len(sd)==1:
            z=b2.index(';',sd[0][2])+1; ls=t2.rfind('\n',0,sd[0][0])+1; t2=t2[:ls]+t2[z:].lstrip('\n'); b2=blank(t2); ops.append('stand-in %s removed'%S)
        t2=re.sub(r'^(?:class|struct) %s;[^\n]*\n'%S,'',t2,flags=re.M); t2=re.sub(r'\b(?:class |struct )?%s\b'%S,C,t2); b2=blank(t2)
    # class declaration
    pos=b2.index(full+'::'+n['fn']); ad=n['access'] or 'public'
    ty=' '.join([n['ret']]+n['args'])
    cd=RS.classdef(b2,C)
    if cd:
        g=cd[0]
        old=re.search(r'(?<![~\w])[ \t]*(?:virtual\s+)?[\w:*& <>,]*?(?<![~\w])%s\s*\([^;{}]*\)\s*(?:const)?\s*;[^\n]*\n?'%re.escape(n['fn']),b2[g[1]+1:g[2]])
        if old: t2=t2[:g[1]+1+old.start()]+('\n' if not old[0].startswith('\n') and 0 else '')+t2[g[1]+1+old.end():]; b2=blank(t2); g=RS.classdef(b2,C)[0]
        de,st=RS.fwd(ty,t2,g[0],isns)
        t2=t2[:g[2]]+'%s:\n    %s   // 0x%s\n'%(ad,decl,addr.upper())+t2[g[2]:]; pre=de+(['namespace std { %s }'%' '.join(st)] if st else [])
        ls=t2.rfind('\n',0,g[0])+1; t2=t2[:ls]+''.join(z+'\n' for z in pre)+t2[ls:]; ops.append('declaration in the row\'s %s'%C)
    else:
        h='rebuild/include/engine/%s.h'%C; hp=OV+'/'+h; inc='#include "engine/%s.h"'%C
        if os.path.exists(hp):
            ht=open(hp,encoding='latin1').read()
            if n['virtual'] and not re.search(r'virtual[^;]*\b%s\s*\('%re.escape(n['fn']),blank(ht)): raise RS.Hand('virtual member not in the shared header')
            mac='FABLE_RETAIL_%s_HPORT_%s'%(C.upper(),addr.upper())
            if inc in t2: t2=t2.replace(inc,'#define %s\n%s'%(mac,inc),1)
            else:
                i=0
                for y in re.finditer(r'^(//[^\n]*|\s*)\n',t2,re.M):
                    if y.start()==i: i=y.end()
                    else: break
                fw=re.search(r'^(class|struct) %s;[^\n]*\n'%C,t2,re.M)
                t2=t2[:i]+'#define %s\n%s\n'%(mac,inc)+t2[i:]
            if not n['virtual']: opt.append((h,mac,ad,decl,P,ty))
            ops.append('declaration as opt-in %s of the shared header'%mac)
        else:
            b2=blank(t2); i=max(b2.rfind(z,0,pos) for z in(';','}','\n#')); i=t2.index('\n',i+1)+1 if '\n' in t2[i+1:pos] else 0
            i=min(i,t2.rfind('\n',0,pos)+1)
            de,st=RS.fwd(ty,t2,i,isns); pre=de+(['namespace std { %s }'%' '.join(st)] if st else [])
            cls='class %s { public: %s%s };'%(C,'' if ad=='public' else ad+': ',decl)
            t2=re.sub(r'^(?:class|struct) %s;[^\n]*\n'%C,'',t2,flags=re.M) if False else t2
            t2=t2[:i]+''.join(z+'\n' for z in pre)+''.join('namespace %s { '%z for z in ns)+cls+' }'*len(ns)+'   // 0x%s (PDB spelling)\n'%addr.upper()+t2[i:]; ops.append('declaration-only class %s'%C)
    return t2,ops,opt
def write_optins(opt,OV,ME,rel,which):
    """guarded opt-in blocks; which: index of the class definition in the header (several #if branches)"""
    done=[]
    for h,mac,ad,decl,P,ty in opt:
        p=OV+'/'+h; ht=open(p,encoding='latin1').read(); C=re.search(r'engine/(\w+)\.h',h)[1]
        cd=RS.classdef(blank(ht),C)
        if which>=len(cd): return False
        g=cd[which]
        if '#ifdef %s\n'%mac in ht[g[1]:g[2]]: continue      # stands there already
        ls=ht.rfind('\n',0,g[2])+1
        if ht[ls:g[2]].strip(): return False
        blk='#ifdef %s\n    // hport opt-in (add-only, off by default): the retail declaration this header lacks (PDB spelling %s).\n%s:\n    %s\n#endif\n'%(mac,P,ad,decl)
        ht=ht[:ls]+blk+ht[ls:]
        names=[z for z in re.findall(r'\b(class|struct) (\w+)(?![\w:<])',ty) if z[1]!='std' and not re.search(r'\b(class|struct)\s+%s\b'%z[1],blank(ht[:g[0]]))]
        if names:
            l0=ht.rfind('\n',0,g[0])+1; ht=ht[:l0]+'#ifdef %s\n%s   // hport: types the opt-in declaration names\n#endif\n'%(mac,' '.join('%s %s;'%z for z in dict.fromkeys(names)))+ht[l0:]
        open(p+'.n','w',encoding='latin1').write(ht); os.replace(p+'.n',p); done.append((h,mac,ad,decl,P,rel))
    open(ME+'/data/optins.tsv','a').write(''.join('\t'.join(z)+'\n' for z in done)); return True
def drop_optins(opt,OV):
    for h,mac,ad,decl,P,ty in opt:
        p=OV+'/'+h; ht=open(p,encoding='latin1').read(); ht=re.sub(r'#ifdef %s\n.*?#endif\n'%mac,'',ht,flags=re.S); open(p,'w',encoding='latin1').write(ht)
