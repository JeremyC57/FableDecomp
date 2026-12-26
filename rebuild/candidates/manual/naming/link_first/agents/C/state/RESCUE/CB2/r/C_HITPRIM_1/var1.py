D='template<> float* __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&);\n'
B='template<> inline float* __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&) { return (float*)__copy_trivial(first, last, result); }\n'
M='#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22\n'
W='''template<class I, class O> inline O uninitialized_copy(I first, I last, O result)
{
    return __uninitialized_copy(first, last, result, __true_type());
}
'''
C='_M_finish = uninitialized_copy((const float*)x._M_start, (const float*)x._M_finish, _M_start);'
C2='_M_finish = __uninitialized_copy((const float*)x._M_start, (const float*)x._M_finish, _M_start, __true_type());'
V={'h1':[(D,B)],'h2':[(D,B),(W,''),(C,C2)],'h3':[(D,'')],'h4':[(D,''),(M,'')],'h5':[(D,''),(W,''),(C,C2)]}
