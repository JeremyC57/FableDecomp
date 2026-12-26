"""flagline.py KIT TREE: rows of pm/pt_KIT.lst in TREE (the kit's code applied, ktree.sh) whose `// Flags:` line differs from their catalog flags, the kit's flag rows of k/KIT.spec.tsv included. The builder refuses such a row. Expected 0. Run before every build."""
import glob,os,re,sys
L=os.environ['L']; K,T=sys.argv[1:]; t=open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); sp={}; D={'/O2','/Oy','/W3'}; n=0
for l in open(L+'/k/%s.spec.tsv'%K):
    if '=flags' in l: q=l.rstrip('\n').split('\t'); sp[q[0]]=q[-1]
for r in open(L+'/pm/pt_%s.lst'%K).read().split():
    f=glob.glob(T+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r)); m=re.search(r'(?m)^// Flags:[ \t]*(.*)',open(f[0],encoding='latin-1').read()) if f else None
    i=t.find("Address = '%s'"%r); b=t[i:t.index('\n    }',i)] if i>0 else ''; c=re.search(r"CompilerFlags = '([^']*)'",b); c=sp.get(r,c[1] if c else '')
    if m and set(m[1].split())-D!=set(c.split())-D: n+=1; print(r,'line:',m[1].strip(),'| catalog:',c)
print(K,'flag lines that differ',n)
