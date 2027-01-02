import sys,os; exec(open('w/V3/dbl2.py').read().split('def unit')[0])
import glob
O=S+'/codex_review/kits/C_VORBIS_1/_work/obj/'; rows=open('w/V3/mine').read().split(); kit={a:O+a+'.%s.obj' for a in rows+['00c89be0']}
for v in ('head','new'):
    D,U={},{}
    for a in A:
        p=kit[a]%v if a in kit else 'w/V3/lib/o/%s.obj'%a if os.path.exists('w/V3/lib/o/%s.obj'%a) else S+'/lanes/LK2/lp5/obj/%s.obj'%a
        if not os.path.exists(p): print('no object',a); continue
        b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; i=0
        while i<n:
            q=b[ps+18*i:ps+18*i+18]; val,sec,ty,sc,aux=struct.unpack('<IhHBB',q[8:]); nm=q[:8]; nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
            if sc==2 and ty==0x20 or sc==2 and sec==0: (D if sec>0 else U).setdefault(nm,[]).append(a)
            i+=1+aux
    R={n:x for n,x in U.items() if n not in D and not n.startswith(('__imp_','__real','?'))}; print(v); [print('  ',n,x) for n,x in sorted(R.items())]
