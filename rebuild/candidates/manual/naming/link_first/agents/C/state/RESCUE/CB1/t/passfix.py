"""passfix.py FOLDER... [write]: tests of a trial folder must print the PassPattern of the catalog (cwd a tree on the head)"""
import os,re,sys
L=os.environ['L']; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); w='write' in sys.argv
for d in [x for x in sys.argv[1:] if x!='write']:
    D=L+'/v12/%s/test/'%d; n=0
    for f in sorted(os.listdir(D)) if os.path.isdir(D) else []:
        a=f[:8]
        if "Address = '%s'"%a not in ps: print(d,a,'no row'); continue
        i=ps.index("Address = '%s'"%a); b=ps[i:ps.index('\n    }',i)]; m=re.search(r"\bPassPattern = '([^']*)'",b); t=open(D+f,newline='').read()
        if m and m[1] not in t:
            q=re.findall(r'"([^"\\]*PASS)\\n"',t); n+=1
            if len(set(q))==1 and w: open(D+f,'w',newline='').write(t.replace('"%s\\n"'%q[0],'"%s\\n"'%m[1]))
            print(d,a,m[1],q, 'fixed' if w and len(set(q))==1 else '')
    print(d,'differ',n)
