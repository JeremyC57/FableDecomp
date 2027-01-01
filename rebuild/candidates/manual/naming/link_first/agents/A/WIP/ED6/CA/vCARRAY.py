"""vCARRAY.py : wrong variants of C_CARRAY_1 (headers; each row's own object must fail its test)"""
C='stlport/fable_containers.h'; A='engine/CArray.h'; V=[]
def H(name,o,n,h):
    for a in ('00afcc30','00b03ca0','00b1f200'): V.append((a,name,o,n,h))
T='{ new(p) std::vector<long>(v); }\n#endif'
W='{ for (int i = 0; i < 3; ++i) ((long*)p)[i] = ((const long*)&v)[i]; }\n#endif'
H('_Construct copies the three words',T,W,A)
H('_Construct makes an empty list',T,'{ new(p) std::vector<long>(); }\n#endif',A)
K='template<> inline CArray<long>::CArray(const CArray<long>& source)\n    : std::vector<long>(source) {}'
H('the copy constructor makes an empty list',K,K.replace('(source) {}','() {}'),A)
M='                __copy_backward_ptrs(position,old_finish-n,old_finish,_IsPODType());\n                fill(position,position+n,x_copy);'
H('moved one place too few',M,M.replace('__copy_backward_ptrs(position,','__copy_backward_ptrs(position+1,'),C)
H('the last new one is not written',M,M.replace('position+n,x_copy','position+n-1,x_copy'),C)
H('memmove of the old ones',M,M.replace('__copy_backward_ptrs(position,old_finish-n,old_finish,_IsPODType())','memmove(position+n,position,(old_finish-n-position)*sizeof(_Tp))'),C)
N='        if(size_type(this->_M_end_of_storage._M_data-this->_M_finish)>=n) {\n            _Tp x_copy=x;\n            const size_type elems_after=this->_M_finish-position;'
H('does not grow when one is missing',N,N.replace('>=n','+1>=n'),C)
