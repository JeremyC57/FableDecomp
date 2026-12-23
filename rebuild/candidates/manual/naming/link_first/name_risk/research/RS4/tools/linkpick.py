"""linkpick.py: which copy does link.exe take? Links two objects that both define a name, in both orders, and reads the map."""
import os,sys,subprocess,re; S=os.environ['S'];H=S+'/research/RS4/'; O=S+'/lanes/LK2/lp4/obj/'
os.environ.update(WINEPREFIX=S+'/wine/prefix2',WINEARCH='win32',WINEDEBUG='-all',LINK=''); w=lambda p:'Z:'+p.replace('/','\\')
d=H+'work/lk'; os.makedirs(d,exist_ok=True)
for name,a,b in [x.split(',') for x in sys.argv[1:]]:
    for p,q in((a,b),(b,a)):
        m=d+'/x.map'
        if os.path.exists(m): os.unlink(m)
        r=subprocess.run(['nice','wine',S+'/wine/vc71rtm/bin/link.exe','/nologo','/DLL','/NOENTRY','/NODEFAULTLIB','/FORCE:UNRESOLVED','/OPT:NOREF','/MAP:'+w(m),'/OUT:'+w(d+'/x.dll'),w(O+p+'.obj'),w(O+q+'.obj')],capture_output=True,text=True,errors='replace',cwd=d,timeout=200)
        dup=[l for l in (r.stdout+r.stderr).splitlines() if 'LNK2005' in l and name in l]
        got=[l.split()[-1] for l in open(m,errors='replace') if ' '+name+' ' in l] if os.path.exists(m) else 'no map'
        print(name[:60],'order',p,q,'-> taken from',got,'LNK2005' if dup else '')
