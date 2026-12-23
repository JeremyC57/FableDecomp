"""edit.py [ROW...] : RS4's change (snapshot 83b8c40e2a -> proven/<row>.cpp) put on HEAD's text of each row with patch, no fuzz; line ends kept."""
import os,sys,glob,subprocess,tempfile
W=os.environ['W'];S=os.environ['S'];os.chdir(W);H=os.path.dirname(os.path.abspath(__file__));bad=0
T=tempfile.mkdtemp(dir=os.environ['L'])
R=sys.argv[1:] or open(H+'/rows.txt').read().split()
for a in R:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1,(a,f); f=f[0]
    old=subprocess.run(['git','show','83b8c40e2a:'+f],capture_output=True).stdout.replace(b'\r\n',b'\n')
    raw=open(f,'rb').read(); crlf=b'\r\n' in raw; now=raw.replace(b'\r\n',b'\n')
    new=open(S+'/research/RS4/proven/%s.cpp'%a,'rb').read().replace(b'\r\n',b'\n')
    if now==old: out=new
    else:
        for n,d in (('o',old),('p',new),('c',now)): open(T+'/'+n,'wb').write(d)
        d=subprocess.run(['diff','-u',T+'/o',T+'/p'],capture_output=True).stdout
        r=subprocess.run(['patch','-F0','-s','-o',T+'/r',T+'/c'],input=d,capture_output=True)
        if r.returncode: print(a,'REJECT',r.stdout.decode()[:200]); bad+=1; continue
        out=open(T+'/r','rb').read(); print(a,'changed since the snapshot, applied')
    open(f,'wb').write(out.replace(b'\n',b'\r\n') if crlf else out)
print('edited',len(R)-bad,'rejected',bad)
