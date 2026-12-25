# comments of C_SHADERTAB_1 that no longer hold; runs on in/C_SHADERTAB_1/src (copy of in/O_SHADER/src)
O='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_SHADERTAB_1/src/'
C={
'0098abf0':[("BoneMatrices +0x3DC. engine/CSimpleMemoryPool.h models the vptr as a plain pointer, so the pool is modelled locally as a\n//   CBaseClassNonCopyable with an inline destructor.","BoneMatrices +0x3DC. The pixel shader is that of engine/CPixelShader.h; the pool stays a local\n//   CBaseClassNonCopyable with an inline destructor.")],
'009c2fd0':[(" CShaderDataBank.h (0x13C STLport-sized vs retail 0x128 here) and CVertexShader.h are\n//   flat records (vptr as data), so the polymorphic chain is modelled locally."," CShaderDataBank.h (0x13C STLport-sized vs retail 0x128 here) are\n//   flat records (vptr as data), so these two are modelled locally; the vertex shader is that of engine/CVertexShader.h.")],
'00b6bb10':[("Data} (engine/CVertexShader.h is a flattened data-only record, so the polymorphic copy needs\n//   this local virtual view, as the landed CVertexShader ctor 0x00A63020); the copy constructor","Data}, on engine/CVertexShader.h; the copy constructor")],
'00b6c5d0':[("// engine/CVertexShader.h is a flattened data-only record (no virtuals), so the polymorphic class is modelled locally as in\n//   the landed 0x00B6CBD0 / 0x00B6C120 / 0x00B6B540 rows.\n","")],
'00b6cbd0':[("vtable 0x0129B3D0 -- engine/CVertexShader.h is data-only, so the\n//   virtual class is modelled locally as in the landed 0x00BBA480.","vtable 0x0129B3D0, on engine/CVertexShader.h.")],
'00ba8c70':[("the header keeps every shader opaque, so the shader classes are modelled locally as in the\n//   landed ~CEnginePrimitiveManagerParticleDecalGroup 0x00BB99A0.","the header keeps every shader opaque, so the manager is modelled locally with the\n//   shaders of engine/CVertexShader.h and engine/CPixelShader.h.")],
'00bb99a0':[("so the member classes are modelled locally exactly as the landed sibling\n//   ~CEnginePrimitiveManagerParticleSpriteGroup 0x00BC2280 does.","so the manager is modelled locally with the member classes of the shared headers, as in the\n//   sibling ~CEnginePrimitiveManagerParticleSpriteGroup 0x00BC2280.")],
'00bc2280':[("Modelled locally with the real member classes.","The manager is modelled locally with the member classes of the shared headers.")],
'00bd9ed0':[("// Layout (local model; the engine header flattens both bases into `__vftable` + pad and keeps the list arrays opaque):","// Layout (engine/CEngineLandscapeMemoryManager.h, both bases with their class tables):")],
'00be5e70':[("engine/CLandscapeBackgroundPatch.h has the PDB members but flattens the vptr into a data word (and its EdgeStrips is an\n//   opaque byte array), so the class is modelled locally with the same offsets and a virtual destructor; the PDB parameters are","engine/CLandscapeBackgroundPatch.h; the PDB parameters are")],
'00be5fa0':[("// Leaf: ??0CLandscapeBackgroundPatch\n","// Leaf: ??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@@Z\n"),(" offsets (they agree with retail), modelled locally with the same member names because the\n// generated header's `void* __vftable` cannot carry the virtuals (same choice as the landed dtor 0x00BE6090).","."),(" (labelled CManagedTextureData)","")],
}
for r,P in C.items():
    t=open(O+r+'.cpp').read()
    for a,b in P:
        assert t.count(a)==1,(r,a[:60],t.count(a)); t=t.replace(a,b)
    open(O+r+'.cpp','w').write(t)
for r,n in(('009e1690','??0CVertexShaderConstantLayoutEmpty@@QAE@XZ'),('009e27e0','??0CVertexBufferBase@@IAE@XZ'),('00bdaf80','??0CShaderConstantRange@@QAE@JK@Z')):
    t=open(O+r+'.cpp').read(); i=t.index('\n')+1; assert '// Leaf' not in t; open(O+r+'.cpp','w').write(t[:i]+'// Leaf: '+n+'\n'+t[i:])
