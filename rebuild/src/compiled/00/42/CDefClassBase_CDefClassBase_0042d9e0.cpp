// CDefClassBase::CDefClassBase() -- CResource base, the three status bits cleared, own vtable, no definition manager yet
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042D9E0, length 29 bytes.
// Leaf: ??0CDefClassBase@@AAE@XZ
// Callees: CResource::CResource @ 0x009FBEC0.
// Identity: the stored vtable 0x01230BCC is CDefClassBase's (rtti-vtables.tsv, slots 10.. = the landed
// CDefClassBase::GetInstantiationName 0x0042DA10 etc.); the manifest label "CPSCBase::CPSCBase" is propagated.
// Name (HP4, 2026-11-29; HP2 Q6 / RHP2-3, PROVEN): FableWin.pdb + Ego_d.pdb ??0CDefClassBase@@AAE@XZ, the private default ctor
//   (Ego_r.pdb has no copy: inline). The 8 landed CTOR_DECL callers (0x00F336F0, 0x00E54CA0, 0x00F33DC0, 0x00F34C30, 0x00F35430,
//   0x00F280E0, 0x00F263D0, 0x00F28850) already bind AAE here. Was the strong local-model self ??0CDefClassBase@@QAE@XZ.
// Header port (HP4): the body is the shared inline private CDefClassBase() of engine/CDefClassBase.h (opt-in
//   FABLE_RETAIL_DEF_CLASS_BASE_CTORS: PDefManager 0, the three flag bits cleared), so this object emits it as a pick-any COMDAT, as the
//   landed 0x00430370 already does (pk EQ here), instead of a strong copy. The local CResource / CDefPointeeBase / CDefClassBase models are gone.
// Fidelity: scaffolding, not retail: the ctor is private to CDefClassBase (friends CParentDefClassBase / CSubDefClassBase), so the
//   smallest out-of-line use is the landed 0x00430370 form: a never-instantiated novtable class derived from CParentDefClassBase whose
//   own constructor is compiled with inline expansion off. This object then emits ??0CParentDefClassBase@@QAE@XZ and
//   ??0CDefClassBase@@AAE@XZ as pick-any COMDATs. Internal to this TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PDCB_TYPED_MEMBERS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include <new>
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

namespace {
class __declspec(novtable) TDefClassBaseUse : public CParentDefClassBase {
public:
    TDefClassBaseUse();
};
#pragma inline_depth(0)
TDefClassBaseUse::TDefClassBaseUse()
{
}
#pragma inline_depth()
}
