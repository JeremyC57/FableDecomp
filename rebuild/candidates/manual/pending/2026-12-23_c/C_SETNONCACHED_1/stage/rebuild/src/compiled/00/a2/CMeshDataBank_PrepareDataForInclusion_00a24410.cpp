// CMeshDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&,
//   CDataOutputStream&) -- this bank adds no data here; only the by-value counted pointer is released
// Leaf: ?PrepareDataForInclusion@CMeshDataBank@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A24410.
// Identity: slot 16 of CMeshDataBank's vftable 0x0129CE94 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_VT_CMESHDATABANK
#include "engine/CMeshDataBank.h"

void CMeshDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&)
{
}
