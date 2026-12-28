t=open('mkauto.py').read()
a="    Q.tsv(ORD+'AUTO.tsv',A)";assert t.count(a)==1
t=t.replace(a,"""    # headers: an edit that only offers a declaration behind a new switch is not needed when every row of that address is proved without it
    ST=collections.defaultdict(list)
    for q in L[1:]:
        if '/src/' in q[0]:ST[q[1]].append(q[4]=='done')
    OPT=re.compile(r'shared class does not declare it yet|not needed when|no edit gives the text|opt-in|default-off|new switch|no text change|nothing to change|NEW FILE',re.I)
    RT={}
    for f in H:
        if '/src/' in f:RT[f]=current(f)[0]
    for f in sorted(H):
        if '/src/' in f or '/tests/' in f:continue
        x=ready(f);hn=f.split('include/')[-1];rd_=None;ok=[];nl=0
        for l in H[f]:
            if l[1] in('applied','fault'):continue
            v=ST.get(l[0]);W=None
            if re.search(r'no text change|nothing to change',l[2]):W='the edit says itself that no text changes'
            elif OPT.search(l[2]) and (v is None or all(v)):
                own_=SXF.get(l[0]);W='not needed: '+('all %d edits of this address in sources are proved by compile without it'%len(v) if v else 'no source has an open edit of this address')
            if W and (x is not None or 'NEW FILE' in l[2] or 'no edit gives' in l[2]):ok.append(l);L.append((f,l[0],l[1],md(l[2]),'done',W))
            else:nl+=1
        if ok:A.append((f,'as in ready/',','.join(dict.fromkeys(l[0] for l in ok)),nl,'only declarations that no row needs',md(x) if x is not None else '-'));n['headers']+=1
"""+a)
open('mkauto.py','w').write(t)
import ast;ast.parse(t)
