// std::vector::_Xlen() const -- VC7.1 Dinkumware vector's length-overflow thrower: `throw length_error("vector<T> too long")` (the message becomes a std::string temporary, the logic_error base copies it into its _Str)
// Bounds: int3-after-noreturn row, landed against the N+1 span: int3-after-noreturn: every instruction matches (relocations masked); VC7.1 emits the 0xCC after the final `call _CxxThrowException` that the chunk cutter stripped, land against the N+1 span
// Leaf: ?_Xlen@?$vector@PAUPKCRequest_00c14630@@V?$allocator@PAUPKCRequest_00c14630@@@std@@@std@@QBEXXZ
// Flags: /EHsc /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), as the landed
//   libpk rows 0x00C28DC0 and 0x00C28E50.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C138F0, 112 bytes + the int3 after the noreturn call, __fastcall
//   (`this` unused), EH-framed (handler 0x012118B2).
// Identity: the libpk audio library uses VC7.1's own Dinkumware STL (MSVCP71 basic_string imports): the string
//   constructors are `??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z` (import 0x0143FF98) and
//   `...QAE@ABV01@@Z` (0x0143FFA0), the exception base constructor `??0exception@@QAE@XZ` (MSVCR71, 0x0143FFF8); the
//   logic_error / length_error vtables 0x012B263C / 0x012B2644 and the ThrowInfo 0x0136AA24 are this TU's. Callers: the
//   request vector's _Insert_n @ 0x00C14270 (the worker queue's request vector; `mov ecx,esi ; call` when the grown
//   size would pass max_size 0x3FFFFFFF) and 0x00C26AE5; the second element type's twin is @ 0x00C13840.
// Shape: EH state 0 = the message string, 1 = the exception base built (the logic_error vtable store), back to 0 with
//   the length_error vtable store before the throw; the string temporary lives at esp+0, the 0x28-byte length_error at
//   esp+0x1c.
// Label correction: the catalog's `StdVector_ThrowTooLongExceptionVariant` is descriptive; the PDB-style name is vector<T>::_Xlen.
#include <stdexcept>

namespace std {
template<class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    void _Xlen() const;
    _Ax _Alval;                                                          // +0x00
    _Ty* _Myfirst;                                                       // +0x04
    _Ty* _Mylast;                                                        // +0x08
    _Ty* _Myend;                                                         // +0x0c
};

template<class _Ty, class _Ax> void vector<_Ty, _Ax>::_Xlen() const
{
    throw length_error("vector<T> too long");
}
}

struct PKCRequest_00c14630;
template class std::vector<PKCRequest_00c14630*>;
