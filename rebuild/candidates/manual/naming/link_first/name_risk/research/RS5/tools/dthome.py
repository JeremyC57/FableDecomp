from callcls import *
import proof,copies,tabs
T7={}
for t,ns in tabs.A.items():
    for n in ns:
        m=re.match(r'\?\?_7(\w+(?:@\w+)*)@@6B',n)
        if m: T7.setdefault(m.group(1),[]).append(t)
# class -> deleting destructor: the slot whose function calls the row of ??1
r=collections.Counter(); miss=[]
for (g,a),v in proof.P.items():
    if g!='dtor' or v[1]!='yes': continue
    copies._o['n']=L.Obj(open(ME+'/work/cc/dtor/%s.obj'%a,'rb').read())
    for f in {s[6] for q in F if cat(q)=='helperdtor' for s in SI[int(q[0])] if s[3]==a}:
        m=re.match(r'\?\?_G(\w+(?:@\w+)*)@@',f); best='no RTTI table'
        for t in T7.get(m.group(1),[]) if m else []:
            for k in range(3):
                d=tabs.pe.u32(t+4*k)
                if d and tabs.pe.region(d)=='.text':
                    x=copies.cmp('n',f,d)[0]
                    if x.startswith('equal') or x.startswith('callee'): best=x; break
            if best=='no RTTI table': best='differs from every slot 0-2'
            if best=='equal': break
        r[best[:28]]+=1
        if best!='equal': miss.append((a,f,best[:120]))
        proof.P[(g,a)]=v[:3]+(v[3].replace('no home row','retail table slot: '+best[:60]),)+v[4:]
print(r); print('\n'.join(map(str,miss[:25]))); proof.save()
# deliberate mistakes: compare a copy with another class's deleting destructor, and an own function with one changed byte
copies._o['n']=L.Obj(open(ME+'/work/cc/dtor/004d63fb.obj','rb').read())
print('mistake 1',copies.cmp('n','??_GCTCObstacle@@UAEPAXI@Z',int([x for x in ['004da90c'] ][0],16)))
b=bytearray(open(ME+'/work/cc/dtor/004d63fb.obj','rb').read()); o=L.Obj(bytes(b)); f=copies.func(o,selfn['004d63fb']); print('own',proof.check('004d63fb',o)); 
import struct
off=o.secs[f[0]-1]; print(off[:9])
raw=o.data(f[0])[f[1]:f[2]]; k=bytes(b).find(bytes(raw)); b[k+2]^=1; print('mistake 2',proof.check('004d63fb',L.Obj(bytes(b))))
