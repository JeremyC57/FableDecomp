exec(open('b1.py').read().split("IP=")[0])
import glob
def ro(r):
    "the staged text"
    return open(glob.glob('SCRATCH/lanes/CD2/x24/st.orig/rebuild/src/compiled/00/*/*_%s.cpp'%r)[0],encoding='latin-1',newline='').read().replace('\r\n','\n')
def R(r,*L):
    t=rd(r)
    for a,b in L: assert t.count(a)==1,(r,t.count(a),a[:80]); t=t.replace(a,b)
    wr(r,t)
if __name__=='__main__':
    R('00477428',('// std::vector<void*>::vector(const vector& x) -- STLport copy constructor of a pointer vector: base-construct with x.size() elements, then trivially copy x\'s range','// std::vector<float>::vector(const vector& x) -- STLport copy constructor: base-construct with x.size() elements, then trivially copy x\'s range'),
     ('_Vector_base<T*>::_Vector_base(size_t n, const allocator&) @ 0x00450E3A','_Vector_base<float>::_Vector_base(size_t n, const allocator&) @ 0x00450E3A'),
     ('''// Label correction: the catalog's "lua_stackspace" is propagated; this is the STLport copy constructor shared
// (COMDAT-folded) by every vector of pointers -- five callers (0x0047740C, 0x0067BCA8, 0x0067BF98, 0x0067C308,
// 0x006B5D05).
''','''// Element: float (four-byte trivial copy): the caller 0x004773F1 copies CEngineLocalDetailLayerDef::SpacingFromLayer, which Ego_r.pdb types vector<float>.
'''),
     ('void** __fastcall __uninitialized_copy(void* const* __first, void* const* __last, void** __result,\n                                       const __true_type&);                                 // 0x0045EFE5\nFABLE_FORCEINLINE void** uninitialized_copy(void* const* __first, void* const* __last, void** __result)\n',
      'template <class _InputIter, class _ForwardIter>\n_ForwardIter FABLE_FASTCALL __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);   // 0x0045EFE5\ntemplate <class _InputIter, class _ForwardIter>\nFABLE_FORCEINLINE _ForwardIter uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result)\n'),
     ('template class vector<void*>;','template vector<float>::vector(const vector<float>&);'))
