PT=__import__('os').environ.get('CPART','06C')
import sys,os,subprocess,shutil,glob
sys.path.insert(0,os.environ['S']+'/keep/ED6'); import fcmp
import re
def nz(F): return eval(re.sub(r'A0x[0-9a-f]{8}','A0x0',repr(F)))
def go(a,V,show):
    r=glob.glob('w/'+PT+'/rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a))[0][6:]; t=open('w/'+PT+'/'+r).read(); open('/tmp/rc2','w').write(a+'\n')
    base=nz(fcmp.f('w/'+PT+'/on/obj/%s.obj'%a))
    for n,f in V:
        x=f(t); assert n=='as is' or x!=t,n
        shutil.rmtree('w/cv',ignore_errors=True); os.makedirs('w/cv/'+os.path.dirname(r)); shutil.copytree('w/'+PT+'/rebuild/include','w/cv/rebuild/include'); open('w/cv/'+r,'w').write(x)
        o=subprocess.run('python3 -B sample.py /tmp/rc2 w/cv w/cv/on',shell=True,capture_output=True,text=True).stdout; p='w/cv/on/obj/%s.obj'%a
        if not os.path.exists(p): print(a,n,'NO OBJECT',o[-200:]); continue
        B=nz(fcmp.f(p)); lf=[l.split()[2] for l in x.splitlines() if l.startswith('// Leaf: ')][0]; own=([k for k in base if base[k][0]==1] or [lf])[0]; assert own in base,own
        ch=[(k[:44],base.get(k,(0,0))[1],B.get(k,(0,0))[1]) for k in sorted(set(base)|set(B)) if k!=own and (k not in B or k not in base or B[k][1:]!=base[k][1:])]; print(a,'|',n,'| own',base[own][1],'without',B.get(own,(0,0))[1],'equal' if B.get(own,(0,0,0))[1:]==base[own][1:] else 'CHANGED','| copies that change',len(ch),ch[:5],flush=True)
exec(open(sys.argv[1]).read())
