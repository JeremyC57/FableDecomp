# gcopy.py KIT : for each class table a trial object writes, its own ??_G / ??1 copy against slot 0 of the table in Fable.exe -> rows whose copy differs
import sys,re,subprocess,os,struct,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; R=L+'/r/'+K+'/'
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def dw(v):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+max(vs,rs): return struct.unpack_from('<I',x,rp+r-va)[0]
seen=0; bad=[]
for a in open(R+'in.txt').read().split():
    f=R+'vt6/now_%s.txt'%a
    if not os.path.exists(f): continue
    for m in re.finditer(r'\.obj \?\?_7(\S+?)@@6B@ retail (\w{8})',open(f).read()):
        c,t=m[1],int(m[2],16); s0=dw(t); y=subprocess.run(['python3',L+'/tools/eqretail.py',R+'e/%s.obj'%a,'%08x'%s0,r'^\?\?_G'+re.escape(c)+'@@'],capture_output=True,text=True).stdout
        q=re.search(r'^(\?\?_G\S+) (\d+) (\w+)',y,re.M); seen+=1
        if q and q[3]!='EQ': bad.append((a,c,'%08x'%s0,q[2]))
print(K,'tables written',seen,'copies that differ',len(bad)); [print('  ',*b) for b in bad]
