// CSBCCorridor::CSBCCorridor() -- an empty list of walls and an end point at zero
// Leaf: ??0CSBCCorridor@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A21F50, 52 bytes.
// Name: FableWin.pdb and Ego_d.pdb.
// Caller: CSteeringAgent::CSteeringAgent, at 0x00A1C8C8.
// Callee: malloc 0x00BFEA0E, the end node of the list.
// Class tables: 0x0129CCB0 (CSBCCorridor), 0x0129CC64 (CSBConstraint), 0x0129CC4C (CSBInput) and 0x0129CC1C (CSB). The compiler adds the deleting destructor 0x00A22330.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSBCCORRIDOR_CTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CSBCCorridor.h"

CSBCCorridor::CSBCCorridor() : CurrentEndPoint(0.0f, 0.0f)
{
}
