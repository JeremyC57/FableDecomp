"""flagline.py KIT.. : after CB1's check of the same name. The `// Flags:` line of every row text of the kit (r/KIT/e, in.txt) against the flags the catalog line gives it (wt_cb2_g, with extra/KIT/CATALOG_EDITS.tsv). Expected 0."""
import os,re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; t=open(S+'wt_cb2_g/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); D={'/O2','/Oy','/W3'}
C={}
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",t,re.S):
    c=re.search(r"CompilerFlags = '([^']*)'",m[2]); C[m[1]]=c[1] if c else ''
bad=0
for K in sys.argv[1:]:
    E={}; p=L+'extra/%s/CATALOG_EDITS.tsv'%K
    if os.path.exists(p):
        for l in open(p):
            q=l.rstrip('\n').split('\t')
            if len(q)>3 and 'CompilerFlags' in q[1]: E[q[0]]=q[3]
    n=k=0
    for r in dict.fromkeys(open(L+'r/%s/in.txt'%K).read().split()):
        f=L+'r/%s/e/%s.cpp'%(K,r)
        if not os.path.exists(f): print(K,r,'no text'); continue
        m=re.search(r'(?m)^// Flags:[ \t]*(.*)',open(f,encoding='latin-1').read()); k+=bool(m)
        c=E.get(r,C.get(r,''))
        st=lambda x:' '.join(y for y in x.split() if y not in ('/O2','/Oy','/W3','none','(none)'))   # respell_batch.py _flagstrip: words behind 'none' count too (00a44740, 2026-12-27)
        if m and st(m[1])!=st(c): n+=1; print(K,r,'line:',m[1].strip()[:100],'| catalog:',c)
    print(K,'rows with a flag line',k,'flag rows edited',len(E),'differ',n); bad+=n
sys.exit(1 if bad else 0)
