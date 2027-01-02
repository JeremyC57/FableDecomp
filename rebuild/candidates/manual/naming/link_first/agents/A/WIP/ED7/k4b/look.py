import os,sys,subprocess; C=os.path.dirname(os.path.abspath(__file__)); os.environ['K']=C; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs; import copies7 as Z7
E={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: E.setdefault(q[1],q[0])
def cc(t,n,fl=()):
    open(C+'/t/%s.cpp'%n,'w').write(t); o=C+'/t/%s.obj'%n; os.path.exists(o) and os.remove(o); r=subprocess.run(['bash',C+'/cc.sh',C+'/t/%s.cpp'%n,o],capture_output=True,text=True); 
    if not os.path.exists(o): print(n,'NO OBJECT',r.stdout[-400:]); return {}
    return funcs(o)
def show(n,F):
    print('==',n,len(F))
    for s,v in F.items(): a=E.get(s); print(' ',v[0],len(v[1]),a,(Z7.eq(v[1],v[2],int(a,16)) or 'EQ') if a else 'no row',s[:110])
if __name__=='__main__':
    import glob
    from sw import ALL
    from pdbtext import HEAD,body
    i=HEAD.index('#define'); t=HEAD[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in ALL)+HEAD[i:]+body(bi=1,ti=1,cm=1,bl=1,rh=2)
    show('b2d330',cc(t,'n330')); show('b2d330 private',cc('#define FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE\n'+t,'n330p'))
    for a in ('0041c090','009ff8d0'):
        t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); show(a,cc(t,'n'+a)); show(a+' private',cc('#define FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE\n'+t,'n'+a+'p'))
