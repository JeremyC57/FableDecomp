"""pr.py : probes, not candidates: one statement of the function taken out; which way round the address of blends[i] is then ([ecx+eax] = Fable.exe)"""
from sw import *; import sys
sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs
def sib(text,s=ALL,n='p'):
    open(T+n+'.cpp','w').write(text[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in s)+text[i:]); e=subprocess.run(['bash',K+'/cc.sh',T+n+'.cpp',T+n+'.obj'],capture_output=True,text=True).stdout
    if e.strip(): return e.strip()[-120:]
    F=funcs(T+n+'.obj'); b=bytes(F[[q for q in F if 'UpdateDiskCacheTexture' in q][0]][1]); j=b.find(b'\x83\xc0\x20\x8b\x40\x08'); return '%d %s'%(len(b),b[j+6:j+9].hex()+(' RETAIL' if b[j+6:j+9]==b'\x8b\x14\x01' else ' ours' if b[j+6:j+9]==b'\x8b\x14\x08' else ' ?') if j>=0 else 'no place')
if __name__=='__main__':
    L0='''    NEngineInternal::GPResourceManager->GetGraphicBank((EGraphicBankNo)0)->FrameEnd();
    GeneratedMorphs[key] = surface_cache.GetCurrentMorph();
    surface_cache.TimeStamp = GFGetTime();
    WriteTextureToBank(*compressed_texture, IntermediateBankFile, surface_cache.BankFileIndex, alpha);
    scratch.EndTextureUse(compressed_handle);
    RenderToTexture(*compressed_texture, dimensions, alpha, is_bump, surface_cache.GetCurrentMorph(), frames, handles.first);
        if ((unsigned long)layer_frame->GetCurrentLoadedMipmapLevel() > mipmap_level)
            return false;
    surface_cache.MipmapLevel = mipmap_level;'''.split('\n')
    L0[6:8]=['\n'.join(L0[6:8])]
    for l in L0: assert h.count(l+'\n')==1,l; print(l.strip()[:60],'|',sib(h.replace(l+'\n','')),flush=True)
    a=h.index('    if (!bank_index) {\n'); b=h.index('    C2DExtentsI dimensions;\n    Get'); print('the if (!bank_index) block |',sib(h[:a]+h[b:]),flush=True)
    a=h.index('    if (it != GeneratedMorphs.end()'); b=h.index('    if (!bank_index) {\n'); print('the IsNearlyIdentical test |',sib(h[:a]+h[b:]),flush=True)
