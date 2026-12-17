import re, sys, glob
# usage: xform.py RECS(addr\ttarget) ; run at worktree root; rewrites each GetDef_<addr> row onto the member template GetDef<T>
recs=[l.split('\t') for l in open(sys.argv[1]).read().split('\n') if l.strip()]
bad=0
for a, tgt in recs:
    m=re.match(r'^\?\?\$GetDef@V((?:\w+@)+)@@CDefinitionManager@@QBE_N', tgt); assert m, tgt
    parts=m.group(1).rstrip('@').split('@'); name=parts[0]; ns=parts[1:][::-1]
    TT='::'.join(ns+[name])
    fwd=('namespace %s { class %s; }' % (ns[0], name)) if len(ns)==1 else 'class %s;' % name
    assert len(ns)<=1, tgt
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(f)==1, a; f=f[0]
    t=open(f).read(); o=t
    dre=re.compile(r'^(\s*)bool GetDef_%s\((.*), CDefPointer<const CDefClassBase>& out\);'%a, re.M)
    md=dre.search(t); assert md, ('decl',a)
    params=md.group(2)
    t=dre.sub(lambda mm: '%stemplate <class T> bool GetDef(%s, CDefPointer<const T>* out) const;'%(mm.group(1), params), t, count=1)
    fre=re.compile(r'^bool CDefinitionManager::GetDef_%s\(%s, CDefPointer<const CDefClassBase>& out\)\n'%(a, re.escape(params)), re.M)
    mf=fre.search(t); assert mf, ('def',a)
    t=t[:mf.start()]+'template <class T> bool CDefinitionManager::GetDef(%s, CDefPointer<const T>* out) const\n'%params+t[mf.end():]
    i=t.index('template <class T> bool CDefinitionManager::GetDef(')
    if not t.endswith('\n'): t+='\n'
    i=t.index('template <class T> bool CDefinitionManager::GetDef(')
    j=t.index('\n}\n', i)+3
    body=t[i:j]; assert body.count('        out = def;')==1, ('body',a)
    body=body.replace('        out = def;','        *out = def;')
    types=', '.join(re.sub(r'\s*\b\w+$','',p.strip()) for p in params.split(','))
    inst='template bool CDefinitionManager::GetDef<%s>(%s, CDefPointer<const %s>*) const;\n' % (TT, types, TT)
    t=t[:i]+body+inst+t[j:]
    if name!='CDefClassBase':
        # converting counted assignment for CDefPointer<const T> = CDefPointer<const CDefClassBase>: the same body as the copy assignment
        ore=re.compile(r'^(    (?:FABLE_FORCEINLINE )?)CDefPointer& operator=\(const CDefPointer& other\)([^\n]*)\n(    \{\n.*?\n    \}\n)', re.M|re.S)
        mo=ore.search(t); assert mo, ('op',a)
        tmpl='    template <class U> %sCDefPointer& operator=(const CDefPointer<U>& other)   // the converting form (CDefPointer<const T> = CDefPointer<const CDefClassBase>)\n%s' % (mo.group(1).strip()+' ' if mo.group(1).strip() else '', mo.group(3))
        t=t[:mo.end()]+tmpl+t[mo.end():]
        k=t.index('class CDefinitionManager')
        if not re.search(r'\bclass %s;'%name, t): t=t[:k]+fwd+'\n'+t[k:]
    # name note after line 2
    L=t.split('\n',2); t=L[0]+'\n'+L[1]+'\n// Name (P5C_DM_1): the member template CDefinitionManager::GetDef<%s> (Ego_r.pdb / FableWin.pdb), the spelling its callers bind: %s\n'%(TT,tgt)+L[2]
    open(f,'w').write(t)
print('ok', len(recs))
