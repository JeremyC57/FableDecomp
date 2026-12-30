"""und.py ROW..: defined code/data and undefined symbols of obj/n/ROW.obj"""
import sys,struct
for r in sys.argv[1:]:
    b=open('SCRATCH/lanes/CD2/n3/obj/n/%s.obj'%r,'rb').read(); sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns; i=0; U=[];D=[]
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if c==2 and s==0 and v==0: U.append(nm)
        elif c==2 and s>0 and nm[0]!='$': D.append(nm)
        i+=1+a
    print('==',r); print(' DEF',*[d for d in D if not d.startswith(('??_C','__real','__xmm'))]); print(' UND',*[u for u in U if u not in('___CxxFrameHandler','__fltused')])
