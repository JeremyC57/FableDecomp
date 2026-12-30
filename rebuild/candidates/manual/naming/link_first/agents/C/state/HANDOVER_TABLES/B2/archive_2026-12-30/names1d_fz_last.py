"""fz.py : units of one source file (6b: a strong home may have no pick-any copy beside it). lib_bank_file.cpp: 0x009CC640 with the six sort functions that expand it, 0x009CC350 with GetTotalDataSize 0x009CC450; 0x009F99C0 compiler-written in the unit of 0x009F9B30. Runs after fy.py"""
from hx import *
TC='typedef CBankFile::CompareDataOffset TComp;\n'
inc=lambda a:'#include "../%s"\n'%src(a)[len('rebuild/'):]
HD='CBANKFILE_FILENAMEINDICES CBANKFILE_PACKRUNTIMEDATA CBANKFILE_ENTRYDATA_INLINE CBANKFILE_COMPAREDATAOFFSET_ONE '
T('009cc640',d(HD+'STLP_VECTOR STLP_MAP CCHARSTRING STLP_SORT_INTERNALS STLP_UNGUARDED_LINEAR_INSERT_BODY STLP_INSERTION_SORT_BODY MINION_SORT_POINTER_TRAITS_PASS31 STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22 STLP_PARTIAL_SORT_BODY STLP_PARTIAL_SORT_INLINE_MAKE_HEAP STLP_HEAP STLP_ADJUST_HEAP_BODY STLP_ASTAR_PUSHHEAP_PASS23 STLP_ASTAR_REAL_PUSH_HEAP_PASS23')+i('CBankFile stlport/fable_containers.h')+'''
// One source file, as in retail (lib_bank_file.cpp 2167-2169 in FableWin.pdb): the call operator, then the sort functions of InitBlockOrder that expand it.
bool CBankFile::CompareDataOffset::operator()(unsigned long a, unsigned long b)
{
    return BankFile->GetEntryDataOffset(a) < BankFile->GetEntryDataOffset(b);
}

'''+TC+'''template unsigned long* FABLE_STLP_FASTCALL std::__unguarded_partition(unsigned long*, unsigned long*, unsigned long, TComp);            // 0x009D2ED0
template void FABLE_STLP_FASTCALL std::__unguarded_linear_insert(unsigned long*, unsigned long, TComp);                                  // 0x009D2FC0
template void std::__push_heap(unsigned long*, int, int, unsigned long, TComp);                                                          // 0x009D3040
template void std::__adjust_heap(unsigned long*, int, int, unsigned long, TComp);                                                        // 0x009D3750
template void __fastcall std::__insertion_sort(unsigned long*, unsigned long*, TComp);                                                   // 0x009D3B90
template void __fastcall std::__partial_sort(unsigned long*, unsigned long*, unsigned long*, unsigned long*, TComp);                     // 0x009D4620
''')
for a in ('009d2ed0','009d2fc0','009d3040','009d3750','009d3b90','009d4620'): T(a,'// Written out by the unit of 0x009CC640.\n'+inc('009cc640'))
E('009cc350',('#define FABLE_RETAIL_CBANKFILE_GETMAXENTRYINDEX_ONE\n','#define FABLE_RETAIL_CBANKFILE_GETMAXENTRYINDEX_ONE\n#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA\n#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE\n#define FABLE_RETAIL_CBANKFILE_TOTALDATASIZE_ONE\n'))
put('009cc350',text(ST+src('009cc350')).rstrip('\n')+'''

// 0x009CC450, its own row; same source file, EntryExists expanded.
unsigned long CBankFile::GetTotalDataSize() const
{
    unsigned long total = 0;
    for (unsigned long index = 0; index < Size; ++index)
        if (EntryExists(index))
            total += GetEntryDataSize(index);
    return total;
}
''')
T('009cc450','// Stands in the file of 0x009CC350 (lib_bank_file.cpp).\n'+inc('009cc350'))
T('009f99c0','// The compiler writes it (FableWin.pdb: no source line); the unit of 0x009F9B30 writes it out.\n'+inc('009f9b30'))
# second pass (coordinator's reading): four comment cures as in w/coord, 008d87c0 +0x30 is CCharString::NullChar (TEXT_SITE.tsv)
E('009a60d0',(re.compile(r'private:\n    #\n?public:\n'),''),head=False) if re.search(r'private:\n    #\npublic:\n',text(ST+src('009a60d0')).replace('\r\n','\n')) else None
E('008d87c0',('    const char* GetPString() const { return m_pData == 0 ? "" : m_pData->m_pData; }\n','    const char* GetPString() const { return m_pData == 0 ? &NullChar : m_pData->m_pData; }\nprotected:\n    static const char NullChar;                        // 0x0129AAF4\n'),('"" @ 0x0129AAF4 for a null string','CCharString::NullChar @ 0x0129AAF4 for a null string'),head=False)
# 00ba95d0 on the shared headers, as its landed sibling 0x00BA9830
T('00ba95d0',HB('00ba9830')+'''namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

const CTexture* CEnginePrimitiveManagerMeshBase::GetBumpTexture(const C3DMeshMaterial* material, CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >* surfaces, unsigned long mipmap_level, bool& failed, const CGraphicDataBank* graphic_bank, const bool block_on_load)
{
    const CTexture* texture;
    long graphic_index = material->GetBumpMapBankIndex();
    if (graphic_index == 0)
        return graphic_bank->GetBlankTexture(CGraphicDataBank::TEXTURE_TYPE_BUMP);
    if (surfaces) {
        const CTexture* composed = GetComposedTexture(graphic_index, *surfaces, mipmap_level, true, graphic_bank);
        if (composed)
            return composed;
    }
    const CGraphicInfoFrame* frame_info = graphic_bank->PeekGraphicInfoFrame(graphic_index, 0);
    unsigned long get_flags = 0;
    if (NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || block_on_load)
        get_flags = 0x11;
    if (frame_info->GetTexture(&texture, mipmap_level, get_flags))
        return texture;
    return frame_info->GetBlankTexture();
}
''',drop=('Shape:','size computation','the call), `if (surfaces)','per row because'))
E('00ba95d0',(re.compile(r'unsigned long mipmap, bool& preloading, const CGraphicDataBank\* bank, bool force\) --'),'unsigned long mipmap_level, bool& failed, const CGraphicDataBank* graphic_bank, const bool block_on_load) --'),('mipmap, preloading, bank, force\n','mipmap_level, failed, graphic_bank,\n'),('//   on the stack; `ret 10h`); `preloading` is not read.','//   block_on_load on the stack; `ret 10h`); `failed` is not read.'),('CGraphicDataBank::GetBlankTexture(ETextureType) 0x009FD150 (type 4)','CGraphicDataBank::GetBlankTexture(ETextureType) 0x009FD150 (TEXTURE_TYPE_BUMP)'),('global 0x01436E80 (((CEnginePrimitiveRendererSharedData*)NEngineInternal::GPPrimitiveRenderer), BlockOnLoad +4).','NEngineInternal::GPPrimitiveRenderer 0x01436E80 (inline GetBlockOnLoad, +4).\n// Shape: shared headers with the opt-ins of the landed sibling GetReflectionTexture 0x00BA9830; the flags are 0x11 here, and the composed texture goes first.'),head=False)
# third pass (account A, 30 Dec): the used copy of ??_GCTCNoiseDef in 0x00749810 equals its home 0x0044F71B with the size mode of the landed 0x0045C5F6 round engine/CTCNoiseDef.h alone
E('00749810',('#define FABLE_RETAIL_HEARING\n','#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR\n#define FABLE_RETAIL_HEARING\n'),('#include "engine/CTCNoise.h"\n','''#include "engine/CDefClassBase.h"
#include "engine/CSubDefClassBase.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CTCNoiseDef.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CTCNoise.h"
'''))
E('009b02e0',('#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n',''),head=False)   # no effect in this object (measured, 30 Dec)
