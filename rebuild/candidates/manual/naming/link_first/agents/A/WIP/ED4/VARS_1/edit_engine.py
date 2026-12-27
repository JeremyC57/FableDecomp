"""edit_engine.py : the rows that use the engine's environment and surface composition manager"""
import glob
def path(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def ed(a,*S):
    p=path(a); t=open(p,encoding='utf-8',newline='').read(); n='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    for x,y in S:
        c=t.count(x); assert c>=1,(a,x[:80]); t=t.replace(x,y)
    open(p,'w',encoding='utf-8',newline='').write(t.replace('\n',n))
ENV='namespace NEngineInternal { extern CEngineEnvironment* GPEngineEnvironment; }   // 0x01436E48 (Ego_r.pdb, FableWin.pdb)\n'
SCM='namespace NEngineInternal { extern CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }   // 0x01436EAC (Ego_r.pdb, FableWin.pdb)\n'
G='NEngineInternal::GPSurfaceCompositionManager->'
ed('00b23b90',('#include "engine/CEngine.h"','#define FABLE_RETAIL_CENGINEENVIRONMENT\n#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND\n#define FABLE_RETAIL_CENGINEENVIRONMENT_ALWAYSUPDATE_SET\n#include "engine/CEngine.h"'),
 ('#include "rebuild_abi.h"\n','#include "rebuild_abi.h"\n#include "engine/CEngineEnvironment.h"\n'),
 ('struct CEnvHost { char pad[0x650]; unsigned char flag; };\nextern CEnvHost *g_envHost_b23b90;\n',ENV),
 ('g_envHost_b23b90->flag = (unsigned char)on;','NEngineInternal::GPEngineEnvironment->SetEnvironmentalEffectsAlwaysUpdate(on);'))
ed('00b52b30',('''struct SEngineGlobals_01436e48 {
    unsigned char _pad[0x628];
    C3DVector     WindDirection;                   // +0x628
    unsigned char _pad634[0x10];
    float         WindSpeed;                       // +0x644
    unsigned char _pad648[8];
    bool          FullFrame;                       // +0x650
};
extern SEngineGlobals_01436e48* g_pEngineGlobals_01436e48;   // 0x01436E48

static inline float Clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
''',ENV),
 ('g_pEngineGlobals_01436e48->FullFrame','NEngineInternal::GPEngineEnvironment->PeekEnvironmentalEffectsAlwaysUpdate()'),
 ('g_pEngineGlobals_01436e48->WindDirection * Clamp(g_pEngineGlobals_01436e48->WindSpeed * WeatherWindSpeedMultiplier, WeatherWindMinSpeed, WeatherWindMaxSpeed)','NEngineInternal::GPEngineEnvironment->GetClampedScaledNextWindVector(WeatherWindSpeedMultiplier, WeatherWindMinSpeed, WeatherWindMaxSpeed)'),
 ('#define FABLE_RETAIL_CENGINECOMPONENT\n','#define FABLE_RETAIL_CENGINECOMPONENT\n#define FABLE_RETAIL_CENGINEENVIRONMENT\n#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND\n#define FABLE_RETAIL_CENGINEENVIRONMENT_NEXT_WIND_PASS26\n#define FABLE_RETAIL_CENGINEENVIRONMENT_NEXT_WIND_FORCEINLINE\n'),
 ('#include "engine/CEngineWorldMap.h"\n','#include "engine/CEngineWorldMap.h"\n#include "engine/CEngineEnvironment.h"\n'),
 ('engine globals 0x01436E48 (wind direction +0x628, speed +0x644, full-frame flag +0x650)','the engine environment 0x01436E48 (NextWindVector +0x628, NextWindSpeed +0x644, EnvironmentalEffectsAlwaysUpdate +0x650)'))
ed('00b990b0',('''struct SEngineSystem_01436e48 {
    unsigned char _pad[0x31c];
    C3DVector     WindSheerHistory[1];             // +0x31c (indexed by the per-object wind delay byte)
};
extern SEngineSystem_01436e48* g_pEngineSystem_01436e48;   // 0x01436E48
''','#include "engine/CEngineEnvironment.h"\n'+ENV),
 ('    C3DVector* history = g_pEngineSystem_01436e48->WindSheerHistory;','    const C3DVector* history = NEngineInternal::GPEngineEnvironment->PeekInterpolatedWindSkewHistory();   // indexed by the per-object wind delay byte'),
 ('#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEENVIRONMENT\n#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND\n#define FABLE_RETAIL_CENGINEENVIRONMENT_INTERPOLATEDWINDSKEW\n'),
 ('the engine system @ 0x01436E48 holds the wind-sheer history','the engine environment @ 0x01436E48 holds the InterpolatedWindSkewHistory'))
ed('00b23ce0',('extern CEngineSurfaceCompositionManager* g_pEngineSurfaceCompositionManager;   // 0x01436EAC\n',SCM),('    return g_pEngineSurfaceCompositionManager->','    return '+G),
 ('under its landed spelling g_pEngineSurfaceCompositionManager; it has no PDB data symbol\n','= ?GPSurfaceCompositionManager@NEngineInternal@@3PAVCEngineSurfaceCompositionManager@@A (Ego_r.pdb, FableWin.pdb)\n'))
ed('00b3b4f0',('extern CEngineSurfaceCompositionManager* g_pSurfaceComposition_01436eac;   // 0x01436EAC\n',SCM),('g_pSurfaceComposition_01436eac->',G))
ed('00b239c0',('extern CEngineSurfaceCompositionManager*   g_pSurfaceComposition_01436eac;   // 0x01436EAC\n',SCM),('g_pSurfaceComposition_01436eac->',G))
ed('00b3b7f0',('extern CEngineSurfaceCompositionManager* g_pSurfaceComposition_01436eac;   // 0x01436EAC\n',SCM),('if (g_pSurfaceComposition_01436eac)','if (NEngineInternal::GPSurfaceCompositionManager)'),('g_pSurfaceComposition_01436eac->',G),
 ('//   The local CSystemManager view (+0x6c) and the address-named 0x01436EAC global are unchanged.','//   The local CSystemManager view (+0x6c) is unchanged; 0x01436EAC is NEngineInternal::GPSurfaceCompositionManager (ED4).'))
