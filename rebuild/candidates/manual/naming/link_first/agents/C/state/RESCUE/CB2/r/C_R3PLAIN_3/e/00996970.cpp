// <unattributed>::CallWithSelf(CTarget*, void*) -- target->Method(this, value)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00996970, oracle length 18 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated across byte-identical bodies and is NOT trusted;
// the class is modelled from the bytes only and the name below describes what the code does.
//
// Retail bytes:  mov eax,[esp+8] ; push eax ; push ecx ; mov ecx,[esp+0Ch] ; call Method_009964e0 ; ret 8
// The receiver hands itself and its second argument to a two-argument __fastcall method
// @ 0x009964E0 on its first argument.
class CDataOutputStream;
class CDataInputStream {
public:
    void CopyTo(CDataOutputStream& stream, unsigned long size);
};
class CDataOutputStream {
public:
    void CopyFrom(CDataInputStream& stream, unsigned long size);
};
void CDataOutputStream::CopyFrom(CDataInputStream& stream, unsigned long size)
{
    stream.CopyTo(*this, size);
}
