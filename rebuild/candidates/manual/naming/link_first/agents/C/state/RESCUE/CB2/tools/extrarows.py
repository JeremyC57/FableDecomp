"""extrarows.py KIT : rows of the kit's rows.txt that are not in r/KIT/in.txt (landed thin rows whose included file the kit changes) get a paragraph in front of '**Tests.**' in the README, unless it names them already."""
import sys,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; X=S+'codex_review/kits/%s/'%K; R=S+'lanes/CB2/r/%s/'%K
a=set(open(X+'rows.txt').read().split()); b=set(open(R+'in.txt').read().split()); e=sorted(a-b); u=lambda x:'0x'+x.upper(); t=open(X+'README.md').read()
if not e: print('extrarows none'); sys.exit()
if all(u(x) in t for x in e): print('extrarows named already',len(e)); sys.exit()
P=[]
for x in e:
    s=open(glob.glob(S+'wt_cb2_g/rebuild/src/compiled/%s/%s/*_%s.cpp'%(x[:2],x[2:4],x))[0],encoding='latin-1').read(); m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',s); assert m and m[1] in b,(x,m and m[1])
    P.append(m[1])
W={1:'One landed row runs',2:'Two landed rows run',3:'Three landed rows run',4:'Four landed rows run',5:'Five landed rows run',6:'Six landed rows run'}; n=len(e); l=lambda v:', '.join(v[:-1])+' and '+v[-1] if len(v)>1 else v[0]
p='**%s with the kit.** %s %s of files that the kit changes (%s). %s, and %s Fable.exe\'s bytes. So the checks below count %d rows, not %d.\n\n'%(W.get(n,'%d landed rows run'%n),l([u(x) for x in e]),'is a thin row' if n==1 else 'are thin rows',', '.join(u(x) for x in P),'Its own text stays as it is' if n==1 else 'Their own texts stay as they are','its function keeps' if n==1 else 'their functions keep',len(a),len(b))
if n==1: p=p.replace('a thin row of files that the kit changes','a thin row of a file that the kit changes')
k='**Tests.**'; assert t.count(k)==1; open(X+'README.md','w').write(t.replace(k,p+k)); print('extrarows',n,'named')
