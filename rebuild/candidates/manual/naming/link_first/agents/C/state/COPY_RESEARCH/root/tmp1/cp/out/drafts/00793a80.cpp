// SIcicleRecord_00793a80::SIcicleRecord_00793a80(const SIcicleRecord_00793a80& other) -- copy a 0x18-byte record: the intelligent pointer at +0 (vtable 0x0123E7D8), the word at +8, the intelligent pointer at +0xc (vtable 0x01238C6C), the word at +0x14
// NF83 (round 7, q11021 / q11022 binder): the local CBaseIntelligentPointer-derived vtable stand-in(s) replaced by the shared
//   engine/CIntelligentPointer.h CIntelligentPointer<CThing> / <CThingCreatureBase> (vtables ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C,
//   ??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@ 0x0123E7D8).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00793A80, length 87 bytes.
// The chunk label "CIcicleData::CIcicleData" is propagated over several unrelated records; named by address. Shape: the intelligent-pointer copy = base constructor, vtable, `SetPItem(other.GetPItem())` (0x00A01B10 / 0x00A01B50 / 0x00A01B90); `this` in esi, `other` in edi, `mov eax,esi`, `ret 4`.
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
class CThing;
class CThingCreatureBase;
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_OWNER_POINTEE CThingCreatureBase       // its ??_G copy is the size body 0x004D6915; <CThing> stays speed (0x004A9710)
#include "engine/CIntelligentPointer_SizeOwner.inl"
struct SIcicleRecord_00793a80 {
    CIntelligentPointer<CThingCreatureBase> m_pointer0;           // +0x00
    long                      m_8;                 // +0x08
    CIntelligentPointer<CThing> m_pointerc;           // +0x0c
    long                      m_14;                // +0x14
    SIcicleRecord_00793a80(const SIcicleRecord_00793a80& other);
};

SIcicleRecord_00793a80::SIcicleRecord_00793a80(const SIcicleRecord_00793a80& other)
    : m_pointer0(other.m_pointer0), m_8(other.m_8), m_pointerc(other.m_pointerc), m_14(other.m_14)
{
}