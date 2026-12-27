# list.py REGEX: catalog rows whose class or file name fits, with their symbol
import os,re,sys
R=os.environ['S']+'/wt_coord/rebuild/'; t=open(R+'build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); S={}
for l in open(R+'oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.split('\t'); S[q[0].lower().replace('0x','')]=q[1]
for m in re.finditer(r"Address = '([0-9a-f]{8})'\n\s*Module = '([^']*)'\n\s*Source = '([^']*)'",t):
    if m[1]<'01200000' and re.search(sys.argv[1],m[2]+' '+m[3]): 
        s=open(R+'src/compiled/'+m[3],encoding='latin-1').read(); g=re.search(r'// Leaf: (\S+)',s); inc=re.search(r'compiled/\S+_([0-9a-f]{8})\.cpp',s); print(m[1],m[3][6:-13],'|',S.get(m[1]) or (g[1]+' (leaf)' if g else '-'),'|', 'thin '+inc[1] if inc else '')
