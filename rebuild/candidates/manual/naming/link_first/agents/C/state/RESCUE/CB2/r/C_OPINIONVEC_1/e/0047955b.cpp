// COpinionDeedReactionDef::~COpinionDeedReactionDef() -- the compiler-generated destructor: the Attitudes vector (+0x3C) is freed, then the base destructor
// Leaf: ??1COpinionDeedReactionDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047955B, thiscall, plain tail jump into CParentDefClassBase::~CParentDefClassBase 0x00430300; size-optimised TU.
// Identity: the landed 0x00479466 and 0x00479630 bind this name here (the class of vtable 0x012361DC) (RTTI .?AVCOpinionDeedReactionDef@@).
//   Ego_r.pdb and FableWin.pdb both list the destructor as compiler-generated (tpi_flags.py: [COMPGEN]). Retail stores no vftable of the class.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;
#pragma optimize("s", on)
template<> inline std::_Vector_base<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~_Vector_base() { if (_M_start != 0) _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }
template<> inline std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector() { std::_Destroy(this->_M_start, this->_M_finish); }
#pragma optimize("", on)

#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
void DestroyCOpinionDeedReactionDef(COpinionDeedReactionDef* object)
{
    object->COpinionDeedReactionDef::~COpinionDeedReactionDef();
}
}
