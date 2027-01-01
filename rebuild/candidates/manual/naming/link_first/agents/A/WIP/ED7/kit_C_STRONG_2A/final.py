"""final.py : writes kit_C_STRONG_2A/st (unit + thin rows)"""
from v10 import *
K=L+'/kit_C_STRONG_2A'; ST=K+'/st'; UN='CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp'
def put(rel,t): p=ST+'/'+rel; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
def one(t,a,b): assert t.count(a)==1,(t.count(a),a[:80]); return t.replace(a,b)
t=sw(fl(mag(lod(H),None),V['hr_sep'].replace('long hr;','long hr;                                                             // HRESULT')),O)
t=one(t,'//   GetMagnitude 26i/66b (named squared sum, X Z Y), ','//   GetMagnitude 26i/66b, ')
t=one(t,'FABLE_FORCEINLINE void CRenderManagerCore::FlushRender()\n','// FableWin.pdb ?FlushRender@CRenderManagerCore@@QAEXXZ (0x02CABE80): one result variable for both device calls, SetStreamSource called directly.\nFABLE_FORCEINLINE void CRenderManagerCore::FlushRender()\n')
t=one(t,'FABLE_FORCEINLINE unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAppropriateLOD(','// FableWin.pdb ?GetAppropriateLOD@CEnginePrimitiveManagerMeshBase@@SIKPBVC3DMeshInfo@@MMM@Z (0x02E78E30): nearest distance, screen error, allowed\n//   error and the counter are its four locals; the local names are descriptive.\nFABLE_FORCEINLINE unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAppropriateLOD(')
t=one(t,'#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23\n','// The three C3DVector texts are those of FableWin.pdb: GetSquaredMagnitude 0x01907260, GetMagnitude 0x01B52910 (GFRoot), Dot 0x01D89990.\n#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23\n')
m=re.search(r'(?m)^// Translation unit: .*$',t); print(m.group(0))
t=t.replace(m.group(0),'''// Translation unit: this file is the retail TU Engine_Primitive_Manager_Static_Meshes.obj as far as it is rebuilt in one piece: SetupFirstTextures
//   0x00B9D670, RenderMeshPrimitiveBlocksIndexBuffer 0x00B9E5B0, RenderMeshPrimitiveBlocksDegenerateTriangles 0x00B9E750, RenderMeshPrimitiveBlocks
//   0x00BA1110, SetupRenderModeShadersAndConstants 0x00BA2350, SetupStaticBlocksNoMorph 0x00BA48F0, SetupStaticBlocksBlankTextures 0x00BA4A40,
//   SetupStaticBlocks 0x00BA50A0, RenderMeshPrimitive 0x00BA5260 and RenderPrimitiveToShadowBuffer 0x00BA6240 (the .cpp functions), and the inline
//   functions GetDiffuseTexture 0x00BA9360, GetBumpTexture 0x00BA95D0, GetReflectionTexture 0x00BA9830, Get2DAlphaMaskTexture 0x00BA9A70 and
//   GetAppropriateMipmap 0x00BA9CB0 of engine_primitive_manager_mesh_base_inline.hpp. The rows of the other fourteen addresses are thin rows that
//   include this file.''')
for z in ('MEMBERS','CLOTH','CLOTH2D','SETUPRENDERMODE'): t,n=re.subn(r'(?m)^#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_'+z+r'[ \t]*(//.*)?\n','',t); assert n==1,(z,n)
put('rebuild/src/compiled/00/ba/'+UN,t)
TH='// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.\n#include "../src/compiled/00/ba/'+UN+'"\n'
for a in '00ba48f0 00ba6240 00ba4a40 00b9e750 00b9e5b0 00b9d670 00ba1110 00ba9360 00ba95d0 00ba9830 00ba9a70 00ba9cb0'.split():
    g=glob.glob(W+'/rebuild/src/compiled/00/%s/*_%s.cpp'%(a[2:4],a))[0]; x=rd(g); h=[]
    if a=='00ba48f0': put(os.path.relpath(g,W),rd(glob.glob(M+'/src/*_00ba48f0.cpp')[0])); continue
    for l in x.split('\n'):
        if not l.startswith('//'): break
        h.append(l)
    y='\n'.join(h).replace('g_pRenderManagerCore','NEngineInternal::GPRenderManager')
    if a=='00ba6240':
        y=one(y,'masked lines. Their text below is the same text as the\n//   wfB3 TU file rebuild/candidates/manual/pending/2026-11-14_acctC_wfB3open/tu_00ba2350_00ba5260.cpp (with GetDiffuseTexture /\n//   GetBumpTexture / CGraphicInfoFrame::GetTexture as there); each grades RELOCATION_MATCH in this file (q.py at its own address).','masked lines. The unit has all of them.')
    if a=='00ba1110': y=one(y,'// Leaf: RenderMeshPrimitiveBlocks@\n','// Leaf: ?RenderMeshPrimitiveBlocks@CEnginePrimitiveManagerStaticMeshesBase@@SIXAAVC3DPrimitive2@@ABVC3DTextureStages@@_N2@Z\n')
    if a=='00ba9cb0': y=one(one(y,'// Flags: /d2inlT250\n',''),' Plain /O2 emits a call.',' The unit spells it FABLE_FORCEINLINE.')
    if a=='00b9e750':
        i=y.index(' No engine header exists for C3DPrimitive2,'); j=y.index('\n// Shape:',i); y=y[:i]+y[j:]
    put(os.path.relpath(g,W),y+'\n'+TH)
