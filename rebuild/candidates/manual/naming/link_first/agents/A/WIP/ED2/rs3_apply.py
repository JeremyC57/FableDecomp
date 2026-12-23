"""rs3_apply.py ROW|GROUP... : puts RS3's hunks (diffs/*.diff; the hunk file is remembered) on HEAD's text of the rows; GROUP = 1_HEADER applies the header diff. No fuzz unless FUZZ=1. Prints per row: diff file, OK / REJECT."""
import os,re,sys,glob,subprocess,tempfile
os.chdir(os.environ['W']);D='rebuild/candidates/manual/naming/link_first/name_risk/research/RS3/diffs/';H={}
for f in sorted(glob.glob(D+'*.diff')):
    for x in re.split(r'(?m)^(?=--- a/)',open(f,encoding='utf-8').read()):
        m=re.match(r'--- a/(\S.*?)(?:\t.*)?\n',x)
        if m: a=re.search(r'_([0-9a-f]{8})\.cpp$',m.group(1)); H.setdefault(a.group(1) if a else os.path.basename(f)[:-5],[]).append((os.path.basename(f),m.group(1),x))
if __name__=='__main__':
    T=tempfile.mkdtemp(dir=os.environ['L']);bad=0
    for a in sys.argv[1:]:
        for nm,p,x in H.get(a,[]):
            raw=open(p,'rb').read();crlf=b'\r\n' in raw;open(T+'/c','wb').write(raw.replace(b'\r\n',b'\n'))
            r=subprocess.run(['patch','-s','-F'+os.environ.get('FUZZ','0'),'-o',T+'/r','-r',T+'/rej',T+'/c'],input=x.replace('\r\n','\n').encode(),capture_output=True)
            if r.returncode: bad+=1;print(a,nm,'REJECT',r.stdout.decode()[:120].replace('\n',' '));continue
            o=open(T+'/r','rb').read();open(p,'wb').write(o.replace(b'\n',b'\r\n') if crlf else o);print(a,nm,'OK')
        if a not in H: print(a,'NO DIFF');bad+=1
    subprocess.run(['rm','-rf',T]);print('rejected or missing:',bad)
