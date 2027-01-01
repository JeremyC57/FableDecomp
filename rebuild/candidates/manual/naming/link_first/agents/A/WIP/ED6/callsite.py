"""callsite.py : 005a04f7 (with 0059b79a) and 0065a075: every reference of the new object to CBasicString<char>::Compare; for an own function the target of the call in Fable.exe"""
import os,struct; src=open(os.environ['S']+'/keep/ED6/cmp3.py').read().replace('\nmain()\n','\n'); exec(src)
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,0x3c)[0]; n=struct.unpack_from('<H',exe,pe+6)[0]; o=pe+24+struct.unpack_from('<H',exe,pe+20)[0]; SC=[struct.unpack_from('<8sIIII',exe,o+40*i) for i in range(n)]
rd=lambda v,k: next(exe[ro+v-0x400000-a:ro+v-0x400000-a+k] for _,vs,a,rs,ro in SC if a<=v-0x400000<a+rs)
for a in('005a04f7','0059b79a','0065a075','005a4cdd','005a5b31'):
    f=funcs('w/12cmp/on/obj/%s.obj'%a)
    for k,(s,b,R) in f.items():
        for off,r in R:
            if r in(C,'??8?$CBasicString@D@@QBE_NPBD@Z'):
                base={'?ConstructNormalShopList@':0x5a04f7,'?GetWarningStringForCurrentCrimes':0x65a075,'?ConstructActualSell':0x5a4cdd,'?ConstructActualWanted':0x5a5b31}; v=next((x for q,x in base.items() if k.startswith(q)),None)
                print(a,k[:44],'size',len(b),'+%#x'%off,'->',r[:34],'| Fable.exe call at %#x goes to %#x'%(v+off-1,(v+off+4+struct.unpack('<i',rd(v+off,4))[0])&0xffffffff) if v else '| a copy, not at a retail place')
