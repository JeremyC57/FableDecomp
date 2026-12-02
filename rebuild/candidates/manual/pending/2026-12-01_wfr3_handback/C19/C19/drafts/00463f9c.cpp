// GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<EWeaponClass>& out) -- read the count, resize, read every element
// Leaf: ??$GFSerialiseVectorBinaryIn@W4EWeaponClass@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4EWeaponClass@@V?$allocator@W4EWeaponClass@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00463F9C, 148 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`.
// Identity (proven): its only caller is CPersistContext::TransferBinary 0x00463F3C (load arm), which CMeleeCombatAbilityDef::Transfer 0x00463BFF applies to its member at +0x50: Ego_r.pdb CMeleeCombatAbilityDef::ValidWeaponClasses (+84, the only vector after the 61-byte CParentDefClassBase) is vector<EWeaponClass>; CCombatAbilityBlockDefBase::Transfer 0x00465C54 also calls it.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the count read's slow path), vector<EWeaponClass>::resize(n, const
//   EWeaponClass&) 0x00464093, CPersistTraits<EWeaponClass>::TransferBinaryIn 0x00464030.
// Shape (family M048, representative 0x00463F9C): the landed size-TU template (0x00469CB2) with an enum traits whose
//   DefaultVal is zero (`and dword ptr [ebp-10h],0`) and STLport's `resize(n, T())` temporary zeroed in its frame word.
// wfr3 C19 (u2): the local CMemoryDataInputStreamReader / std::vector / CPersistTraits<EWeaponClass> models are replaced by
//   engine/CMemoryDataInputStream.h (the count through the inline CDataInputStream::Read into its frame word, the landed 0x004675F6 template form;
//   the shared body's ReadSLONG -> ReadType -> Read chain beside the inline traits constructor left the size unfolded, 141 v 148 bytes),
//   stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: resize(n, x) out of line, 0x00464093; resize(n)
//   STLport's inline forwarder), engine/EWeaponClass.h and CPersistTraits.h (FABLE_RETAIL_CPERSISTTRAITS: the value-initialising
//   constructor; the call binds 0x00464030 ?TransferBinaryIn@?$CPersistTraits@W4EWeaponClass@@@@QAEXAAVCMemoryDataInputStream@@AAW4EWeaponClass@@@Z).
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/EWeaponClass.h"
#include "engine/CPersistTraits.h"

template <class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream& is, std::vector<T>& vec)
{
    CPersistTraits<T> traits;
    long count;
    is.Read(&count, sizeof(count));
    vec.resize(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryIn(is, vec[i]);
}

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<EWeaponClass>(CMemoryDataInputStream& is, std::vector<EWeaponClass>& vec);
