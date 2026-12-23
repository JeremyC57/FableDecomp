# hdrapply.py KIT.. : does each kit's headers.patch apply to origin/FullDecomp? (dry run on exported headers in a fresh temporary folder)
import sys,os,re,subprocess,tempfile
B='LANEROOT/p9_b7/'; W=os.environ['W']; T='SCRATCH'
for k in sys.argv[1:]:
    p=B+k+'/headers.patch'
    if not os.path.exists(p) or not os.path.getsize(p): print(k,'no header'); continue
    D=tempfile.mkdtemp(prefix='hp_',dir=T); F=re.findall(r'(?m)^\+\+\+ b/(\S+)',open(p,encoding='utf-8',errors='replace').read())
    for f in F:
        r=subprocess.run(['git','-C',W,'show','origin/FullDecomp:'+f],capture_output=True)
        if r.returncode==0: os.makedirs(os.path.dirname(D+'/'+f),exist_ok=True); open(D+'/'+f,'wb').write(r.stdout)
    r=subprocess.run(['patch','-p1','--dry-run','-d',D,'-i',p],capture_output=True,text=True)
    print(k,len(F),'ok' if r.returncode==0 else 'FAILS',' '.join(l for l in r.stdout.split('\n') if l and not l.startswith('checking')))
