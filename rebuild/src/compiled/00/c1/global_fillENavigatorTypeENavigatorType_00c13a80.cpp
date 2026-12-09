// std::fill<PKCStreamRequest*>(PKCStreamRequest**, PKCStreamRequest**, PKCStreamRequest* const&) -- store the value in every element of [first, last); the Dinkumware
//   vector helper called out of line (__fastcall: ecx = first, edx = last, [esp+4] = &value) by _Insert_n.
// Leaf: ??$fill@PAUPKCStreamRequest@@@std@@YIXPAPAUPKCStreamRequest@@0ABQAU1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13A80. Was the made-up free ?fill_ENavigatorType (no enum is involved: the
//   elements are the 4-byte request pointers of a libpk worker-queue vector).
// DEF62 insn (2026-12-09, RN62-1 best-guess rule): element respelt to the landed descriptive libpk name PKCStreamRequest, the element
//   of this queue chain (_Insert_n 0x00C14080): its worker thread pops vector<PKCStreamRequest*> (PKCStreamWorkerThread::ProcessNextRequest 0x00C26F80, erase 0x00C27020; ctor 0x00C27070) and 0x00C26EC0 PostRequest pushes a PKCStreamRequest* through 0x00C27130.
//   The queue ctor hands this +0x18 vector to that thread at +0x1c. No PDB / RTTI / string names it (descriptive_names.tsv).
struct PKCStreamRequest;
namespace std {
template<class T> void __fastcall fill(T* first, T* last, const T& value)
{
    for (; first != last; ++first)
        *first = value;
}
template void __fastcall fill<PKCStreamRequest*>(PKCStreamRequest** first, PKCStreamRequest** last, PKCStreamRequest* const& value);
}
