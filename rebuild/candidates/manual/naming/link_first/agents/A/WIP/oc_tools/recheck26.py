import re,sys
S=sys.argv[1]; W=sys.argv[2:]
def types(p):
    d={}; c=None
    for l in open(p,errors='replace'):
        if l.startswith('== '): c=l.split()[1]; d.setdefault(c,[])
        elif c: d[c].append(l.rstrip())
    return d
T={'r':types(S+'/tpi_r.txt'),'f':types(S+'/tpi_f.txt')}
O={}
for n in ('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%n,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: O.setdefault(n,[]).append((q[0].split('\\')[-1],q[5],q[6]))
for w in W:
    a,s=w.split('=',1); m=re.match(r'\?\?1(.+?)@@|\?\w+@(.+?)@@',s); parts=(m[1] or m[2]).split('@'); cls='::'.join(reversed(parts)); f=('~'+parts[0]) if s.startswith('??1') else s[1:].split('@')[0]
    g=[]
    for k in 'rf':
        L=[x.strip() for x in T[k].get(cls,[]) if re.search(r'(^|\W)'+re.escape(f)+r'\s',x)]
        g.append(k+':'+('COMPGEN' if L and all('COMPGEN' in x for x in L) else 'user' if L else '?'))
    e=[]
    for n in ('egor','fablewin'):
        mine={o for o,p,_ in O[n] if p==cls+'::'+f}; oth={}
        for o,p,_ in O[n]:
            if p.startswith(cls+'::') and p!=cls+'::'+f: oth[o]=oth.get(o,0)+1
        e.append('%s mine %s, class %s'%(n,sorted(mine),sorted(oth.items(),key=lambda x:-x[1])[:3]))
    print(a,cls+'::'+f,*g,*e,sep=' | ')
