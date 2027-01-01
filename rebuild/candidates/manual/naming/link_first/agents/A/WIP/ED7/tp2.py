"""tp2.py : forms of 0074e140 and 008185b0 (stages w/tp_*)"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import shutil
a='0074e140'; s='rebuild/src/compiled/'+C()[a]['Source']; t=open(W+s,encoding='latin1',newline='').read()
t=t.replace('extern const double TWO_PI;\n','').replace('    float cosPitch = (float)cos(0.0);\n    double yaw = angle * TWO_PI;\n    C3DVector direction((float)(sin(yaw) * cosPitch), (float)(cos(yaw) * cosPitch), (float)(sin(0.0)));\n','    C3DVector direction;\n    direction.InitialiseFromAngles(angle, 0.0f, 1.0f);\n')
H='#define FABLE_RETAIL_CWORLD\n'
V={'a':'#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES\n','b':'#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES\n#define FABLE_RETAIL_C3DVECTOR_INITFROMANGLES_GFSIN\n','c':'#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES\n#define FABLE_RETAIL_C3DVECTOR_ANGLE_FORMALS_MAGNITUDE_PASS26\n#include "rebuild_abi.h"\n#include "engine/GFSin.h"\n#include "engine/GFCos.h"\n'}
b='008185b0'; sb='rebuild/src/compiled/'+C()[b]['Source']; u=open(W+sb,encoding='latin1',newline='').read()
i=u.index('#define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30'); j=u.index('extern const float DELTA_NOTIONAL_ZERO;'); u=u[:i]+'#include "engine/GFSin.h"\n#include "engine/GFCos.h"\n'+u[j:]; u=re.sub(r'^inline double __fastcall GF(Sin|Cos)\(float angle\)[^\n]*\n','',u,flags=re.M)
U={'a':u.replace('#include "stlport/fable_containers.h"\n','#include "stlport/fable_containers.h"\n#include "rebuild_abi.h"\n',1),'b':u.replace('extern "C" { double __cdecl sin(double);double __cdecl cos(double);double __cdecl tan(double);double __cdecl fabs(double); }\n#pragma intrinsic(sin,cos,tan,fabs)\n','').replace('#include "stlport/fable_containers.h"\n#ifndef _MSC_VER\n#define __cdecl\n#define __fastcall\n#endif\n','#include "stlport/fable_containers.h"\n#include "rebuild_abi.h"\n#include <math.h>\n#ifdef _MSC_VER\n#pragma intrinsic(tan,fabs)\n#endif\n',1)}
for k in 'abc':
    st=L7+'w/tp_'+k; shutil.rmtree(st,ignore_errors=True); R=[]
    for q,T in((s,t.replace(H,H+V[k],1)),(sb,U.get(k))):
        if T: p=st+'/'+q; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(T); R.append(q[-12:-4])
    open(st+'/rows','w').write(' '.join(R))
