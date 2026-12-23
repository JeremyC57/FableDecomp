"""finalcheck.py [--mutate] : every patch in diffs/ applied with patch(1) to a scratch copy of the row, compiled, compared: own function, all other functions, every copy EDITS.tsv says it closes. -> tmp/finalcheck.tsv"""
import sys,os,shutil,subprocess;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
st=collections.defaultdict(list)
for n,a,s in json.load(open(ME+'/tmp/final_state.json')):
    if s=='auto' and os.path.exists(ME+'/tmp/s2/%s.json'%a) and json.load(open(ME+'/tmp/s2/%s.json'%a))['state'].get(n) in('eq','gone'): st[a].append(n)
mut='--mutate' in sys.argv; D=sorted(glob.glob(ME+'/diffs/*.diff')) if 'glob' in globals() else sorted(ME+'/diffs/'+x for x in os.listdir(ME+'/diffs'))
if mut: D=D[::9]
if '--rows' in sys.argv: D=[ME+'/diffs/%s.diff'%x for x in sys.argv[sys.argv.index('--rows')+1:]]
C=collections.Counter(); g=open(ME+'/tmp/finalcheck%s.tsv'%('_mut' if mut else ''),'w')
for d in D:
    a=os.path.basename(d)[:-5]; w=ME+'/tmp/fc.cpp'; shutil.copyfile(ROOT+'/rebuild/src/compiled/'+CAT[a][0],w); os.chmod(w,0o644)
    r=subprocess.run(['patch','-s','-f','--no-backup-if-mismatch',w,d],capture_output=True,text=True); t=open(w,encoding='utf-8',errors='surrogateescape',newline='').read()
    if r.returncode: res='PATCH FAILS'
    else:
        base=funcs(opath(a)); o=own(a,base)
        if mut:   # deliberate mistake: the patched copy is compared with a base whose own function calls something else
            c=[q for y in base[o].rel for q in re.findall(r'^\?(\w+)@',y[2]) if re.search(r'\b%s\b'%q,'\n'.join(l for l in lines(t) if not l.strip().startswith('//')))] if o else []
            if not c: C['no named callee, skipped']+=1; continue
            t='#define '+c[0]+' Wrong_name_C6\n'+t
        x=evaluate(a,t,base,o,COP[a])
        res='compile' if x.err else 'ok' if x.ok and all(x.state.get(n) in('eq','gone') for n in st[a] if n in x.state and not any(q for q in [])) else 'BAD own=%s changed=%s added=%s left=%s'%(x.own,x.changed[:2],x.added[:2],[n for n in st[a] if x.state.get(n) not in('eq','gone')][:2])
    C[res.split(' ')[0]]+=1; g.write(a+'\t'+res+'\n')
print(C)
