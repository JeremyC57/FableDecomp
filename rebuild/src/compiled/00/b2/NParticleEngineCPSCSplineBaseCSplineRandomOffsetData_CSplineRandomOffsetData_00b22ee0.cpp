// NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::~CSplineRandomOffsetData() -- the compiler-generated destructor: the two offset
//   CArrays and both splines' control-point CArrays free their buffers, in reverse member order
// Leaf: ??1CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@XZ
// Retail: Fable.exe @ 0x00B22EE0, 69 bytes, plain `ret`; no reference in the image (the out-of-line copy of the destructor that the
//   PDB-listed ??_G 0x00B23110 and the deleter 0x00B231E0 inline).
// Name: Ego_r.pdb TPI 0x60587 / FableWin.pdb TPI 0x6e9c7 ~CSplineRandomOffsetData (onemethod attr=103 compgen=1 in both PDB sets:
//   compiler-generated); ??1CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@XZ.
// Form (owner decision 2026-12-19, "compiler-generated destructors land in their implicit form", CX1_DEFDTOR_1 / siblings 0x00458111,
//   0x004554C6): the class is engine/CPSCSplineBase.h's nested CSplineRandomOffsetData (SERIAL_PASS29), which declares no destructor;
//   the retail body stores no vftable (the class has none). Its implicit destructor is a pick-any COMDAT in retail, so the copies that
//   0x00B231E0 (DeleteData) and 0x00B22670 emit are the same COMDAT (comdat_cmp IDENTICAL). Was a user-declared `~T(){}` on a local
//   model (strong, NODUPLICATES: gate step 6b clashed with 0x00B231E0's pick-any copy, LF6_SPLINE_1).
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPSCSplineBase.h"

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's use does in retail.
void DestroyCSplineRandomOffsetData(NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData* data)
{
    data->NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::~CSplineRandomOffsetData();
}
