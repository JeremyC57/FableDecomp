// Leaf: ?TransferBinary_004e8997@CPersistContext@@QAEXPAUSValue@@@Z
#pragma optimize("s",on)
// CPersistContext::TransferBinary(T*) -- CheckCRC(\"\"), then GFSerialiseVectorBinaryOut<CDefIndex> @ 0x004E89C5 on the save stream in mode 2, else GFSerialiseVectorBinaryIn_CRGBColour @ 0x004E89F7 on the load stream
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E8997, oracle length 46 bytes.
// CX1c (2026-12-19): the save call binds the template instance GFSerialiseVectorBinaryOut<CDefIndex> (engine/CPersistContext.h's
//   declaration, the self of 0x004E89C5) instead of a free stand-in; the value is that vector (cast from the opaque SValue the row keeps).
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push offset "" ; mov esi,ecx ; call CPersistContext::CheckCRC ; mov eax,[esi+18h] ; mov edx,[value] ; dec eax ; dec eax ; je L ; mov ecx,[esi+28h] ; call GFSerialiseVectorBinaryOut<CDefIndex> ; jmp R ; L: mov ecx,[esi+24h] ; call GFSerialiseVectorBinaryIn_CRGBColour ; R: pop esi ; ret 4
// Persist transfer of one value: after the CRC check with the (empty) key the mode at +0x18
// selects the direction -- 2 (load) hands the load stream (+0x24) and the value to the
// `__fastcall` reader @ 0x004E89F7, anything else hands the save stream (+0x28) and the value to
// the `__fastcall` writer @ 0x004E89C5. The `dec/dec` sequence is the size-optimised lowering of
// the two-way switch on the mode (the lander's "s" pragma). Labels are propagated; the streams are modelled as opaque
// pointers. One of 24 bodies of this shape.
class CDataOutputStream;
class CMemoryDataInputStream;
struct SValue;

#include "stlport/fable_containers.h"
#include "rebuild_abi.h"
#include "engine/CDefIndex.h"
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);   // 0x004E89C5 for T = CDefIndex
template<> void __fastcall GFSerialiseVectorBinaryOut<CDefIndex>(CDataOutputStream& stream, std::vector<CDefIndex, std::allocator<CDefIndex> >& value);   // declared, not defined: the object references the retail instance
void __fastcall GFSerialiseVectorBinaryIn_CRGBColour_004e89f7(CMemoryDataInputStream* stream, SValue* value);   // 0x004E89F7

class CPersistContext { public:
    unsigned char _pad0[0x18];
    long m_mode;                           // +0x18 (EMode: 2 = save)
    unsigned char _pad1[8];
    CMemoryDataInputStream* m_pLoadStream; // +0x24
    CDataOutputStream* m_pSaveStream;      // +0x28
    protected: void CheckCRC(const char* name); public:       // 0x00404500
    void TransferBinary_004e8997(SValue* value);
};

void CPersistContext::TransferBinary_004e8997(SValue* value)
{
    CheckCRC("");
    switch (m_mode) {
    case 2:                                // load: the stream at +0x24
        GFSerialiseVectorBinaryIn_CRGBColour_004e89f7(m_pLoadStream, value);
        break;
    default:                               // save: the stream at +0x28
        GFSerialiseVectorBinaryOut<CDefIndex>(*m_pSaveStream, *reinterpret_cast<std::vector<CDefIndex>*>(value));
        break;
    }
}