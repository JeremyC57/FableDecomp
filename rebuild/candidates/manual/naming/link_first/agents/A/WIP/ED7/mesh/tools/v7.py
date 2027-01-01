from v6 import *
h=rd(W+'/rebuild/include/engine/CShadowClipVolume.h')
OLD='''            C3DVector offset = centre - BoundingSphere.Center;
            float range = BoundingSphere.Radius + radius;
            if (offset.Dot(offset) > range * range)
                return false;
'''; assert h.count(OLD)==1
def hdr(tag,x):
    d=M+'/h_'+tag+'/rebuild/include/engine'; os.makedirs(d,exist_ok=True); open(d+'/CShadowClipVolume.h','w',encoding='latin1',newline='').write(h.replace(OLD,x).replace('#include "engine/CPlane.h"\n','#include "engine/CPlane.h"\n#ifdef FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPSPHERE\n#include "engine/GFSqr.h"\n#endif\n')); os.environ['FABLE_HDR_OVERLAY']=M+'/h_'+tag+'/rebuild/include'
SQ='    float GFSqr_unused;\n'
X={'sq':'            if ((centre - BoundingSphere.Center).GetSquaredMagnitude() > GFSqr(radius + BoundingSphere.Radius))\n                return false;\n'}
if __name__=='__main__':
    U6=mag(lod(H),None); U7=mag(H,None)
    for k,x in X.items():
        hdr(k,x); print(k,'lod new',unit('m',U6)); print(k,'lod old',unit('n',U7))
