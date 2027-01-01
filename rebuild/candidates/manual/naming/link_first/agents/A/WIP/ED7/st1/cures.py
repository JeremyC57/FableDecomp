import sys,os,glob; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
G='??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z'; X='??1?$list@JV?$allocator@J@std@@@std@@QAE@XZ'; K=os.environ['L']+'/kit_C_STRONG_1'
T[G]={'0053e880'}; T[X]=set()   # ~list<long> has no address of its own: Fable.exe expands it, 0042ab73 is ~_List_base<long>
print('spelling\town function\tthe copy ??_G list<long>\tother functions with an address that differ')
base=None
for p in sorted(glob.glob(K+'/v4e0/*.obj'),key=lambda p:(not p.endswith('/head.obj'),p)):
    o=Ob(p); r=compare(o,'??1CMenuEntry@NUISystem@@UAE@XZ','0053e4e0')[0]
    g=('equal' if compare(o,G,'0053e880')[0]=='equal' else compare(o,G,'0053e880')[0]+', calls '+', '.join(x[1][0] for x in o.code(G)[1])) if G in o.fn else 'not there'
    bad=sorted('%s @%s'%(f,h) for f in o.fn for h in T.get(f,()) if f!=G and h!='0053e4e0' and compare(o,f,h)[0]!='equal')
    if base is None: base=set(bad)
    print(os.path.basename(p)[:-4],r,g,' ; '.join(('' if b in base else 'NEW ')+b for b in bad)+('' if base<=set(bad) else '  [cured: %s]'%' ; '.join(sorted(base-set(bad)))),sep='\t')
