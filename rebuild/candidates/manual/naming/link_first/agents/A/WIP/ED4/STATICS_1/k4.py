"""second statics kit: users that still bind another name of a renamed variable"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('004cdb10','007e9250','0077f510')
t,n=rd(path('004cdb10')); assert 'extern CCRCSymbolMap g_MiscDefTypesSymbolMap;           // 0x013B8A54' in t
t=t.replace('extern CCRCSymbolMap g_MiscDefTypesSymbolMap;           // 0x013B8A54','namespace { extern CCRCSymbolMap AttitudeSymbols; }     // 0x013B8A54').replace('g_MiscDefTypesSymbolMap','AttitudeSymbols'); wr(path('004cdb10'),t,n)
t,n=rd(path('0077f510')); t=t.replace('extern CSymbolMap g_DoorTypeSymbolMap;                  // 0x013BADB4','extern CSymbolMap DoorTypeSymbolMap;                    // 0x013BADB4').replace('g_DoorTypeSymbolMap','DoorTypeSymbolMap'); wr(path('0077f510'),t,n)
t,n=rd(path('007e9250')); i=t.index('struct SRbNodeBase {'); j=t.index('void CTCAvoidRegionExit::UpdateBestDist()')
t=t[:i].replace('#include "engine/ETCInterfaceType.h"','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29\n#include "fable_compiler.h"\n#include "engine/C2DVector.h"\n#include "engine/CTCAvoidRegionExit.h"\n#include "engine/ETCInterfaceType.h"',1).replace('class CThing;\n','')+t[j:]; t=t.replace('CDistMapIterator it','std::map<CThing*, float>::iterator it'); wr(path('007e9250'),t,n)
for a in ('004ce1b0','004ce550'):
    fresh(a); t,n=rd(path(a)); t,k=re.subn(r'^extern CCRCSymbolMap g_MiscDefTypesSymbolMap;','namespace { extern CCRCSymbolMap AttitudeSymbols; }',t,flags=re.M); assert k==1; t=t.replace('g_MiscDefTypesSymbolMap','AttitudeSymbols'); wr(path(a),t,n)
