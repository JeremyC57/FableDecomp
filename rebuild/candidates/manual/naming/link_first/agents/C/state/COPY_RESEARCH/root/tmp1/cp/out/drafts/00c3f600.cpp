// CSalSwVoice::CSalSwVoice() -- the default constructor of CSalSwVoice, empty in the source: the CSalSwBaseVoice constructor (0x00C5B1A0), then the
//   class's vftable 0x012B5CD0
// Leaf: ??0CSalSwVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F600, 18 bytes:
//   push esi ; mov esi,ecx ; call ??0CSalSwBaseVoice (0x00C5B1A0) ; mov dword ptr [esi],offset ??_7CSalSwVoice@@6B@ ; mov eax,esi ; pop esi ; ret
// Retail references: none (no call, jump or data word names 0x00C3F600: the kept out-of-line copy of an inline member whose users,
//   ??0CSalSw2DVoice 0x00C3F760 and ??0CSalSw3DVoice 0x00C555E0, expand it).
// Name: one-source (GameCODA SDK 2.10). CODAApi.lib Release SalPlatform.obj / SalSw3DVoice.obj carry ??0CSalSwVoice@@QAE@XZ as an
//   18-byte COMDAT of the same 7 instructions (sdkcmp2: 0 structural, 0 layout differences; relocations ??0CSalSwBaseVoice,
//   ??_7CSalSwVoice@@6B@). No PDB set names it. Was the propagated stand-in ??0C3DAnimationUtil@@QAE@XZ (T3 nf370, released by
//   R-NFB25-4; NFB27 run u2a).
// The constructor is written out, empty and inline, behind FABLE_RETAIL_CSALSWVOICE_INLINE_CTOR (kit C_CTORBODY_1; the library's own record flags it as compiler-generated); 
//   the unit of ??0CSalSw2DVoice 0x00C3F760, included below, constructs a derived class and so emits it.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "../src/compiled/00/c3/CAIStateGroupBase_CAIStateGroupBase_00c3f760.cpp"

namespace {
// Fidelity: scaffolding, not retail. Slot 0 of the 2D voice's class table is the vector deleting destructor 0x00C3F6B0 (CSalPlatform::CreateSwVoices
// 0x00C3F800 has `new CSalSw2DVoice[n]`); VC7.1 emits that form only in a unit with an array new of the class, else the scalar form.
CSalSw2DVoice* CreateVoices(unsigned int count)
{
    return new CSalSw2DVoice[count];
}
}
