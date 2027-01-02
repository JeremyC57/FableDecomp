import sys,os; exec(open('w/V4/dbl4.py').read().split('def unit')[0])
import glob
O=S+'/codex_review/kits/C_VORBIS_2/_work/obj/'; O=O if os.path.isdir(O) else S+'/lanes/ED2/work_C_VORBIS_2/obj/'; rows=open('w/C_VORBIS_2/rows').read().split(); kit={a:O+a+'.%s.obj' for a in rows}
for v in ('head','new'):
    D,U={},{}
    for a in A:
        p=kit[a]%v if a in kit else 'w/V4/lib/%s.obj'%a if os.path.exists('w/V4/lib/%s.obj'%a) else 'none'
        if not os.path.exists(p): print('no object',a); continue
        b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; i=0
        while i<n:
            q=b[ps+18*i:ps+18*i+18]; val,sec,ty,sc,aux=struct.unpack('<IhHBB',q[8:]); nm=q[:8]; nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
            if sc==2 and ty==0x20 or sc==2 and sec==0: (D if sec>0 else U).setdefault(nm,[]).append(a)
            i+=1+aux
    R={n:x for n,x in U.items() if n not in D and not n.startswith(('__imp_','__real','?'))}; print(v); [print('  ',n,x) for n,x in sorted(R.items())]
