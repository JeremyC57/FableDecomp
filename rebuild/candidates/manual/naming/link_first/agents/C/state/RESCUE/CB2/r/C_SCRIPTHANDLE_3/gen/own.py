"""own.py ADDR PREFIX : each var/ADDR.*.obj: own function (first defined symbol with PREFIX) against cmp/ADDR.head.obj with relocation fields masked: EQ or sizes; and sizes of the two movie copies"""
import sys,struct,glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
def rd(p):
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; k=0; F={}
    while k<ny:
        o=sp+18*k; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); s=struct.unpack_from('<h',b,o+12)[0]; q=q.decode('latin-1')
        if q.startswith('?') and s>0:
            h=20+40*(s-1); sz,pt,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; d=bytearray(b[pt:pt+sz]); off=[]
            for j in range(nr):
                x=struct.unpack_from('<I',b,rp+10*j)[0]; d[x:x+4]=b'\0'*4; off.append(x)
            F[q]=(bytes(d),off)
        k+=1+b[o+17]
    return F
a,pre=sys.argv[1:3]; own=lambda F: next((v for n,v in F.items() if n.startswith(pre)),None); H=own(rd(R+'cmp/%s.head.obj'%a))
for p in sorted(glob.glob(R+'var/%s.*.obj'%a)):
    F=rd(p); o=own(F); g=lambda n: len(F[n][0]) if n in F else '-'
    print(os.path.basename(p)[9:-4],'EQ' if o==H else '%s/%d'%(len(o[0]) if o else None,len(H[0])),g('??1CScriptGameResourceObjectMovieBase@@UAE@XZ'),g('??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z'),end=' | ')
print()
