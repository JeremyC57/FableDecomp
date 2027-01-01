"""texts.py DIR : texts of C_CARRAY_1 from HEAD's (lanes/ED2/snap): three rows and engine/CArray.h"""
import os,sys
dst=sys.argv[1]
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D=dst+'/'"))
B='''// Inline-budget: the eleven switches below (shared headers) -- the helper copies of vector<long> and vector<CArray<long> > that resize brings in call each other, as in
// Fable.exe. The budget of this file's %s would expand them into each other, and then existing elements are moved word by word instead of through operator= 0x00454886.
#define FABLE_RETAIL_CARRAY_LONG_GROWTH
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // CArray<long> is assigned through 0x00454886
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE   // 0x00440F00, 0x00AFE7C0
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // 0x00440990, 0x00AFE6F0
#define FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED   // 0x00AFE6F0 expands the construction and calls the copy constructor 0x00514160
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // 0x00AFE5C0
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N   // 0x00AFE4B0
#define FABLE_RETAIL_STLP_FILL_NOINLINE   // 0x0043DF80, 0x00AFE660
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE   // 0x00AFE530
'''
for a,f in (('00afcc30','/d2inlT1537'),('00b03ca0','/d2inlT1537'),('00b1f200','/d2inlT1156')):
    p,t=rd(a); nl='\r\n' if '\r\n' in t else '\n'; i=t.index('#define'); wr(p,t[:i]+(B%f).replace('\n',nl)+t[i:])
h='include/engine/CArray.h'; t=open(R+h,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
k='#ifdef FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32\n// Both debug builds'; assert t.count(k)==1
t=t.replace(k,'''#ifdef FABLE_RETAIL_CARRAY_LONG_GROWTH
// Inline-budget: opt-in of the rows 0x00AFCC30, 0x00B03CA0 and 0x00B1F200, whose /d2inlT budget would expand these -- vector<CArray<long> > as the unit of 0x00AFE7C0 has it.
// resize 0x00AFE910 calls erase 0x00AF7910, _M_insert_overflow 0x00AFE6F0 calls _M_clear 0x00AFE6B0. Declarations only.
template<> CArray<long>* std::vector<CArray<long> >::erase(CArray<long>* first, CArray<long>* last);
template<> void std::vector<CArray<long> >::_M_clear();
// __uninitialized_copy 0x00AFE5C0 and __uninitialized_fill_n 0x00AFE4B0 expand the vector's copy constructor. _M_fill_insert and _M_insert_overflow
// call it (0x00514160) through the CArray<long> copy constructor below. This specialization only gives the compiler that choice and says nothing about
// the original text: it does what the general _Construct does, since CArray<long> is a vector<long> without members of its own.
template<> inline void std::_Construct(CArray<long>* p, const CArray<long>& v) { new(p) std::vector<long>(v); }
#endif
#if defined(FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32) || defined(FABLE_RETAIL_CARRAY_LONG_GROWTH)
// Both debug builds''')
os.makedirs(D+'rebuild/include/engine',exist_ok=True); open(D+'rebuild/'+h,'w',encoding='latin1',newline='').write(t.replace('\n',nl))
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n')
