// class CThing ** __fastcall __find<class CThing **, class CThing *>(class CThing **, class CThing **, class CThing *const &, struct random_access_iterator_tag const &)
// Leaf: ??$__find@PAPAVCThing@@PAV1@@@YIPAPAVCThing@@PAPAV0@0ABQAV0@ABUrandom_access_iterator_tag@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F7970; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x007F7750 (CTCActivationReceptorBase::RemoveTrigger) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Find_007f7970@@YIPAJPAJ0ABJUCIteratorTag@@@Z.
// Model: the caller 0x007F7750's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int size);
class CThing;
struct random_access_iterator_tag {
    random_access_iterator_tag() { }
};
#pragma auto_inline(off)
template <class _RandomAccessIter, class _Tp>
__declspec(noinline) _RandomAccessIter __fastcall __find(_RandomAccessIter first, _RandomAccessIter last, const _Tp& val,
                                                         const random_access_iterator_tag&)    
{
    long trip_count = (last - first) >> 2;
    for (; trip_count > 0; --trip_count) {
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == val) return first;
        ++first;
    case 2:
        if (*first == val) return first;
        ++first;
    case 1:
        if (*first == val) return first;
    case 0:
    default:
        return last;
    }
}
#pragma auto_inline(on)
inline CThing** find(CThing** first, CThing** last, CThing* const& val)
{
    return __find(first, last, val, random_access_iterator_tag());
}
inline CThing** remove_copy(CThing** first, CThing** last, CThing** result, CThing* const& val)
{
    for (; first != last; ++first)
        if (!(*first == val)) {
            *result = *first;
            ++result;
        }
    return result;
}
inline CThing** remove(CThing** first, CThing** last, CThing* const& val)
{
    first = find(first, last, val);
    CThing** i = first;
    return first == last ? first : remove_copy(++i, last, first, val);
}
inline CThing** __copy_trivial(CThing** first, CThing** last, CThing** result)
{
    return (last == first) ? result
        : (CThing**)((char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first));
}
struct CThingVector {                                            
    CThing** _M_start;
    CThing** _M_finish;
    CThing** _M_end_of_storage;
    CThing** begin() { return _M_start; }
    CThing** end() { return _M_finish; }
    CThing** erase(CThing** first, CThing** last)
    {
        CThing** i = __copy_trivial(last, _M_finish, first);
        _M_finish = i;
        return first;
    }
};
class CTCActivationTrigger {
public:
    virtual void v00();
    CThing* ParentThing;                                         
    CThing* GetParentThing() const { return ParentThing; }       
};
class CTCActivationReceptorBase {
public:
    virtual void v00();
    CThing*       ParentThing;                                   
    unsigned char _pad08[4];                                     
    bool          Activated;                                     
    CThingVector  Triggers;                                      
    void RemoveTrigger(CTCActivationTrigger& trigger);
};
template CThing ** __fastcall __find<CThing **, CThing *>(CThing **, CThing **, CThing *const &, random_access_iterator_tag const &);
