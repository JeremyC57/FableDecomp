"""varo.py : mistakes planted in the machine code of the nine functions inside the owner's object (the functions are made by the compiler, there is no text to change); the row's test must reject each"""
import os,sys,re,subprocess; a_=sys.argv; sys.argv=['x','x','x']; from lib7 import funcs; import mkt; K=mkt.K
H=dict([(a,v[0]) for a,v in mkt.G.items()]+[('007dfaf0','007df610'),('007e24d0','007e2450'),('01229390','006b42f0')])
NM={a:'??_G%s@@UAEPAXI@Z'%v[1] for a,v in mkt.G.items()}; NM.update({'007dfaf0':'??1CTCWallMountEffects@@UAE@XZ','007e24d0':'??1CTCFishingRod@@UAE@XZ'})
GP=[('f6442408 01','f6442408 02','tests bit 1 of the flag'),('f6442408 01','f6442408 03','tests bits 0 and 1'),('f6442408 01','f6442408 ff','tests the whole low byte'),('74','75','frees when the bit is not set'),('74','eb','never frees'),('8bc6 5e','8bc0 5e','returns what the last call left'),('56 e8','51 e8','frees another pointer'),('8bf1','8bf2','has another object')]
DP=[('ff4904','ff4104','adds a reference'),('ff4904','ff4908','takes the reference from another word'),('7505','7405','deletes when references are left'),('7505','eb05','never deletes'),('ff5004','ff5008','calls another slot'),('ff5004','ff10 90','calls slot 0'),('c7460c00000000','c7460c01000000','leaves 1 in the pointer'),('c7460c00000000','c7461000000000','clears the next word'),('8b4e0c','8b4e10','reads the next word'),('7411','eb11','skips the definition'),('8d4e14','8d4e18','ends another member'),('8bce5e','8bc85e','gives the base another object')]
n=f=0; rows=[]
for a,h in H.items():
    if len(a_)>1 and a not in a_: continue
    d=bytearray(open(K+'o/%s.obj'%h,'rb').read()); T,P=mkt.info(a)
    if a in NM: b=funcs(K+'o/%s.obj'%h)[NM[a]][1]; i=bytes(d).find(b); assert i>=0 and bytes(d).find(b,i+1)<0 or a in mkt.G; PS=GP if a in mkt.G else DP
    else: b=bytes.fromhex('b900000000e900000000'); i=bytes(d).find(b); assert i>=0 and bytes(d).find(b,i+1)<0; PS=[('b900000000','b904000000','ends an object 4 bytes behind'),('b900000000','bf00000000','gives no object'),('e900000000','c300000000','ends nothing'),('e900000000','e803000000 c3'[:10]+'','calls instead of jumping, 3 bytes behind')]
    for x,y,w in PS:
        x,y=bytes.fromhex(x),bytes.fromhex(y); j=b.find(x)
        if j<0: continue
        at=[i]+[k.start() for k in re.finditer(re.escape(b),bytes(d)) if k.start()!=i]; e=bytearray(d)
        for q in at: e[q+j:q+j+len(x)]=y
        open(K+'w/v.obj','wb').write(e); r=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'w/v.obj',K+'st/rebuild/tests/'+T,P,K+'w'],capture_output=True,text=True).stdout.split()[0]; n+=1; f+=r!='PASS'; rows.append('%s\t%s\t%s at +%d -> %s: %s'%(a,r,x.hex(),j,y.hex(),w)); print(rows[-1],flush=True)
print(n,'mistakes,',f,'rejected'); open(K+'variants.tsv','w').write('\n'.join(rows)+'\n')
