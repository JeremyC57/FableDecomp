"""lostlines.py KIT.. : lines of the head's shared headers that a kit's draft headers (r/KIT/inc) no longer have, with the last commit of that header: a landing after the draft would be taken back"""
import subprocess,sys,os,difflib
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; G=['git','-C',S+'wt_cb2_g']
for k in sys.argv[1:]:
    b=L+'r/%s/inc/'%k; tot=0
    for d,_,fs in os.walk(b):
        for f in sorted(fs):
            p=os.path.relpath(d+'/'+f,b); r=subprocess.run(G+['show','origin/FullDecomp-C:rebuild/include/'+p],capture_output=True)
            if r.returncode: continue
            a=r.stdout.decode('utf-8','replace').splitlines(); n=open(d+'/'+f,encoding='utf-8',errors='replace').read().splitlines()
            x=[l for l in difflib.unified_diff(a,n,lineterm='',n=0) if l[:1]=='-' and l[:3]!='---' and l[1:].strip()]
            if x:
                tot+=len(x); c=subprocess.run(G+['log','-1','--format=%h %cd %s','--date=format:%d %H:%M','origin/FullDecomp-C','--','rebuild/include/'+p],capture_output=True,text=True).stdout.strip()[:90]
                print(k,p,len(x),'lines gone; draft',subprocess.run(['date','-r',d+'/'+f,'+%d %H:%M'],capture_output=True,text=True).stdout.strip(),'| head',c)
    print(k,'lines gone',tot)
