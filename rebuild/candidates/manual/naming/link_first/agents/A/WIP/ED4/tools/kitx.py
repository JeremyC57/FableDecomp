"""kitx.py MYKIT OTHERDIR : what two kits share: files, rows, one name on two addresses, names the other kit retires that objects of mine use (undefined or emitted), and the other way round for names in its RENAME.tsv"""
import sys,os,glob,re,subprocess
A=os.environ['KITS']+'/'+sys.argv[1]; B=sys.argv[2]; rd=lambda p:[l.rstrip('\r\n').split('\t') for l in open(p,errors='replace')] if os.path.exists(p) else []
fa={x[-1] if len(x)==1 else x[0] for x in rd(A+'/FILES.tsv')}; fb={x[-1] if len(x)==1 else x[0] for x in rd(B+'/FILES.tsv')}
al=lambda R:{c for x in R for c in x if '/' in c}
print('files in both:',sorted(al(rd(A+'/FILES.tsv'))&al(rd(B+'/FILES.tsv'))) or 'none')
ra,rb=(set(open(k+'/rows.txt').read().split()) for k in(A,B)); print('rows in both:',sorted(ra&rb) or 'none')
def selfs(k): return {x[0].lower():x[1] for x in rd(k+'/SELF_SYMBOLS.tsv') if len(x)>1 and re.match(r'[0-9a-f]{8}$',x[0].lower())}
sa,sb=selfs(A),selfs(B); ia={s:a for a,s in sa.items()}; ib={s:a for a,s in sb.items()}
print('one name, two addresses:',[(ia[s],ib[s],s[:90]) for s in set(ia)&set(ib) if ia[s]!=ib[s]] or 'none')
head={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')}
old=lambda s:{head[a]:a for a in s if a in head and head[a]!=s[a]}
O=old(sb); M=old(sa); n=0
print('names the other kit retires:',len(O),' mine:',len(M))
W=[d for d in (A+'/_work/obj',os.environ['L']+'/work_%s/obj'%sys.argv[1]) if os.path.isdir(d)][0]
for f in sorted(glob.glob(W+'/*.new.obj')):
    t=subprocess.run(['llvm-objdump','-t',f],capture_output=True,text=True,errors='replace').stdout; names={l.split()[-1] for l in t.split('\n') if l.strip()}
    for s in names&set(O): print('  my object',os.path.basename(f)[:8],'uses',s[:110],'= 0x'+O[s],'becomes',sb[O[s]][:90]); n+=1
    for s in names&set(ib):
        if '(sec  0)' not in [l for l in t.split('\n') if l.endswith(' '+s)][0]: print('  my object',os.path.basename(f)[:8],'EMITS a new name of the other kit, home 0x'+ib[s],s[:100]); n+=1
src=''.join(open(f,errors='replace').read() for f in glob.glob(B+'/**/*.cpp',recursive=True)); w=[(s,a) for s,a in M.items() if s in src]
print('my retired names in its texts:',w or 'none'); print('hits in my objects:',n)
