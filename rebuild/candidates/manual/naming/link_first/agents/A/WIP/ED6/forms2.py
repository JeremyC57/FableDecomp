"""forms2.py : the copies of CBasicString<char>::operator==(const char*) 0x004115A0 in the objects of the kit: size, who refers to it, the same at HEAD"""
import os,glob
src=open(os.environ['S']+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nmain()')]); O='??8?$CBasicString@D@@QBE_NPBD@Z'
for p in sorted(glob.glob('w/12D/on/obj/*.obj'))+['w/12cmp/on/obj/0059b79a.obj']:
    a=p[-12:-4]; f=funcs(p); h=funcs(p.replace('/on/','/oh/'))
    if O in f:
        s,b,R=f[O]; print(a,'selection',s,'size',len(b),'HEAD','same' if O in h and h[O][1]==b and h[O][0]==s else 'other','| referred to by',[k[:46] for k,v in f.items() if k!=O and any(r==O for _,r in v[2])])
