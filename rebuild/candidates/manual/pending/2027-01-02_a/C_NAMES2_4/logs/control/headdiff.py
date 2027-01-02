"""headdiff.py KITDIR REV : the files of the kit and every line of the tables (rebuild/oracles, rebuild/manifest, catalog entries) that begins with a row's address or holds a name of the kit's rows, at the head the
kit was built on against REV"""
import sys,subprocess,re
kd,rev=sys.argv[1].rstrip('/')+'/',sys.argv[2]; git=lambda *a: subprocess.run(['git',*a],capture_output=True,text=True,errors='replace').stdout
old=git('rev-parse','--short=10','HEAD').strip(); new=git('rev-parse','--short=10',rev).strip(); rows=open(kd+'rows.txt').read().split(); files=[l.split('\t')[0] for l in open(kd+'FILES.tsv').read().split('\n')[1:] if l]
ch=set(git('diff','--name-only',old,new).split('\n')); bad=[f for f in files if f in ch]; print('kit built at',old,'| compared with',new,'| changed files between them',len(ch)-1); print('files of the kit',len(files),'| changed',len(bad),*bad)
ns={l.split('\t')[1] for l in open(kd+'SELF_SYMBOLS.tsv').read().split('\n')[1:] if '\t' in l}; n=m=0
for f in sorted(x for x in ch if x.startswith(('rebuild/oracles/','rebuild/manifest/')) or x=='rebuild/build_candidates.ps1'):
    def pick(rv):
        t=git('show',rv+':'+f)
        if f.endswith('.ps1'): return [t[t.index("Address = '%s'"%a):].split('}')[0] for a in rows if "Address = '%s'"%a in t]
        return [l for l in t.split('\n') if set(l.lower().split('\t'))&set(rows) or any(x in l for x in ns)]
    a,b=pick(old),pick(new); n+=len(a); d=set(a)^set(b); m+=len(d); print(f,'| lines of the rows',len(a),'| changed',len(d)); [print('  ',x[:200]) for x in sorted(d)]
h=[f for f in ch if f.startswith('rebuild/include/')]; print('headers changed',len(h),*h); print('RESULT: %d files and %d table lines of the kit differ'%(len(bad),m))
