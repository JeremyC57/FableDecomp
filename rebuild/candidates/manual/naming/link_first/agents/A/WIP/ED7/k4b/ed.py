"""ed.py : plain rewrites of the function's text with fewer named locals: the bytes of the function and the GetFrame copy"""
from sw import *
E={'scratch':[('    CGPUScratchBufferTextureManager& scratch = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();\n',''),('scratch.StartTextureUse','NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().StartTextureUse'),('scratch.EndTextureUse','NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager().EndTextureUse')],
'compressed_handle':[('    long compressed_handle = handles.second;\n',''),('StartTextureUse(compressed_handle)','StartTextureUse(handles.second)'),('EndTextureUse(compressed_handle)','EndTextureUse(handles.second)')],
'bank_index':[('    unsigned long bank_index = IntermediateBankFile.FindIndexBySymbol(name);\n    surface_cache.BankFileIndex = bank_index;\n','    surface_cache.BankFileIndex = IntermediateBankFile.FindIndexBySymbol(name);\n'),('    if (!bank_index) {','    if (!surface_cache.BankFileIndex) {')],
'layer_count':[('    unsigned long layer_count = morph.Blends.size();\n    CArray<CGraphicFrame> frames(layer_count);\n','    CArray<CGraphicFrame> frames(morph.Blends.size());\n'),('i < layer_count;','i < frames.Size();')],
'texture_index, morph_id':[('    long texture_index = morph.OriginalTextureIndex;\n    long morph_id = morph.MorphID;\n    std::pair<long, long> key(texture_index, morph_id);\n','    std::pair<long, long> key(morph.OriginalTextureIndex, morph.MorphID);\n'),('GFIntToCharString(texture_index)','GFIntToCharString(key.first)'),('GFIntToCharString(morph_id)','GFIntToCharString(key.second)')],
'morph in the loop':[('GetGraphicInfo(morph.Blends[i].TextureIndex)','GetGraphicInfo(surface_cache.GetCurrentMorph().Blends[i].TextureIndex)')],
'morph everywhere':[('    const CEngineTextureMorph& morph = surface_cache.GetCurrentMorph();\n',''),('morph.','surface_cache.GetCurrentMorph().'),('(morph,','(surface_cache.GetCurrentMorph(),')],
'layer_frame GetLoaded':[('(unsigned long)layer_frame->GetCurrentLoadedMipmapLevel() > mipmap_level','layer_frame->GetCurrentLoadedMipmapLevel() > (long)mipmap_level')],
'dimensions in the index':[('    unsigned long x = GFGetTopBit(dimensions.X) - GFGetTopBit(32);\n    unsigned long y = GFGetTopBit(dimensions.Y) - GFGetTopBit(32);\n',''),('AlphaTextureHandles[x][y] : OpaqueTextureHandles[x][y]','AlphaTextureHandles[GFGetTopBit(dimensions.X) - GFGetTopBit(32)][GFGetTopBit(dimensions.Y) - GFGetTopBit(32)] : OpaqueTextureHandles[GFGetTopBit(dimensions.X) - GFGetTopBit(32)][GFGetTopBit(dimensions.Y) - GFGetTopBit(32)]')],
'5 for GFGetTopBit(32)':[('GFGetTopBit(32)','5')],
'handles by reference':[('    std::pair<long, long> handles = alpha','    const std::pair<long, long>& handles = alpha')],
'it by reference of end':[('it != GeneratedMorphs.end() &&','GeneratedMorphs.end() != it &&')],
'info_frame':[('    const CGraphicInfoFrame* info_frame = NEngineInternal','    const CGraphicInfoFrame* const info_frame = NEngineInternal')]}
def app(x,*names):
    for n in names:
        for a,b in E[n]:
            if a not in x: return None
            x=x.replace(a,b)
    return x
if __name__=='__main__':
    import sys
    for n in (sys.argv[1:] or E): x=app(h,*n.split('+')); print(n,'|',run(ALL,'e',x) if x else 'text not found',flush=True)
