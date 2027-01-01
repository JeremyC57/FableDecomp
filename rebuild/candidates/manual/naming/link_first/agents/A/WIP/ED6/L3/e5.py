"""e5.py : vector<long> copy constructor 0x00514160 and its callers -> w/e5"""
import os,re
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/e5/'"))
T={}
def com(a,leaf):
    """the row's comment head without lines that speak of its local model"""
    return
L={a:[l for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv') if l.startswith(a+'\t')][0].split('\t')[1] for a in ('00518c00','00518c90','00afe4b0','00afe5c0')}
SEA='''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CArray.h"

class CStaticMapGenerationVisibiilityInfo {
public:
    struct CSeaBodyDesc {
        CCharString  Identifier;               // +0x0
        CArray<long> Maps;                     // +0x4
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc CSeaBodyDesc;

'''
T['00518c00']='''// std::__uninitialized_copy(CSeaBodyDesc* first, CSeaBodyDesc* last, CSeaBodyDesc* result, const __false_type&) -- copy a run of sea bodies (name and map list) into raw memory; returns the end of the copied run
// Leaf: '''+L['00518c00']+'''
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518C00, 142 bytes, `__fastcall`, `ret 8`.
// Callers: _M_insert_overflow 0x0051C110 (twice) and CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070.
// Calls: CCharString's copy constructor 0x0099EC30, malloc, memmove; the copy of Maps (vector<long>) is expanded.
// The containers come from the shared headers. CSeaBodyDesc (Ego_r.pdb: CCharString Identifier; CArray<long> Maps) stands here, because
// engine/CStaticMapGenerationVisibiilityInfo.h declares this function as a specialization that stands elsewhere.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
'''+SEA+'''template CSeaBodyDesc* FABLE_FASTCALL std::__uninitialized_copy<CSeaBodyDesc*, CSeaBodyDesc*>(CSeaBodyDesc*, CSeaBodyDesc*, CSeaBodyDesc*, const std::__false_type&);
'''
T['00518c90']='''// std::__uninitialized_fill_n(CSeaBodyDesc* first, unsigned int n, const CSeaBodyDesc& x, const __false_type&) -- put n copies of a sea body (name and map list) into raw memory; returns the end of the run
// Leaf: '''+L['00518c90']+'''
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518C90, 140 bytes, `__fastcall`, `ret 8`.
// Caller: _M_insert_overflow 0x0051C110.
// Calls: CCharString's copy constructor 0x0099EC30, malloc, memmove; the copy of Maps (vector<long>) is expanded.
// The containers come from the shared headers; CSeaBodyDesc as in 0x00518C00.
#define FABLE_RETAIL_GROUP_REMAP_PASS29   // the __fastcall form of __uninitialized_fill_n
'''+SEA+'''template CSeaBodyDesc* FABLE_FASTCALL std::__uninitialized_fill_n<CSeaBodyDesc*, unsigned int, CSeaBodyDesc>(CSeaBodyDesc*, unsigned int, const CSeaBodyDesc&, const std::__false_type&);
'''
T['00afe4b0']='''// std::__uninitialized_fill_n(CArray<long>* first, unsigned int n, const CArray<long>& x, const __false_type&) -- put n copies of a particle primitive list into raw memory; returns the end of the run
// Leaf: '''+L['00afe4b0']+'''
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE4B0, 127 bytes, `__fastcall`, `ret 8`.
// Callers: vector<CArray<long> >::_M_insert_overflow 0x00AFE6F0 and its fill insert.
// Calls: malloc, memmove; the copy of the vector is expanded.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"

template CArray<long>* FABLE_FASTCALL std::__uninitialized_fill_n<CArray<long>*, unsigned int, CArray<long> >(CArray<long>*, unsigned int, const CArray<long>&, const std::__false_type&);
'''
T['00afe5c0']='''// std::__uninitialized_copy(CArray<long>* first, CArray<long>* last, CArray<long>* result, const __false_type&) -- copy a run of particle primitive lists into raw memory; returns the end of the copied run
// Leaf: '''+L['00afe5c0']+'''
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE5C0, 115 bytes, `__fastcall`, `ret 8`.
// Callers: vector<CArray<long> >::_M_insert_overflow 0x00AFE6F0 (twice) and its fill insert.
// Calls: malloc, memmove; the copy of the vector is expanded.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"

template CArray<long>* FABLE_FASTCALL std::__uninitialized_copy<CArray<long>*, CArray<long>*>(CArray<long>*, CArray<long>*, CArray<long>*, const std::__false_type&);
'''
T['0051c110']='''// std::vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow(CSeaBodyDesc* position, const CSeaBodyDesc& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport 4.6: move the sea bodies to a larger block with fill_len copies of x at position
// Leaf: ?_M_insert_overflow@?$vector@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@V?$allocator@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@std@@@std@@IAEXPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@ABU34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051C110, 224 bytes, thiscall, `ret 14h`.
// Caller: push_back 0x0051C800.
// Calls: malloc, std::__uninitialized_copy 0x00518C00 (twice), CCharString's copy constructor 0x0099EC30 and vector<long>'s 0x00514160 (one new element),
// std::__uninitialized_fill_n 0x00518C90 (several), std::__destroy_aux 0x00519EB0, free.
// The containers come from the shared headers; CSeaBodyDesc as in 0x00518C00. Form: with the bodies of the three helpers in sight VC7.1 puts every empty
// tag into atend's place; with a declaration only (engine/CStaticMapGenerationVisibiilityInfo.h) one tag gets a word of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
'''+SEA+'''template void std::vector<CSeaBodyDesc>::_M_insert_overflow(CSeaBodyDesc*, const CSeaBodyDesc&, const std::__false_type&, unsigned int, bool);
'''
T['0051c800']='''// CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back(const CSeaBodyDesc& x) -- put a copy of x at the end, in place while there is room, else through _M_insert_overflow
// Leaf: ?push_back@?$CArray@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@@QAEXABUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051C800, 78 bytes, thiscall, `ret 4`.
// Calls: CCharString's copy constructor 0x0099EC30, vector<long>'s 0x00514160, vector<CSeaBodyDesc>::_M_insert_overflow 0x0051C110.
// Every class comes from the shared headers.
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"

template void CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back(const CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc&);
'''
for a,t in T.items(): wr(rd(a)[0],t)
open(D+'rows','w').write('\n'.join(T)+'\n')
