# drop.py KIT ROW REASON : takes one row (its table lines, staged text, logs) out of a built kit in $KITS and b/, and writes the reason to LEFT.tsv
import sys,os,glob
K,a,why=sys.argv[1:4]; L=os.environ['L']
for D in (f"{os.environ['KITS']}/{K}",f'{L}/b/{K}'):
    for f in glob.glob(D+'/*.tsv')+glob.glob(D+'/*.txt'):
        if f.endswith('LEFT.tsv'): continue
        t=open(f,encoding='utf-8',newline='').read(); n=''.join(l for l in t.splitlines(True) if a not in l.lower())
        if n!=t: open(f,'w',encoding='utf-8',newline='').write(n); print(D[-20:],os.path.basename(f),t.count('\n')-n.count('\n'))
    for r,d,fs in os.walk(D):
        if '_work' in r: continue
        for x in fs:
            if a in x: os.remove(os.path.join(r,x)); print('removed',x)
    open(D+'/LEFT.tsv','a').write(f'{a}\t-\t-\t-\t{why}\n')
