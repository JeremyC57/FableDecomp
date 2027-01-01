import os,re,glob,subprocess,sys
L=os.environ['L'];K=L+'/kit_C_STRONG_2A'; U=glob.glob(K+'/st/rebuild/src/compiled/00/ba/*_00ba5260.cpp')[0]; t=open(U,encoding='latin1').read()
def fn(name):
    m=[x for x in re.finditer(r'(?m)^[A-Za-z].*::%s\('%name,t) if ';' not in t[x.start():t.index('\n',x.start())]][0]; return m.start(),t.index('\n}\n',m.start())
V=[{'SetupStaticBlocksNoMorph':('mesh_prim.SetRecordedFrame(-1);\n','\n'),'SetupStaticBlocks':('c_block=1','c_block=2')},{'SetupStaticBlocksNoMorph':('else failed=true;','else ;'),'SetupStaticBlocks':('(block_info.GetChangeFlags()&2)&&stages.BumpTextureStage!=-1','stages.BumpTextureStage!=-1')}]
R={'SetupStaticBlocksNoMorph':'00ba48f0','SetupStaticBlocks':'00ba50a0','SetupFirstTextures':'00b9d670','RenderMeshPrimitiveBlocksIndexBuffer':'00b9e5b0','RenderMeshPrimitiveBlocksDegenerateTriangles':'00b9e750','RenderMeshPrimitiveBlocks':'00ba1110','SetupStaticBlocksBlankTextures':'00ba4a40','GetDiffuseTexture':'00ba9360','GetBumpTexture':'00ba95d0','GetReflectionTexture':'00ba9830','Get2DAlphaMaskTexture':'00ba9a70','GetAppropriateMipmap':'00ba9cb0'}
for n,v in enumerate(V):
    x=t
    for f,(a,b) in v.items():
        t_=t; t=x; s,e=fn(f); t=t_; body=x[s:e]; assert a in body,(f,a); x=x[:s]+body.replace(a,b)+x[e:]
    d=K+'/w1%d'%n; o=d+'/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+os.path.basename(U),'w',encoding='latin1',newline='').write(x)
    subprocess.run(['python3',L+'/kit_C_STRONG_1D/comp2.py',d,d+'/on','00ba5260'],env={**os.environ,'J7':'1'},capture_output=True); ob=d+'/on/00ba5260.obj'; assert os.path.exists(ob)
    r=subprocess.run(['python3',L+'/kit_C_STRONG_1B/rt.py',K]+[R[f]+'='+ob for f in v],capture_output=True,text=True).stdout
    print('variant',n+1,re.findall(r'(?m)^(00b\w+) (\w+)',r),flush=True)

    for f,(a,b) in v.items(): open(K+'/variants4.tsv','a').write('%s\t%s -> %s\t%s\n'%(R[f],a.strip(),b.strip() or '(nothing)','FAIL (rejected)' if re.search(R[f]+' (?!PASS)\w+',r) else 'NOT REJECTED'))
