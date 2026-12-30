# libsel.py LIB NAMEPART : COMDAT selection, size and bytes of the functions of a library's objects whose symbol holds NAMEPART
import sys,struct
d=open(sys.argv[1],'rb').read();w=sys.argv[2].encode();p=8;SEL={0:'strong',1:'NODUP',2:'ANY',3:'SAME_SIZE',4:'EXACT',5:'ASSOC'}
while p+60<=len(d):
    n=d[p:p+16];z=int(d[p+48:p+58]);o=d[p+60:p+60+z];p+=60+z+(z&1)
    if len(o)<20 or o[:2]!=b'\x4c\x01' or w not in o: continue
    ns,_,sp,nn,oh,_=struct.unpack_from('<HIIIHH',o,2);st=sp+18*nn;sel={};i=0
    while i<nn:
        e=o[sp+18*i:sp+18*i+18];sec=struct.unpack_from('<h',e,12)[0];val=struct.unpack_from('<I',e,8)[0];na=e[17]
        nm=e[:8].rstrip(b'\0') if e[:4]!=b'\0'*4 else o[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0]
        if e[16]==3 and na and sec>0 and val==0 and nm.startswith(b'.'): sel[sec]=o[sp+18*(i+1)+14]
        elif w in nm:
            if sec>0:
                h=o[20+oh+40*(sec-1):][:40];sz,off=struct.unpack_from('<II',h,16)
                print(n.decode().strip(),nm.decode()[:60],'section',sec,h[:8].rstrip(b'\0').decode(),SEL[sel.get(sec,0)],'size',sz,'class',e[16],o[off+val:off+min(sz,val+64)].hex())
            else: print(n.decode().strip(),nm.decode()[:60],'external')
        i+=1+na
