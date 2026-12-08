# cmp.py <obj> <leaf> <dis_all.txt> [maxlines]: diagnostic diff (not a grade) of our leaf vs the retail listing
import sys,subprocess,re,difflib
obj,leaf,dis=sys.argv[1:4]; mx=int(sys.argv[4]) if len(sys.argv)>4 else 80
out=subprocess.run(['objdump','-d','-r','--no-show-raw-insn','-M','intel','--disassemble='+leaf,obj],capture_output=True,text=True).stdout
ours=[];rel={}
lines=out.splitlines()
for l in lines:
    m=re.match(r'\s+([0-9a-f]+): (?i:dir32|disp32|rel32)\s+(\S+)',l)
    if m:
        if ours: ours[-1][1]+=' {'+m.group(2)[:40]+'}'
        continue
    m=re.match(r'\s+([0-9a-f]+):\s+(.*)$',l)
    if m:
        ins=m.group(2).strip(); ours.append([int(m.group(1),16),ins]); continue
def norm(s):
    rel='{' in s
    s=re.sub(r'\{.*\}','',s); s=re.sub(r'<[^>]*>','',s).strip()
    s=s.replace('DWORD PTR','dword ptr').replace('BYTE PTR','byte ptr').replace('WORD PTR','word ptr').replace('ds:','')
    p=s.split(None,1); mn=p[0].lower(); op=re.sub(r'\s+','',p[1]) if len(p)>1 else ''
    if mn.startswith('j') or mn=='call':
        if not op.startswith('dword') and not re.match(r'^e[a-z]{2}$',op): op='T'
    def num(m):
        v=int(m.group(0),16) if m.group(0).startswith('0x') else int(m.group(0))
        return 'N' if v>=0x10000 else str(v)
    op=re.sub(r'0x[0-9a-f]+|\b\d+\b',num,op)
    if rel: op=re.sub(r'(\d+|N)(?!.*(\d+|N))','N',op)
    op=op.replace('+0]',']').replace('4294967295','-1')
    return mn+' '+op
ret=[]
for l in open(dis):
    p=l.rstrip('\n').split(None,2)
    if len(p)>=3: ret.append((int(p[0],16),p[2]))
a=[norm(x[1]) for x in ret]; b=[norm(x[1]) for x in ours]
sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
n=0; hunks=0
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal': continue
    hunks+=1
    if n<mx:
        print('@@',tag)
        for i in range(i1,i2): print('  R %08x %s'%(ret[i][0],ret[i][1][:70])); n+=1
        for j in range(j1,j2): print('  O %8x %s'%(ours[j][0],ours[j][1][:90])); n+=1
print('hunks',hunks,'retail ins',len(a),'ours ins',len(b))
