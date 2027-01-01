import os,re,glob,subprocess,sys
L=os.environ['L'];K=L+'/kit_C_STRONG_2A'; U=glob.glob(K+'/st/rebuild/src/compiled/00/ba/*_00ba5260.cpp')[0]; t=open(U,encoding='latin1').read()
def fn(name):
    m=[x for x in re.finditer(r'(?m)^[A-Za-z].*::%s\('%name,t) if ';' not in t[x.start():t.index('\n',x.start())]][0]; return m.start(),t.index('\n}\n',m.start())
V=[{ 'SetupFirstTextures':('BumpTextureStage != -1','BumpTextureStage != 0'),'RenderMeshPrimitiveBlocksIndexBuffer':('GetChangeFlags() & 2','GetChangeFlags() & 1'),'RenderMeshPrimitiveBlocksDegenerateTriangles':('if (block.GetDegenerateTriangles())','if (!block.GetDegenerateTriangles())'),
 'RenderMeshPrimitiveBlocks':('if (render_degenerate_triangles)','if (use_push_buffer)'),'SetupStaticBlocksBlankTextures':('c_block=1','c_block=2'),'GetDiffuseTexture':('failed=true','failed=false'),'GetBumpTexture':('mipmap_level,true,graphic_bank','mipmap_level,false,graphic_bank'),
 'GetReflectionTexture':('get_flags=1;','get_flags=17;'),'Get2DAlphaMaskTexture':('0x11 : 0','0x1 : 0'),'GetAppropriateMipmap':('255L','127L')},
{ 'SetupFirstTextures':('block->BumpTexture','block->DiffuseTexture'),'RenderMeshPrimitiveBlocksIndexBuffer':('block_info.GetStartIndex(), block_info.GetPrimitiveCount()','block_info.GetPrimitiveCount(), block_info.GetStartIndex()'),'RenderMeshPrimitiveBlocksDegenerateTriangles':('AttachTextureToStage(textureStages.BumpTextureStage, 0)','AttachTextureToStage(textureStages.BumpTextureStage + 1, 0)'),
 'RenderMeshPrimitiveBlocks':('    RenderMeshPrimitiveBlocksIndexBuffer(mesh_primitive, texture_stages);\n    if (render_degenerate_triangles)\n        RenderMeshPrimitiveBlocksDegenerateTriangles(mesh_primitive, texture_stages);','    if (render_degenerate_triangles)\n        RenderMeshPrimitiveBlocksDegenerateTriangles(mesh_primitive, texture_stages);\n    RenderMeshPrimitiveBlocksIndexBuffer(mesh_primitive, texture_stages);'),
 'SetupStaticBlocksBlankTextures':('TEXTURE_TYPE_BUMP','TEXTURE_TYPE_OPAQUE'),'GetDiffuseTexture':('GetBlockOnLoad() || block_on_load','GetBlockOnLoad() && block_on_load'),'GetBumpTexture':('GetBlockOnLoad() || block_on_load','GetBlockOnLoad()'),
 'GetReflectionTexture':('GetReflectionMapBankIndex','GetDiffuseMapBankIndex'),'Get2DAlphaMaskTexture':('GetSatRGBATexture','GetZeroRGBATexture'),'GetAppropriateMipmap':('distance - radius','distance + radius')}]
R={'SetupFirstTextures':'00b9d670','RenderMeshPrimitiveBlocksIndexBuffer':'00b9e5b0','RenderMeshPrimitiveBlocksDegenerateTriangles':'00b9e750','RenderMeshPrimitiveBlocks':'00ba1110','SetupStaticBlocksBlankTextures':'00ba4a40','GetDiffuseTexture':'00ba9360','GetBumpTexture':'00ba95d0','GetReflectionTexture':'00ba9830','Get2DAlphaMaskTexture':'00ba9a70','GetAppropriateMipmap':'00ba9cb0'}
for n,v in enumerate(V):
    x=t
    for f,(a,b) in v.items():
        t_=t; t=x; s,e=fn(f); t=t_; body=x[s:e]; assert a in body,(f,a); x=x[:s]+body.replace(a,b)+x[e:]
    d=K+'/w%d'%n; o=d+'/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+os.path.basename(U),'w',encoding='latin1',newline='').write(x)
    subprocess.run(['python3',L+'/kit_C_STRONG_1D/comp2.py',d,d+'/on','00ba5260'],env={**os.environ,'J7':'1'},capture_output=True); ob=d+'/on/00ba5260.obj'; assert os.path.exists(ob)
    r=subprocess.run(['python3',L+'/kit_C_STRONG_1B/rt.py',K]+[R[f]+'='+ob for f in v],capture_output=True,text=True).stdout
    print('variant',n+1,re.findall(r'(?m)^(00b\w+) (\w+)',r),flush=True)
