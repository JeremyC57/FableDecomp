# homes_line.py KIT.. : rows whose own symbol goes strong -> pick-any (hh/ HEAD object v no/ kit object), written one by one into the README as a "Homes:" line
import sys,json,subprocess,re
B='LANEROOT/p9_b7/'; P=json.load(open(B+'ktm/out/_work/head_pairs.json')); P=P.get('pairs',P)
def sel(o,s):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout.split('Symbol {')[1:]
    n=[re.search(r'Section: .*\((-?\d+)\)',b)[1] for b in t if '    Name: %s\n'%s in b]; n=[x for x in n if x!='0']
    if not n: return None
    x=[re.search(r'Selection: (\w+)',b) for b in t if 'StorageClass: Static' in b and re.search(r'Section: .*\(%s\)\n'%n[0],b)]; x=[y[1] for y in x if y]; return x[0] if x else '?'
for k in sys.argv[1:]:
    K=B+k+'/'; H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]; new={h[0]:h[2] for h in H if h[0]==h[3]}; old={h[0]:h[1] for h in H if h[0]==h[3]}; F=[]; N=[]
    for a in open(K+'A.txt').read().split():
        o=old.get(a) or P.get(a+'#self'); s=new.get(a) or o; x,y=sel(K+'hh/%s.obj'%a,o),sel(K+'no/%s.obj'%a,s)
        if x is None or y is None: N.append((a,x,y))
        elif x!='Any' and y=='Any': F.append(a)
        elif x!=y: N.append((a,x,y))
    line='Homes: '+', '.join('0x'+a.upper() for a in F)+' (%d).'%len(F); p=K+'README.md'; t=open(p).read(); t=re.sub(r' ?Homes: 0x[^\n]*?\(\d+\)\.','',t)
    m=re.search(r'\*\*Home changes, strong -> pick-any[^\n]*',t)
    if F and not m: print(k,'NO PARAGRAPH',line); continue
    if F: x=m[0]; x=x.replace(' __OUTSIDE__',' '+line+' __OUTSIDE__') if ' __OUTSIDE__' in x else x+' '+line; t=t.replace(m[0],x); open(p,'w').write(t)
    print(k,line,'OTHER',N)
