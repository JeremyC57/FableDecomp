"""mk2.py STAGE : the C_USED_2 rows without a draft, edited from today's sources (functions named e_<row>)"""
import os,sys,re,glob
W=os.environ['W'].rstrip('/')+'/'; st=os.path.abspath(sys.argv[1]); only=sys.argv[2:]
def cut(t,a,b,new,incl_b=True):
    i=t.index(a); j=t.index(b,i); j+=len(b) if incl_b else 0
    return t[:i]+new+t[j:]
def rep(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
STL='#include "stlport/fable_containers.h"\n'
LONG='#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // push_back as its home 0x00485FF3\n'
VL=LONG+STL.rstrip('\n')+'   // vector<long>: _M_insert_overflow 0x00440990\n'
def e_007714b0(t): return cut(t,'#include <new>','#pragma auto_inline(on)\n',VL)
def e_00f37030(t): return cut(t,'#include <new>','#pragma auto_inline(on)\n',VL)
def e_00666b50(t):
    t=cut(t,'template <class T> FABLE_FORCEINLINE void Construct','#pragma auto_inline(on)\n',VL)
    t=rep(t,'#include <new>\nextern "C" void __cdecl free(void* block);      // 0x00BFEA14\n','')
    t=rep(t,'namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>\n','')
    return rep(t,'it = anims.first; it != anims.last;','it = anims.begin(); it != anims.end();')
def e_00f372b0(t):
    t=rep(t,'#include "engine/CPixelFormat.h"\n','#include "engine/CPixelFormat.h"\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // vector<CResourceEntry>: 0x00F385A0\n'+VL)
    t=cut(t,'inline void* operator new(unsigned int, void* where) { return where; }\n','};\n}\n','')
    return cut(t,'void* GrowVectorStorage_s7','#pragma auto_inline(on)\n','')
def e_0076a990(t):
    i=t.index('\n#')+1
    return t[:i]+'#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY   // 0x007698C0: the copy counts the target (SetPItem 0x00A01B90)\n'+t[i:]

CARR='''#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_PTRS
%s#include "stlport/fable_containers.h"
#include "engine/CArray.h"

#pragma auto_inline(off)
// CArray::DeallocateMemory: out of line in Fable.exe (%s), its body in view here
template<class T> __declspec(noinline) void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
#pragma auto_inline(on)
template<class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        temp.insert(temp.begin(), static_cast<const T*>(this->begin()), static_cast<const T*>(this->end()));
        DeallocateMemory();
        this->swap(temp);
    }
}
template void CArray<%s >::DeallocateUnusedMemory();
'''
def head(t): return re.match(r'(?://[^\n]*\n)+',t).group(0)
MB='#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22\n'
def e_009b5db0(t): return decl(head(t)+CARR%(MB,'0x009B4AE0','unsigned char'))
def e_009b6e00(t): return decl(head(t)+CARR%(MB,'0x009B4A90','unsigned long'))
def decl(x): return cut(x,'#pragma auto_inline(off)\n','#pragma auto_inline(on)\n','')
def e_009b7b10(t):
    x=head(t)+CARR%('#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD\n','0x009B5FB0','std::pair<unsigned long, unsigned long>')
    x=rep(x,'#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33\n','')
    return rep(x,'#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_PTRS\n','#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_CALL\n#define FABLE_RETAIL_STLP_BACK_INSERTER\n#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30\n#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26\n')
def e_00a43ff0(t): return head(t)+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CLIPSYNCDATABANKENTRY_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

template void std::vector<CLipSyncDataBankEntry>::resize(size_type);
'''
def e_008f71a0(t):
    t=cut(t,'inline void* operator new(unsigned int, void* __p) { return __p; }\n','    void clear() { erase(begin(), end()); }\n};\n}\n',STL)
    return t
def e_0077a350(t):
    return cut(t,'namespace std {\ntemplate <class T> inline const T& (max)','inline void* operator new(unsigned int, void* where) { return where; }\n',"""#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29                // the const lower_bound of _map.h
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY           // 0x004294E2
"""+LONG+'#include "stlport/fable_map.h"\n'+STL)
for n,f in sorted(globals().copy().items()):
    if n[:2]=='e_' and (not only or n[2:] in only):
        p=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%n[2:])[0]; o=st+'/'+p[len(W):]; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(f(open(p).read()))
