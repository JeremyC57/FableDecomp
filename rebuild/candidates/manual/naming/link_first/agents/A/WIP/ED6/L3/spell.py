"""spell.py : every spelling the tables have for the 12 addresses, with the rows whose lp5 object refers to it, and whether the row is in LEFT3's list"""
import os,collections
S=os.environ['S']; O=S+'/wt_ed2/rebuild/oracles/'; A='0040f020 004292c0 00429cfb 00450e3a 0045efe5 00477428 004774d6 00514160 0051c110 0059299d 005baf28 00c3d090'.split()
E=collections.defaultdict(dict)
for f in('self_symbols.tsv','reloc_bindings.tsv'):
    for l in open(O+f,encoding='utf-8',errors='replace'):
        c=l.rstrip('\n').split('\t')
        if f[0]=='s' and c[0] in A: E[c[0]][c[1]]='SELF'
        elif f[0]=='r' and len(c)>1 and c[1] in A: E[c[1]].setdefault(c[0],'bind '+(c[2] if len(c)>2 else ''))
T=set(open(S+'/lanes/ED2/n1/w/l3rows').read().split()); H=collections.defaultdict(list); N={n.encode() for a in A for n in E[a]}
src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
for d,_,fs in os.walk(S+'/lanes/LK2/lp5/obj'):
    for f in fs:
        if not f.endswith('.obj'): continue
        b=open(os.path.join(d,f),'rb').read(); m=[n for n in N if n+b'\0' in b]
        if m:
            F=funcs(os.path.join(d,f))
            for n in m:
                n=n.decode()
                if any(r==n for v in F.values() for _,r in v[2]) or n in F: H[n].append(f[-12:-4])
for a in A:
    for n,w in E[a].items():
        print(a,w,n[:170]); 
        if w!='SELF' : print('      ',len(H[n]),'not in list:',' '.join(x for x in H[n] if x not in T)[:300],'| in list:',' '.join(x for x in H[n] if x in T))
