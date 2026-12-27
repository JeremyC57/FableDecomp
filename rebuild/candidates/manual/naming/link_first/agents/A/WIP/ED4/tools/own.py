"""own.py : takes an RS6 row text (wrapper member around a __forceinline shell) apart and puts the shell's body into the rightly named member itself. flat(text) -> (text, notes)"""
import re
ID=r'[A-Za-z_]\w*'
def close(t,i,o='{',c='}'):
    n=0
    while True:
        if t.startswith('//',i): i=t.index('\n',i); continue
        if t[i] in '"\'':
            q=t[i]; i+=1
            while t[i]!=q: i+=2 if t[i]=='\\' else 1
        elif t[i]==o: n+=1
        elif t[i]==c:
            n-=1
            if n==0: return i
        i+=1
def split(s):
    r=[];n=0;b=''
    for ch in s:
        if ch in '<([': n+=1
        if ch in '>)]': n-=1
        if ch==',' and n==0: r.append(b.strip()); b=''
        else: b+=ch
    if b.strip(): r.append(b.strip())
    return r
def name(p):
    p=re.sub(r'/\*.*?\*/','',p).strip(); p=re.sub(r'\s*=.*','',p); m=re.match(r'(.*?[\s*&])(%s)$'%ID,p,re.S)
    if not m or m[1].strip() in('unsigned','const','struct','class'): return p,''
    return m[1].strip(),m[2]
def nocom(s): return re.sub(r'//[^\n]*|/\*.*?\*/','',s,flags=re.S)
def structbody(t,x):
    m=re.search(r'(?m)^[^\n/]*\b(?:struct|class)\s+%s\b\s*(:[^{;]*)?\{'%re.escape(x),t)
    if not m: return None
    i=t.index('{',m.end()-1); return m.start(),close(t,i),(m[1] or ''),t[i+1:close(t,i)]
def members(b):
    b=nocom(b); d='';n=0
    for ch in b:                      # drop inline bodies
        if ch=='{': n+=1
        if n==0: d+=ch
        if ch=='}': n-=1; d+=';' if n==0 else ''
    s=set()
    for st in d.split(';'):
        st=re.sub(r'\b(public|private|protected)\s*:','',st).strip()
        if not st or st.startswith(('typedef','using','friend')): continue
        m=re.search(r'(%s)\s*\('%ID,st)
        if m: s.add(m[1]); continue
        for q in split(re.sub(r'<[^;]*>','',st)):
            m=re.search(r'(%s)\s*(\[[^\]]*\])*\s*(:\s*\d+)?$'%ID,q)
            if m: s.add(m[1])
    return s
def flat(t):
    notes=[]
    # wrapper = last function definition
    ms=list(re.finditer(r'(?m)^(?!__forceinline)([^\n;{}/#]*\b[\w:<>, ]+::(?:operator[^\s(]*|~?\w+)(?:<[^\n]*>)?\s*\(([^\n]*)\)(?:\s*const)?)\s*\n\{\n(.*?)\n\}',t,re.S)); assert ms,'no wrapper'
    w=ms[-1]; head,wpar,wb=w[1],w[2],w[3]
    m=re.match(r'^\s*(return\s+)?(.*);\s*$',wb,re.S); assert m,'wrapper body'
    ret,call=bool(m[1]),m[2].strip()
    q=re.search(r'\(\(([\w: ]+?)(?: const)?\s*\*\)\s*this\)->(~?\w+)\(',call)
    if q: X,M=q[1].replace('const','').strip(),q[2]; F=None; oi=q.end()-1; st=q.start()
    else:
        q=re.search(r'(?<![\w)])(%s)\(\(([\w: ]+?)\s*\*\)\s*this'%ID,call); 
        if not q: 
            q=next((z for z in re.finditer(r'(?<![\w])(%s)\('%ID,call) if re.search(r'__forceinline [^\n(]*\b%s\s*\('%z[1],t)),None) or re.search(r'(?<![\w)])(%s)\(()\)'%ID,call); assert q,'call'
            X=None
        else: X=q[2].replace('const','').strip()
        F=q[1]; M=None; oi=q.end(1); st=q.start(1)
    e=close(call,oi,'(',')'); args=split(call[oi+1:e]); pre,post=call[:st],call[e+1:]
    # shell
    pat=(r'(?m)^__forceinline [^\n]*?\b%s::%s\s*\('%(re.escape(X.split('::')[-1]),re.escape(M)) if M else r'(?m)^(?:extern "C" )?__forceinline [^\n(]*?\b%s\s*\('%re.escape(F))
    s=re.search(pat,t) or re.search(pat.replace('__forceinline [^\\n','[^\\n'),t); assert s,'shell '+str((X,M,F))
    po=s.end()-1; pc=close(t,po,'(',')'); sp=split(nocom(t[po+1:pc])); bo=t.index('{',pc); bc=close(t,bo); body=t[bo+1:bc]
    if F and X: sp=sp[1:]; args=args[1:]
    self_name=name(split(nocom(t[po+1:pc]))[0])[1] if F and X else None
    wp=[name(p) for p in split(wpar)]; decl=[]; newp=[(ty,nm) for ty,nm in wp]
    for i,(p,a) in enumerate(zip(sp,args)):
        ty,nm=name(p)
        if a=='0' or not nm: continue
        k=re.search(r'\ba(\d+)\b',a); 
        if not k: notes.append('arg '+a); continue
        k=int(k[1])-1; wty=newp[k][0]
        n=lambda z:re.sub(r'\s+','',re.sub(r'\b(class|struct|const)\b','',z))
        if n(wty)==n(ty) or (wty in('long','unsigned long','int') and ty in('long','int','unsigned int','unsigned long')): newp[k]=(wty,nm)
        elif wty.endswith('&') and ty.endswith('*') and n(wty[:-1])==n(ty[:-1]) and ('const' in ty or 'const' not in wty):
            newp[k]=(wty,nm); body=re.sub(r'\b%s\s*->'%nm,nm+'.',body); body=re.sub(r'([(,=]\s*)\*%s\b'%nm,r'\1@@R@@',body); body=re.sub(r'(?<![\w.&*])%s\b(?!\s*[.\w])'%nm,'&'+nm,body).replace('@@R@@',nm)
        else:
            newp[k]=(wty,'p_'+nm if not nm.startswith('p_') else nm+'_in'); decl.append('    %s %s = %s;\n'%(ty,nm,re.sub(r'\ba%d\b'%(k+1),newp[k][1],a)))
    for i,(ty,nm) in enumerate(newp):
        if re.match(r'a\d+$',nm): body0=body
    C=re.search(r'([\w:]+)::(?:operator[^\s(]*|~?\w+)(?:<.*>)?\s*\(',head)[1]; cv='const ' if re.search(r'\)\s*const$',head) else ''
    if X:
        xb=structbody(t,X.split('::')[-1]); derived=xb and re.search(r':\s*(public\s+)?%s\b'%re.escape(C.split('::')[-1]),xb[2] or '')
        same=X.split('::')[-1]==C.split('::')[-1]
        if F:
            use=re.search(r'\b%s\b'%self_name,body)
            if use:
                if same or derived and not (members(xb[3]) & set(re.findall(r'\b%s->(\w+)'%self_name,body))):
                    body=re.sub(r'\b%s->'%self_name,'',body); body=re.sub(r'\b%s\b'%self_name,'this',body)
                else: decl.insert(0,'    %s* %s = (%s*)this;\n'%(X,self_name,X) if True else '')
        elif not same:
            mem=members(xb[3])-{M} if xb else set(); hit=[z for z in mem if re.search(r'(?<![\w.>:])(?:this->)?%s\b'%z,nocom(body))]
            if hit:
                for z in hit: body=re.sub(r'(?<![\w.>:])(?:this->)?(%s)\b'%z,r'self->\1',body)
                body=re.sub(r'\bthis\b(?!->)','self',body); decl.insert(0,'    %s* self = (%s*)this;\n'%(X,X))
            elif xb and not derived and 'this' in body: notes.append('this in body')
    if ret and (pre.strip() or post.strip()):
        def rr(m):
            return 'return %s%s%s;'%(pre,m[1] if re.match(r'^[\w>.\-]+$',m[1]) or not pre.strip() else '('+m[1]+')',post) if not (pre.count('(')>post.count('(') and post.startswith(')')) else 'return %s%s%s;'%(pre,m[1],post)
        body=re.sub(r'\breturn\s+([^;]+);',rr,body)
    head=re.sub(r'\(%s\)(\s*const)?$'%re.escape(wpar),lambda m:'('+', '.join(a+' '+b if b else a for a,b in newp)+')'+(m[1] or ''),head)
    if '\n' not in body.strip('\n') and body.strip() and not body.startswith('\n'): body='\n    '+body.strip()+'\n'
    if not body.startswith('\n'): body='\n'+body
    if not body.endswith('\n'): body+='\n'
    new=head+'\n{\n'+''.join(decl)+body[1:]+'}'
    t2=t[:w.start()]+'@@W@@'+t[w.end():]; sh=t[s.start():bc+1]; assert t2.count(sh)==1; t2=t2.replace(sh,'@@S@@'); 
    t2=re.sub(r'\n*@@W@@','',t2) if True else t2; t2=t2.replace('@@S@@',new)
    if M and X and X.split('::')[-1]!=C.split('::')[-1]:       # drop the old declaration, and an empty view
        xb=structbody(t2,X.split('::')[-1])
        if xb:
            b=re.sub(r'(?m)^[^\n;{}]*\b%s\s*\([^;{}]*\)[^;{}\n]*;[^\n]*\n'%re.escape(M),'',xb[3],1)
            i=t2.index('{',xb[0]); 
            if not nocom(b).strip() or not re.search(r'\bself\b|\b%s\b'%re.escape(X),t2[:xb[0]]+t2[t2.index(';',xb[1])+1:]): j=t2.index(';',xb[1])+1; t2=t2[:xb[0]]+t2[j:].lstrip('\n')
            else: t2=t2[:i+1]+b+t2[xb[1]:]
    return re.sub(r'\n{3,}','\n\n',t2).rstrip('\n')+'\n',notes
