"""specgap.py KIT: before the build: catalog Module, oracle name and manifest name of every kit row beside its own symbol, where the class or the method of the symbol is not in them; a row with a spec line is left out"""
import os,re,sys
L=os.environ['L']; R=os.environ['S']+'/wt_coord/'; K=sys.argv[1]
ps=open(R+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); cat={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in k: cat[k['Address'].lower()]=k.get('Module')
auto={}; 
for l in open(R+'rebuild/oracles/auto-re-candidates.tsv',errors='replace'):
    q=l.split('\t'); auto[q[0]]=q[1] if len(q)>1 else ''
man={}
for l in open(R+'rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); man[q[0]]=(q[1],q[2]) if len(q)>2 else ()
sp={l.split('\t')[0] for l in open(L+'/k/%s.spec.tsv'%K)}
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or q[0]!=q[3] or q[0] in sp: continue
    s=q[2]; m=re.match(r'\?\?([01]|_G)(\?\$\w+@.*|\w+@.*)',s) or re.match(r'\?(\w+)@(.*)',s) or re.match(r'\?\?(.)(.*)',s)
    if s.startswith('??$'): fn=re.match(r'\?\?\$(\w+)',s)[1]; cl=''
    else:
        cl=re.match(r'\??\$?(\w+)',m[2]); cl=cl[1] if cl else ''; fn={'0':cl,'1':'~'+cl,'_G':'scalar','4':'operator='}.get(m[1],m[1])
    c=cat.get(q[0]); a=auto.get(q[0]); f=man.get(q[0]); bad=[x for x,v in(('Module',c),('auto',a),('manifest',f)) if v and cl and cl not in str(v)]+[x for x,v in(('autofn',a),('manfn',f and f[0])) if v and fn!='scalar' and fn not in str(v)]
    if bad: print(q[0],'|',cl,'|',fn,'| Module',c,'| auto',a,'| manifest',f,'|',' '.join(bad))
