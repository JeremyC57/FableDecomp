# slotchk.py KIT: every "slot N of the class table(s) ... 0x...." that a source of in/KIT/src states, read from Fable.exe: does the row's address stand there?
import os,re,struct,sys
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(k)]
def w(a):
    for s in S:
        if s[2]+0x400000<=a<s[2]+0x400000+min(s[1],s[3]) if s[1] else 0: return struct.unpack_from('<I',d,a-0x400000-s[2]+s[4])[0]
I=os.environ['L']+'/in/'+sys.argv[1]+'/'; n=b=0
for r in open(I+'rows.txt').read().split():
    t=re.sub(r'\n//\s*',' ',open(I+f'src/{r}.cpp',errors='replace').read()); f=0
    for m in re.finditer(r'[Ss]lot (\d+) of the (?:class |vf)tables?((?: of)?[^.;\n]*)',t):
        for v in re.findall(r'0x(0?1[0-9A-Fa-f]{6,7})',m[2]):
            f=1; n+=1; g=w(int(v,16)+4*int(m[1])); 
            if g!=int(r,16): b+=1; print('BAD',r,m[1],v,hex(g or 0))
    if not f: print('no slot text',r)
print(sys.argv[1],n,'slots read',b,'BAD')
