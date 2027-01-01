from v8 import *
P='SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23'; B=mag(lod(H),None); hr=lambda t: fl(t,V['hr_sep'])
go('P+sqrtf',sw(B,[P,'MAGNITUDE_SQRTF'])); print(subprocess.run(['python3',M+'/dif.py',M+'/u_m/on/00ba5260.obj','?RenderMeshPrimitive@','0xba5260'],capture_output=True,text=True).stdout[:1200])
go('P+sqrtf+hr',sw(hr(B),[P,'MAGNITUDE_SQRTF'])); go('P+hr',sw(hr(B),[P])); go('P+sqrtf+dot',sw(B,[P,'MAGNITUDE_SQRTF','DOT_ORIGINAL_SCOPE_PASS23']))
