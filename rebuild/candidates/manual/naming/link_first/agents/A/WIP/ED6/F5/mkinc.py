"""mkinc.py PRAGMA : trial: 00803d60's test with the row's source included, into w/F5/inc{st,hd}"""
import sys,os,shutil; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
N=S+'/lanes/ED2/n1/'; F=S+'/keep/ED6/F5/'; g={}; src=open(F+'mk5.py').read(); i=src.index('def NR('); j=src.index('KNOWN='); exec(src[i:j],g); g['print']=print
a='00803d60'; T=C()[a]['TestSource']; SRC=C()[a]['Source']; KN={'_malloc','_free','??2@YAPAXI@Z','??3@YAXPAX@Z','_memmove','_memset','_memcpy','__fltused'}
for q,od in(('incst',N+'w/F5/o/'),('inchd',L7+'w/used/obj/')):
    o=Ob(od+a+'.obj'); s=open(W+'rebuild/tests/'+T,encoding='latin1',newline='').read().replace('\r\n','\n')
    und=sorted({o.sy[i][0] for x in o.sec.values() if not x[0].startswith('.debug') for _,i,_t in x[2] if o.sy[i][2]==0}-KN); k='int main(){\n'; assert s.count(k)==1
    blk=open(F+'fov_block.h').read(); i=blk.index('extern "C" bool __fastcall InFOVOfRow'); j=blk.index('\n',blk.index('#pragma comment',i)); blk=blk[:i]+'static bool InFOVOfRow(const FovFilter* self, int, const V* pos) { return (*(const CThingFilter_IsInFOV*)self)(*(const C3DVector*)pos); }'+blk[j:]
    s=s.replace(k,blk+g['NR']([u for u in und if '?A0x' not in u],{'?GFastOneOverSqrtTable@@3PAKA'})+g['ANON']+k+' if(!ViewConeIsRight()){std::printf("00803d60_TEST FAIL\\n");return 1;}\n')
    L=s.split('\n'); i=next(i for i,l in enumerate(L) if l.startswith('#include')); s='\n'.join(L[:i])+'\n'+sys.argv[1].replace('|','\n')+'\n#include "../src/compiled/%s"      // the row\'s own code, first\n#pragma optimize("", off)\n'%SRC+'\n'.join(L[i:])
    for p,x in((N+'w/F5/%s/rebuild/tests/'%q+T,s),(N+'w/F5/%s/rebuild/src/compiled/'%q+SRC,open(N+'w/F5/src/%s.cpp'%a if q=='incst' else W+'rebuild/src/compiled/'+SRC,encoding='latin1',newline='').read())): os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(x)
    os.makedirs(N+'w/F5/%s/on'%q,exist_ok=True); shutil.copy(od+a+'.obj',N+'w/F5/%s/on/'%q)
