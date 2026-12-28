import sys,struct,re,difflib
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOME_1/v/'
def calls(p,rx):
    d=open(p,'rb').read(); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0':
            q=stb+struct.unpack_from('<I',d,o+4)[0]; return d[q:d.index(b'\0',q)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    i=0; r=[]
    while i<ns:
        v,s,t,c,a=struct.unpack_from('<IhHBB',d,st+18*i+8); n=nm(st+18*i); i+=1+a
        if c==2 and s>0 and re.search(rx,n):
            o=20+40*(s-1); sz,rp,relp=struct.unpack_from('<III',d,o+16); nr=struct.unpack_from('<H',d,o+32)[0]
            for j in range(nr):
                va,sy,ty=struct.unpack_from('<IIH',d,relp+10*j)
                if ty==20: r.append(re.sub('A0x[0-9a-f]{8}','A0x',nm(st+18*sy))[:150])
    return r
a,b=(calls(R+x+'.obj','^.UpdateTargetList@') for x in sys.argv[1:3]); print(len(a),len(b))
for l in difflib.unified_diff(a,b,lineterm='',n=1): print(l)
