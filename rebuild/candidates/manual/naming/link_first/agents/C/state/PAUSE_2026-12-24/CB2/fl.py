import os,glob,subprocess,sys,re
L=os.environ['L']; p=glob.glob('rebuild/src/compiled/00/ba/*_00ba6240.cpp')[0]; o=open(p,'rb').read().decode('latin1'); nl='\r\n' if '\r\n' in o else '\n'
i=o.index('FABLE_FORCEINLINE void CRenderManagerCore::FlushRender()'); j=o.index('}'+nl+nl,i)+1
loop='''    for (long stage = 0; stage < TextureStagesInUse; ++stage) {
        if (CurrentlySelectedTextures[stage]) {
            CurrentlySelectedTextures[stage] = 0;
            PD3DDevice->SetTexture(stage, 0);
        }
    }
    TextureStagesInUse = 0;
}'''
H='FABLE_FORCEINLINE void CRenderManagerCore::FlushRender()\n{\n'
V={'v0':H+'    PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    PD3DDevice->SetIndices(0);\n'+loop,
'v1':H+'    HRESULT result = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    result = PD3DDevice->SetIndices(0);\n'+loop,
'v2':H+'    HRESULT result;\n    result = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    if (!(result >= 0)) { }\n    result = PD3DDevice->SetIndices(0);\n    if (!(result >= 0)) { }\n'+loop,
'v3':H+'    PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    PD3DDevice->SetIndices(0);\n'+loop.replace('            PD3DDevice->SetTexture(stage, 0);\n        }\n','            PD3DDevice->SetTexture(stage, 0);\n        } else {\n        }\n'),
'v4':H+'    HRESULT result = PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    result = PD3DDevice->SetIndices(0);\n    if (0) return;\n'+loop,
'v5':H+'    PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    PD3DDevice->SetIndices(0);\n    if (!0) {\n'+loop.replace('    TextureStagesInUse = 0;\n}','    }\n    TextureStagesInUse = 0;\n}')}
os.makedirs(L+'/flcmp',exist_ok=True)
try:
    for k in sys.argv[1:] or V:
        open(p,'wb').write((o[:i]+V[k].replace('\n',nl).replace('HRESULT','long')+o[j:]).encode('latin1'))
        for f in glob.glob(L+'/flcmp/*.new*'): os.remove(f)
        r=subprocess.run(['python3',L+'/tools/fnsame.py',L+'/flcmp','00ba6240'],capture_output=True,text=True).stdout.splitlines()
        print(k,r[0][:120] if r else 'none',len(r),flush=True); print('\n'.join(x[:140] for x in r[1:4]))
finally: open(p,'wb').write(o.encode('latin1'))
