# tabsyms.py OBJ...: class table symbols that each object defines (section > 0) or refers to
import sys,struct,os
for f in sys.argv[1:]:
    b=open(f,'rb').read(); ps,ns=struct.unpack('<II',b[8:16]); st=ps+18*ns;i=0
    while i<ns:
        o=ps+18*i;r=b[o:o+8];v,s,t,c,a=struct.unpack('<IhHBB',b[o+8:o+18])
        n=b[st+struct.unpack('<I',r[4:])[0]:].split(b'\0')[0] if r[:4]==b'\0'*4 else r.rstrip(b'\0')
        if n.startswith(b'??_7'): print(os.path.basename(f),n.decode(),'DEFINED' if s>0 else 'ref')
        i+=1+a
