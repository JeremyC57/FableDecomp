"""pdbtext.py : UpdateDiskCacheTexture written after FableWin.pdb (lines, locals, calls), with options that are tried one by one"""
import sys,itertools; from sw import h,ALL,run
a=h.index('bool CEngineSurfaceCompositionManager::UpdateDiskCacheTexture('); HEAD=h[:a]
def body(**o):
    g=o.get
    bi=g('bi'); ti=g('ti'); cm=g('cm'); cr=g('cr',cm); cg=g('cg',cm); ins='surface_cache.' ; cur='surface_cache.GetCurrentMorph()' if cm else 'morph'
    t='''bool CEngineSurfaceCompositionManager::UpdateDiskCacheTexture(CCompositeSurfaceCache& cache, unsigned long mipmap_level, bool is_bump)
{
    const CEngineTextureMorph& morph = cache.GetCurrentMorph();
'''+('''    CGraphicDataBank* graphic_bank = NEngineInternal::GPResourceManager->GetGraphicBank((EGraphicBankNo)0);
    const CGraphicInfoFrame* base_graphic_info = graphic_bank->PeekGraphic(morph.OriginalTextureIndex)->PeekInfoFrame(0);
    graphic_bank->FrameEnd();
''' if not g('gb') else '''    const CGraphicInfoFrame* base_graphic_info = NEngineInternal::GPResourceManager->GetGraphicBank((EGraphicBankNo)0)->PeekGraphic(morph.OriginalTextureIndex)->PeekInfoFrame(0);
    NEngineInternal::GPResourceManager->GetGraphicBank((EGraphicBankNo)0)->FrameEnd();
''')+'''    NEngineInternal::GPRenderManager->WaitWhileGPUIsBusy();
'''+({0:'''    std::pair<long, long> key(morph.OriginalTextureIndex, morph.MorphID);
    CCharString symbol = GFIntToCharString(key.first) + "-" + GFIntToCharString(key.second);
''',1:'''    long texture_index = morph.OriginalTextureIndex;
    long morph_id = morph.MorphID;
    std::pair<long, long> key(texture_index, morph_id);
    CCharString symbol = GFIntToCharString(texture_index) + "-" + GFIntToCharString(morph_id);
''',2:'''    long texture_index = morph.OriginalTextureIndex;
    std::pair<long, long> key(texture_index, morph.MorphID);
    CCharString symbol = GFIntToCharString(texture_index) + "-" + GFIntToCharString(key.second);
''',3:'''    long morph_id = morph.MorphID;
    std::pair<long, long> key(morph.OriginalTextureIndex, morph_id);
    CCharString symbol = GFIntToCharString(key.first) + "-" + GFIntToCharString(morph_id);
'''}[g('ti',0)])+('''    unsigned long bank_index = IntermediateBankFile.FindIndexBySymbol(symbol);
    cache.BankFileIndex = bank_index;
''' if bi else '''    cache.BankFileIndex = IntermediateBankFile.FindIndexBySymbol(symbol);
''')+'''    std::map<std::pair<long, long>, CEngineTextureMorph>::iterator found_morph = GeneratedMorphs.find(key);
    if (found_morph != GeneratedMorphs.end() && IsNearlyIdentical(%s, found_morph->second, DiskCacheTolerance))
        return false;
    if (%s == 0) {
        CCountedPointer<CGraphicBankStateBlock> state_block(new CGraphicBankStateBlock);
        state_block->GetDefault(*state_block);
        IntermediateBankFile.AddEntry(symbol, 0, "", state_block);
        cache.BankFileIndex = IntermediateBankFile.FindIndexBySymbol(symbol);
    }
    C2DExtentsI dimensions;
    GetDimensionsAndAdjustMipmapLevel(dimensions, base_graphic_info, mipmap_level);
    bool is_alpha = base_graphic_info->IsAlpha() && !is_bump;
'''%('cache.GetCurrentMorph()' if g('im') else 'morph','bank_index' if bi else 'cache.BankFileIndex')+('    long render_surface_texture_handle = 0;\n' if g('rh')==2 else '')+'''    CGPUScratchBufferTextureManager& manager = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();
    unsigned long index_x = GFGetTopBit(dimensions.X) - %s;
    unsigned long index_y = GFGetTopBit(dimensions.Y) - %s;
    std::pair<long, long> handles = is_alpha ? AlphaTextureHandles[index_x][index_y] : OpaqueTextureHandles[index_x][index_y];
    long texture_handle = handles.second;
'''%((g('five','5'),)*2)+{0:'',1:'    long render_surface_texture_handle = handles.first;\n',2:'    render_surface_texture_handle = handles.first;\n'}[g('rh',0)]+'''    CTexture* composed_texture = manager.StartTextureUse(texture_handle);
    unsigned long no_blends = morph.Blends.size();
    CArray<CGraphicFrame> graphic_list(no_blends);
    for (unsigned long c_blend = 0; c_blend < no_blends; ++c_blend) {
'''+('''        const CCompositeBlendDesc& blend = morph.Blends[c_blend];
        const CGraphicInfoFrame* graphic_info = GetGraphicInfo(blend.TextureIndex);
''' if g('bl') else '''        const CGraphicInfoFrame* graphic_info = GetGraphicInfo(morph.Blends[c_blend].TextureIndex);
''')+'''        if (!graphic_info->GetFrame(graphic_list[c_blend], mipmap_level, 0x19))
            return false;
        if ((unsigned long)graphic_info->GetCurrentLoadedMipmapLevel() > mipmap_level)
            return false;
    }
    RenderToTexture(*composed_texture, dimensions, is_alpha, is_bump, %s, graphic_list, %s);
    GeneratedMorphs[key] = %s;
    cache.MipmapLevel = mipmap_level;
    cache.TimeStamp = GFGetTime();
    NEngineInternal::GPRenderManager->WaitWhileGPUIsBusy();
    WriteTextureToBank(*composed_texture, IntermediateBankFile, cache.BankFileIndex, is_alpha);
    manager.EndTextureUse(texture_handle);
    return true;
}
'''%(('cache.GetCurrentMorph()' if cr else 'morph'),'render_surface_texture_handle' if g('rh') else 'handles.first','cache.GetCurrentMorph()' if cg else 'morph')
    return t
if __name__=='__main__':
    base=dict(bi=1,ti=1,cm=1); T=[('old text, 5 for GFGetTopBit(32)',dict(base,gb=1)),('+graphic_bank',base),('+blend',dict(base,bl=1)),('+graphic_bank, 32',dict(base,five='GFGetTopBit(32)')),('no bank_index',dict(ti=1,cm=1)),('no texture_index',dict(bi=1,cm=1)),('morph',dict(bi=1,ti=1)),('rh1',dict(base,rh=1)),('rh2',dict(base,rh=2)),('PDB text',dict(bl=1,rh=2)),('PDB text, rh0',dict(bl=1)),('PDB text+cm',dict(bl=1,rh=2,cm=1)),('PDB+bi',dict(bl=1,rh=2,bi=1)),('PDB+bi+cm',dict(bl=1,rh=2,bi=1,cm=1)),('PDB+ti+cm',dict(bl=1,rh=2,ti=1,cm=1)),('base all named',dict(base,bl=1,rh=2))]
    for n,o in T: print(n,'|',run(ALL,'pt',HEAD+body(**o)),flush=True)
