from v7 import *
hdr('sq',X['sq']); D='#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_NAMED_SQUARED\n'
def sw(t,names): i=t.index('#include "engine/'); return t[:i]+''.join('#define FABLE_RETAIL_C3DVECTOR_%s\n'%n for n in names)+t[i:]
def go(tag,t): print(tag,unit('m',t),subprocess.run(['python3',M+'/dif.py',M+'/u_m/on/00ba5260.obj','?RenderPrimitiveToShadowBuffer','0xba6240'],capture_output=True,text=True).stdout.split('\n')[0][:40],flush=True)
if __name__=='__main__':
    B=mag(lod(H),None)
    for n in (['SQUAREDMAGNITUDE_XYZ'],['SQUAREDMAGNITUDE_ZYX'],['SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23'],['MAGNITUDE_SQUARED_LOCAL'],['MAGNITUDE_SQUARED_LOCAL','SQUAREDMAGNITUDE_XYZ'],['MAGNITUDE_SQUARED_LOCAL','SQUAREDMAGNITUDE_ZYX'],['MAGNITUDE_NAMED_SQUARED','SQUAREDMAGNITUDE_XYZ']): go(n,sw(B,n))
