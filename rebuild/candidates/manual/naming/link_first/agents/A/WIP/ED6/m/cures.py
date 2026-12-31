import sys,os,subprocess,shutil,glob
sys.path.insert(0,os.environ['S']+'/keep/ED6'); import fcmp
def go(a,V,show):
    r=glob.glob('w/06C/rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a))[0][6:]; t=open('w/06C/'+r).read(); open('/tmp/rc1','w').write(a+'\n')
    base=fcmp.f('w/06C/on/obj/%s.obj'%a)
    for n,f in V:
        x=f(t); assert n=='as is' or x!=t,n
        shutil.rmtree('w/cu',ignore_errors=True); os.makedirs('w/cu/'+os.path.dirname(r)); shutil.copytree('w/06C/rebuild/include','w/cu/rebuild/include'); open('w/cu/'+r,'w').write(x)
        o=subprocess.run('python3 -B sample.py /tmp/rc1 w/cu w/cu/on',shell=True,capture_output=True,text=True).stdout; p='w/cu/on/obj/%s.obj'%a
        if not os.path.exists(p): print(a,n,'NO OBJECT',o[-200:]); continue
        B=fcmp.f(p); own=[k for k in base if base[k][0]==1][0]
        print(a,'|',n,'| own',B.get(own,(0,0))[1],'equal' if B.get(own,(0,0,0))[1:]==base[own][1:] else 'CHANGED','|',{k[:26]:v[1] for k,v in B.items() if k.startswith(show)})
exec(open(sys.argv[1]).read())
