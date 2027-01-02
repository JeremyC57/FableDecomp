import struct
def table(p):
    b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; i=0; D={};U=set()
    while i<n:
        q=b[ps+18*i:ps+18*i+18]; nm,v,sec,ty,sc,aux=struct.unpack('<8sIhHBB',q); nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
        if sc in (2,105):
            if sec==0 and v==0: U.add((nm,ty))
            else: D[nm]=(sec,v,ty)
        i+=1+aux
    return D,U
