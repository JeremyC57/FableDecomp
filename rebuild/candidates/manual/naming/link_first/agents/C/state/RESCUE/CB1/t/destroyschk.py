"""destroyschk.py KIT...: every unwind row whose text in the kit names a function address in its added comment words: the 5 to 40 bytes at the row must call or jump to that address"""
import os,re,sys,struct
L=os.environ['L']; d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<8sIIII',d,pe+24+o+40*i) for i in range(n)]
def rd(va,k):
    r=va-0x400000
    for s in S:
        if s[2]<=r<s[2]+s[3]: return d[s[4]+r-s[2]:s[4]+r-s[2]+k]
def targets(a):
    b=rd(a,40); t=[]
    for i in range(35):
        if b[i] in(0xe8,0xe9): t.append((a+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff)
        if b[i]==0xb8 and b[i+5:i+6]==b'\xe9': break
        if b[i]==0xe9 or b[i]==0xc3: 
            if i and b[i]==0xc3 and b[i-1]!=0x59: continue
            break
    return t
for k in sys.argv[1:]:
    p=open(L+'/k/%s.patch'%k,encoding='latin-1').read(); c=0
    for x in re.split(r'(?m)^(?=diff --git )',p):
        m=re.match(r'diff --git a/rebuild/src/\S*_(01[0-9a-f]{6})\.cpp',x)
        if not m: continue
        a=int(m[1],16); t=targets(a)
        for l in x.split('\n'):
            if l[:1]!='+' or l[:3]=='+++': continue
            w=re.sub(r'\(parent @ 0x\w+\)|parent 0x\w+|@ 0x\w+|0x0?'+m[1].lstrip('0')+r'\b','',l,flags=re.I)
            for y in re.findall(r'0x(00[0-9A-Fa-f]{6})\b',w):
                c+=1
                if int(y,16) not in t: print(k,m[1],y,'targets',[('%08x'%q) for q in t],l[:230])
    print(k,'addresses named',c)
