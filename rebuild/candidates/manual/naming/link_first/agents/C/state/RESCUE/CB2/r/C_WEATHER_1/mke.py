"""mke.py : e/ROW.cpp for all 18 rows"""
import re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_WEATHER_1/'; W=S+'wt_coord/'
fs=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
P=lambda a:[f for f in fs if f.endswith('_%s.cpp'%a)][0]
def head(a): return open(W+P(a),encoding='latin-1').read()
def w(a,t): open(R+'e/%s.cpp'%a,'w',encoding='latin-1').write(t if t.endswith('\n') else t+'\n')
inc=lambda a:'#include "../%s"\n'%P(a).replace('rebuild/','')
IB=open(R+'IB.txt',encoding='latin-1').read()
# ---- engine_weather_renderer.cpp
t=open(R+'v/pf1.cpp',encoding='latin-1').read()
gone=('#define XA','CENGINEMAP_PEEKLANDSCAPEHEIGHT_ORIGINAL','GETMAP_ORIGINAL_PASS26','CENGINEMAP_GPENGINEWORLDMAP','// Naming (NF481 gen)')
t='\n'.join(l for l in t.split('\n') if not any(g in l for g in gone))
t=t.replace('class CEngineEnvironment;  // NF481: forward declaration\n','').replace('CEngineEnvironment * GPEngineEnvironment; }  /* NF481: PDB declaration (bodiless, r3) */','CEngineEnvironment* GPEngineEnvironment; }')
t=re.sub(r'\n{3,}','\n\n',t)
ASM='''// Retail-asm: bare `fld ; fistp dword ptr ; fild` blocks of the shared helpers in ClipBoxToLandscape: engine/GFFloatToLongFloor.h at 0x00B52E22,
//   0x00B52E56, 0x00B5326F, 0x00B536F0; engine/GFFloatToLongCeil.h at 0x00B532A3, 0x00B536BC, 0x00B53B09, 0x00B53B3D; engine/GFFloatToLongNear.h
//   (CEngineMap::QuantiseLandscapeHeight) at 0x00B53231, 0x00B5367E, 0x00B53ACB, 0x00B53F1F. Each helper header has the proof that no VC7.1 C++
//   spelling emits a bare dword fistp. No asm of its own in this file.
'''
w('00b51f60','''// CEngineWeatherRenderer::ClipBoxToCamera(const C3DVector& pos, float radius) const -- a weather box whose centre lies further than radius plus its
//   smallest span from the camera, or whose span matrix the camera clips, is WEATHER_BOX_CLIPPED.
// Leaf: ?ClipBoxToCamera@CEngineWeatherRenderer@@ABE?AW4EWeatherBoxVisible@1@ABVC3DVector@@M@Z
'''+IB+ASM+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00B51F60, 292 bytes.
// File: engine_weather_renderer.cpp (FableWin.pdb), six functions in the order of its lines: ClipBoxToCamera 915-933, ClipBoxToLandscape 938-979
//   (0x00B52DD0), ClipBoxToWeatherMaskSphere 984-997 (0x00B52090), SetCommonParticleShaderConstants 1156-1169 (0x00B52160), RenderRain 1200-1282
//   (0x00B54890), RenderSnow 1308-1385 (0x00B54E30). The other five rows include this file. RenderRainBox, RenderSnowBox and the rest of the original
//   file have rows of their own.
// Identity (two sources): Ego_r.pdb / FableWin.pdb, names of the functions, parameters and globals (NEngineInternal::GP..). The enumerator names
//   WEATHER_BOX_VISIBLE (0) / WEATHER_BOX_CLIPPED (1) are descriptive: no PDB has the enumerators of EWeatherBoxVisible.
'''+t)
D={'00b52dd0':('''// CEngineWeatherRenderer::ClipBoxToLandscape(const C3DVector& box_centre) const -- a weather box is clipped when the landscape under all four corners
//   of its footprint lies at or above the top of the box; a corner without map data, or with landscape below the top, leaves it visible.
''','''// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52DD0, 4489 bytes, thiscall, `ret 4`. Callers: RenderRain 0x00B54C65, RenderSnow 0x00B55395.
// Callees: the copy of CEngineMap::PeekLandscapeHeight 0x00B439C0 (four times, for a cell in another map), CIDrawMap::DrawBlockGetSizeZAt (slot 5).
// Names of the locals: FableWin.pdb.
'''),
'00b52090':('''// CEngineWeatherRenderer::ClipBoxToWeatherMaskSphere(const C3DVector& pos) const -- WEATHER_BOX_CLIPPED when the point lies in one of the three weather
//   masks' bounding spheres grown by the bounding sphere of the weather box.
''','''// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52090, 142 bytes. Callee: CEngineWeatherRenderer::GetBoxBoundingSphereRadiusSquared 0x00B50E50.
'''),
'00b52160':('''// CEngineWeatherRenderer::SetCommonParticleShaderConstants(long& index) -- hands the box span and, for each of the three weather masks, its transposed
//   inverse transform and its box corners to the vertex shader.
''','''// Retail: Fable.exe (TLC, VC7.1) @ 0x00B52160, 235 bytes. Callees: CShaderRenderManager::SetUserVertexShaderConstant 0x00989B00 / 0x00989A60.
'''),
'00b54890':('''// CEngineWeatherRenderer::RenderRain(const CEngineComponentRenderParams& params) -- sets the state, the volume texture, the buffers and the shader constants
//   of the rain, walks the particle boxes round the camera, and draws those that the camera and the landscape leave visible.
''','''// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54890, 1431 bytes, thiscall, `ret 4`.
// Callees: CGraphicInfo::GetVolumeTexture 0x009FFB20, CShaderRenderManager 0x00989B00 / 0x00988140 / 0x00988020, the four functions above it in the file,
//   vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderRainBox 0x00B54100, CRenderStateManager::RestoreCaptureBlock 0x00A05840.
'''),
'00b54e30':('''// CEngineWeatherRenderer::RenderSnow(const CEngineComponentRenderParams& params) -- the snow twin of RenderRain: a texture frame and point sprites, wind and
//   flake size constants, and the same walk over the particle boxes; draws nothing while the texture is not loaded.
''','''// Inline-budget: FABLE_FORCEINLINE helpers of the shared headers, as at the landing of this row (retail never calls their copies): CGraphicDataBank::
//   PeekGraphicInfoFrame, CGraphicInfoFrame::GetFrame, CManagedTexture::TouchTexture, CResource::TouchResource, ~CGraphicFrame,
//   CEngineEnvironment::GetClampedScaledCurrentWindVector. The device of the landscape test stands in the included file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B54E30, 1901 bytes, thiscall, `ret 4`.
// Callees: CFrameData::BeginLoading 0x009FDE80, CFrameData(const CGraphicInfoFrame*) 0x009FE380, CResource::ListRemove 0x009FBFB0 / ListInsert 0x009FBF90,
//   CGraphicFrameData::Uninitialise 0x009FCBA0, CShaderRenderManager 0x00989B00 / 0x00988140 / 0x00988020, the four functions of the file that RenderRain
//   calls too, vector<C3DVector>::_M_insert_overflow 0x0066E370, RenderSnowBox 0x00B54210, CRenderStateManager::RestoreCaptureBlock 0x00A05840.
''')}
leaf=lambda a:re.search(r'^// Leaf: \S+\n',head(a),re.M)[0]
for a,(d,r) in D.items():
    w(a,d+leaf(a)+('// Retail-asm: the shared helpers GFFloatToLongFloor, GFFloatToLongCeil and GFFloatToLongNear; addresses in the included file.\n' if a=='00b52dd0' else '')+r+'// The body stands in the file of ClipBoxToCamera 0x00B51F60 (engine_weather_renderer.cpp), which is included here.\n'+inc('00b51f60'))
# ---- engine_world_map.cpp
t=open(R+'e2/00b3f5e0.cpp',encoding='latin-1').read()
FL='// Flags: /d2inlT1283\n'
w('00b3f5e0','''// CEngineMap::PeekMapNormal(long xp, long yp) const -- the landscape normal at a cell, from the heights of its four neighbours.
'''+leaf('00b3f5e0')+FL+'''// Inline-budget: /d2inlT1283 -- the smallest value at which every row of the file is right: PeekHasWaterFast 0x00B40260 expands PeekThemeId at its first
//   site only from 1283 on (1282 fails at 0x00B40260). Alone the rows need 449 (0x00B3F5E0), 583 (0x00B40BD0, 0x00B412A0), 513 (0x00B41A80),
//   304 (0x00B41770) and 93 (0x00B43720, 0x00B43870, 0x00B439C0).
// Retail-asm: 0x00B3F735 `fld dword ptr [esp+20h]` + 0x00B3F739 `fistp dword ptr [esp+1Ch]` and the like at 0x00B3F899, 0x00B3F9F6, 0x00B3FB3B: the shared
//   engine/GFFloatToLongNear.h in CEngineMap::QuantiseLandscapeHeight (also 0x00B419F4, 0x00B41BE5, 0x00B43AFC); engine/GFFloatToLongFloor.h at 0x00B3FC5F
//   and 0x00B3FC90. Each header has the proof that no VC7.1 C++ spelling emits a bare dword fistp. No asm of its own in this file.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3F5E0, 1624 bytes, thiscall, `ret 0Ch`.
// File: engine_world_map.cpp (FableWin.pdb), eight functions in the order of its lines: PeekMapNormal 352-376, PeekInterpolatedMapNormal 381-401 (0x00B3FC40),
//   PeekHasWater 406-433 (0x00B412A0), PeekHasWaterFast 438-470 (0x00B40260), PeekInterpolatedWaterHeight 604-653 (0x00B41770), PeekWaterHeight 658-661
//   (0x00B41A80), PeekInterpolatedWaterDepth 666-713 (0x00B41C30), PeekWaterDepth 718-749 (0x00B40BD0). The compiler also writes the copies of PeekThemeId
//   0x00B43720, PeekThemeBlend 0x00B43870 and PeekLandscapeHeight 0x00B439C0 (engine_world_map_inline.hpp, in engine/CEngineMap.h) in this file. The ten other
//   rows include it.
// Not in this file: PeekWaterType 482-523 (0x00B40670), whose row needs another text of CArray's index operator.
// Names (two sources): Ego_r.pdb / FableWin.pdb; parameters and locals from FableWin.pdb.
// FITTED: FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_SQUARE_PAREN, the text of the Newton step for 0x00B3FC40, as at its landing.
'''+t)
M={'00b3fc40':('// CEngineMap::PeekInterpolatedMapNormal(float xp, float yp) const -- the normals of the four corner cells, blended and normalised.\n','528 bytes, `ret 0Ch`',1),
'00b412a0':('// CEngineMap::PeekHasWater(const long mapx, const long mapy) const -- one of the first three theme layers has a water type and the water is deeper than 0.001.\n','1081 bytes, `ret 8`',0),
'00b40260':('// CEngineMap::PeekHasWaterFast(const long mapx, const long mapy) const -- one of the first three theme layers has a water type.\n','1037 bytes, `ret 8`',0),
'00b41770':('// CEngineMap::PeekInterpolatedWaterHeight(const long mapx, const long mapy, const long distance_to_look) const -- the mean water surface height of the wet cells\n//   round (mapx, mapy), or round the first wet cell found near it.\n','777 bytes, `ret 0Ch`',1),
'00b41a80':('// CEngineMap::PeekWaterHeight(const long mapx, const long mapy) const -- the height of the water surface at a cell, 0 where the water is not deeper than 0.001.\n','424 bytes, `ret 8`',1),
'00b41c30':('// CEngineMap::PeekInterpolatedWaterDepth(const long mapx, const long mapy, const long distance_to_look) const -- the mean water depth of the wet cells round\n//   (mapx, mapy), or round the first wet cell found near it.\n','377 bytes, `ret 0Ch`',0),
'00b40bd0':('// CEngineMap::PeekWaterDepth(const long mapx, const long mapy) const -- the blend-weighted sum of the water heights of the first three theme layers.\n','1736 bytes, `ret 8`',0),
'00b43720':('// CEngineMap::PeekThemeId(long xp, long yp, long level) const -- the engine theme of a cell in one layer; a cell outside this map is asked of the map that\n//   holds it, or clamped to the edge.\n','324 bytes, `ret 0Ch`',0),
'00b43870':('// CEngineMap::PeekThemeBlend(long xp, long yp, long level) const -- the blend value of a cell in one layer; cells outside this map as in PeekThemeId.\n','324 bytes, `ret 0Ch`',0),
'00b439c0':('// CEngineMap::PeekLandscapeHeight(long xp, long yp) const -- the height of the landscape at a cell in steps of 1/128; cells outside this map as in PeekThemeId.\n','356 bytes, `ret 8`',1)}
for a,(d,r,asm) in M.items():
    c=a in('00b43720','00b43870','00b439c0')
    w(a,d+leaf(a)+FL+'// Inline-budget: /d2inlT1283 -- the smallest number for the whole file: 1282 fails at 0x00B40260 (see the included file).\n'+('// Retail-asm: the shared engine/GFFloatToLong%s.h; addresses in the included file.\n'%('Floor' if a=='00b3fc40' else 'Near') if asm else '')+'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s.\n'%(a.upper(),r)+('// The body is inline in engine/CEngineMap.h (engine_world_map_inline.hpp); the compiler writes this copy in the file of PeekMapNormal 0x00B3F5E0\n//   (engine_world_map.cpp), which is included here.\n' if c else '// The body stands in the file of PeekMapNormal 0x00B3F5E0 (engine_world_map.cpp), which is included here.\n')+inc('00b3f5e0'))
# ---- 00b40670 : the text of HEAD without the switches that have left the headers
t=head('00b40670')
for d in ('CENGINEMAP_PEEKTHEMEID_ORIGINAL_PASS27','CENGINEWORLDMAP_GETMAP_ORIGINAL_PASS26','CENGINEMAP_GPENGINEWORLDMAP'):
    l='#define FABLE_RETAIL_%s\n'%d; assert t.count(l)==1; t=t.replace(l,'')
w('00b40670',t)
