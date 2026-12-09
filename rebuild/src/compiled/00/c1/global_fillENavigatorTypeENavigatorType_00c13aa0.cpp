// std::fill<PKCRequest*>(PKCRequest**, PKCRequest**, PKCRequest* const&) -- store the value in every element of [first, last); the Dinkumware
//   vector helper called out of line (__fastcall: ecx = first, edx = last, [esp+4] = &value) by _Insert_n.
// Leaf: ??$fill@PAUPKCRequest@@@std@@YIXPAPAUPKCRequest@@0ABQAU1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13AA0. Was the made-up free ?fill_ENavigatorType (no enum is involved: the
//   elements are the 4-byte request pointers of a libpk worker-queue vector).
// DEF62 insn (2026-12-09, RN62-1 best-guess rule): element respelt to the landed descriptive libpk name PKCRequest, the element
//   of this queue chain (_Insert_n 0x00C14270): its worker thread pops vector<PKCRequest*> (PKCWorkerThread::ProcessNextRequest 0x00C26B20, erase 0x00C26BC0; ctor 0x00C26C10) and 0x00C26A60 PostRequest pushes a PKCRequest* through 0x00C26CD0.
//   The queue ctor hands this +0x18 vector to that thread at +0x1c. No PDB / RTTI / string names it (descriptive_names.tsv).
struct PKCRequest;
namespace std {
template<class T> void __fastcall fill(T* first, T* last, const T& value)
{
    for (; first != last; ++first)
        *first = value;
}
template void __fastcall fill<PKCRequest*>(PKCRequest** first, PKCRequest** last, PKCRequest* const& value);
}
