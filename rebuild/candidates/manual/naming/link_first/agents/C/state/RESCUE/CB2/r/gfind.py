# gfind.py KIT : for each slot-0 home with a stand-in name (slot0_rows.txt) the rows of the kit whose trial object has a ??_G equal to Fable.exe there -> r/KIT/gthin.tsv (row, parent, leaf, parents all)
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; R=L+'/r/'+K+'/'
T={}
for l in open(R+'slot0.log'):
    m=re.search(r'(\w{8})\.obj \?\?_7(\S+?)@@6B@ retail (\w{8}) slots (\d+) (\w+)',l)
    if m: T.setdefault(m[3],[]).append((m[1],m[2],m[5]))
o=subprocess.run(['bash',L+'/tools/slot0.sh',K],capture_output=True,text=True).stdout.split('\n'); out=open(R+'gthin.tsv','w'); a=None
ks=set(open(R+'in.txt').read().split())
for l in o:
    m=re.match(r'([0-9a-f]{8}) ',l)
    if m: a=m[1]; continue
    m=re.match(r'\s+([0-9a-f]{8}) \?\?_7(\S+?)@@6B@',l)
    if not m: continue
    c=m[2]; ok=[]; bad=[]
    for r,cl,st in T.get(m[1],[]):
        x=subprocess.run(['python3',L+'/tools/eqretail.py',R+'e/%s.obj'%r,a,r'^\?\?_G'+re.escape(c)+'@@'],capture_output=True,text=True).stdout
        (ok if re.search(r'^\?\?_G\S+ \d+ EQ',x,re.M) else bad).append(r)
    print(a,c,'ok',ok,'bad',bad); out.write('\t'.join((a,ok[0] if ok else '-','??_G%s@@UAEPAXI@Z'%c,' '.join(ok),' '.join(bad)))+'\n')
