import struct,sys,re
a,v,o,p,q=sys.argv[1:]; t=open(o,errors='replace').read()
def syms(p):
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; D={}; i=0
    while i<ny:
        o=sp+18*i; n=b[o:o+8]; n=b[st+struct.unpack('<I',n[4:])[0]:].split(b'\0',1)[0] if n[:4]==b'\0'*4 else n.rstrip(b'\0'); s=struct.unpack_from('<h',b,o+12)[0]
        if s>0 and n.startswith(b'?'): D[n.decode('latin-1')]=struct.unpack_from('<I',b,20+40*(s-1)+16)[0]
        i+=1+b[o+17]
    return D
if 'COMPILE' in t: print(a,v,'COMPILE',t[:200]); sys.exit()
x,y=syms(p),syms(q); own=[n for n in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_4/e/%s.cpp'%a,encoding='latin-1').read().split('\n') if n.startswith('// Leaf:')][0].split()[2]
g=lambda D,n: D.get(n) or next((s for k,s in D.items() if k.startswith(n)),None)
print(a,v,'EQUAL' if ' EQUAL ' in t.split('\n')[0]+' ' else 'DIFF','own',g(x,own),'of',g(y,own),'| ??1',x.get('??1CScriptGameResourceObjectMovieBase@@UAE@XZ'),'??_G',x.get('??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z'))
