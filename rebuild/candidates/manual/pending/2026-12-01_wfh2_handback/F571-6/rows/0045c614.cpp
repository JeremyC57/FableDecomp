// Leaf: ??4CCreatureGenerationFamilyDef@@QAEAAV0@ABV0@@Z
// CCreatureGenerationFamilyDef::operator=(const CCreatureGenerationFamilyDef&) -- memberwise copy: CParentDefClassBase part, the Creatures vector, two dwords, the GenerationTypes vector; returns *this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045C614, length 57 bytes.
// Pragma: #pragma optimize("s", on), after the includes (F519-3) -- the def module is size-optimised (every copy goes through eax).
// Callees: CParentDefClassBase::operator= @ 0x00431ED0, vector<long>::operator= @ 0x00454886, vector<ECreatureGeneratorGenerateType>::operator= @ 0x0045C64D
// (manifest "CActiveFile::operator=" / "CActiveFile_AssignUndefinedVector4", propagated).
// Identity: Ego_r.pdb / FableWin.pdb ??4CCreatureGenerationFamilyDef@@QAEAAV0@ABV0@@Z. Slot 19 (Copy) of CCreatureGenerationFamilyDef's
// vtable 0x0123390C is the 5-byte `jmp 0x0045C614` right before this body (landed row 0x0045C60F).
// Shape: the compiler-style memberwise assignment written out: base part first (out of line), then each
// member in declaration order -- the vectors through their out-of-line operator=, the dwords as moves through eax.
// the last member's source address is formed with `add edi,50h` (edi is dead afterwards) and the
// +0x4c store sinks below it -- plain source order under optimize("s").
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in, included packed:
//   vtable 0x01230CBC, 0x39 bytes; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98, operator= 0x00431ED0).
//   The class is engine/CCreatureGenerationFamilyDef.h (its CParentDefClassBase include is guard-skipped): Creatures +0x3c,
//   DifficultyLevel +0x48, GeneratorObject +0x4c, GenerationTypes +0x50 (STLport 12-byte vectors). FABLE_RETAIL_STLP_VECTOR_ASSIGN makes
//   each vector operator= the out-of-line PDB instance; FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL declares this member.
#pragma pack(push, 1)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#pragma pack(pop)

#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL
#include "engine/CCreatureGenerationFamilyDef.h"
#pragma optimize("s", on)

CCreatureGenerationFamilyDef& CCreatureGenerationFamilyDef::operator=(const CCreatureGenerationFamilyDef& other)
{
    CParentDefClassBase::operator=(other);
    Creatures = other.Creatures;
    DifficultyLevel = other.DifficultyLevel;
    GeneratorObject = other.GeneratorObject;
    GenerationTypes = other.GenerationTypes;
    return *this;
}
