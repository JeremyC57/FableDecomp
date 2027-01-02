"""al.py OBJ.. : the code sections of an object with alignment, size and hash of the bytes"""
import sys,struct,hashlib
for o in sys.argv[1:]:
    b=open(o,'rb').read(); n,=struct.unpack_from('<H',b,2); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; sec={}; i=0
    while i<ns:
        e=b[so+18*i:so+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0'*4 else b[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0')[0].decode(); s,t,c,a=struct.unpack_from('<hHBB',e,12)
        if s>0 and t==0x20: sec[s]=nm
        i+=1+a
    for k in range(n):
        h=b[20+40*k:60+40*k]; sz,ptr=struct.unpack_from('<II',h,16); f,=struct.unpack_from('<I',h,36)
        if k+1 in sec: print(o.split('/')[-1],'align',1<<((f>>20&15)-1),'size',sz,hashlib.md5(b[ptr:ptr+sz]).hexdigest()[:8],sec[k+1][:90])
