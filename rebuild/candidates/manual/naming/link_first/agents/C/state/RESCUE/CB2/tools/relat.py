"""relat.py OBJ OFFSET.. : symbol of the relocation at that offset (hex) of every .text section that is long enough"""
import struct,sys
d=open(sys.argv[1],'rb').read(); ns=struct.unpack('<H',d[2:4])[0]; p,c=struct.unpack('<II',d[8:16]); st=p+18*c; so=20+struct.unpack('<H',d[16:18])[0]
def nm(i):
    e=d[p+18*i:p+18*i+8]; return (d[st+struct.unpack('<I',e[4:])[0]:].split(b'\0')[0] if e[:4]==b'\0'*4 else e.rstrip(b'\0')).decode()
for i in range(ns):
    s=d[so+40*i:so+40*i+40]; sz,raw,rel,_,nr=struct.unpack('<IIIIH',s[16:34])
    if s[:5]!=b'.text': continue
    for k in range(nr):
        a,y,t=struct.unpack('<IIH',d[rel+10*k:rel+10*k+10])
        if a in [int(x,16) for x in sys.argv[2:]]: print('sec',i+1,'size',sz,hex(a),nm(y))
