def sub(f,*prs):
    t=open(f).read()
    for a,b in prs:
        assert t.count(a)==1,(f,a[:60],t.count(a));t=t.replace(a,b)
    open(f,'w').write(t)
sub('gen8.py',("lambda m:re.sub(r'\\b%s\\b'%re.escape(s[0]),q[0],m[0])","lambda m:re.sub((r'(?<![\"\\w])%s(?![\"\\w])' if len(s[0])>2 else r'(?<![\"\\w/])%s(?![\"\\w])(?=[^/]*(?://|$))')%re.escape(s[0]),q[0],m[0])"))
sub('gen7.py',("            s=scope(toks(sn));o=owner(R_)\n","""            s=scope(toks(sn));o=owner(R_)
            if not s and o:
                m=re.match(r'\\?(\\?[0-9A-Z_]|\\w+@)\\?\\$(\\w+)@',sn)
                if m and m[2] not in KW and o[0] in('vector','_Vector_base','list','_List_base','CVectorMap','CCountedPointer','CIVCountedPointer'):s=(m[1].rstrip('@'),['<'+m[2]])
"""),
("        for S,ms in G.items():\n            tys={o[1] for _,o,_,_ in ms}\n","""        for S,ms in G.items():
            TP=S[0]=='<';S=S.lstrip('<')
            if os.path.exists(INC+'engine/%s.h'%S):n['a class of the engine']+=1;continue
            tys={o[1] for _,o,_,_ in ms}
            if TP:tys={re.sub(r'<.*','',o[1]) for _,o,_,_ in ms}
"""),
("                if S==ty.split('::')[-1].split('<')[0]:","                if TP:t=re.sub(r'\\b%s(?=\\s*<)'%S,ty,t0[:i]+t0[j:])\n                elif S==ty.split('::')[-1].split('<')[0]:"),
("                L=t.split('\\n');k=next(","                t=addfwd(t,fwd([_u.get(R_,'') for _,_,R_,_ in ms],t))\n                L=t.split('\\n');k=next("))
