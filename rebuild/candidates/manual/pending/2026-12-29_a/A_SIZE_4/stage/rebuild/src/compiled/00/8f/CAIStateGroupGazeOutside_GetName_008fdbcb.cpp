// CAIStateGroup_GazeOutside::GetName() -- static: the AI state group name "SG_GAZE_OUTSIDE" as a CCharString
// Leaf: ?GetName@CAIStateGroup_GazeOutside@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDBCB: push esi; push -1; push 0x01289B48 ("SG_GAZE_OUTSIDE"); mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall returning CCharString
//   by value (hidden result in ecx).
// Name fix (agentNF36 2026-11-16): was the stand-in free function GetActionName / CAIStateGroupNameTag. FableWin.pdb name set holds
//   ?GetName@CAIStateGroup_GazeOutside@@SI?AVCCharString@@XZ; the StateGroupInfo initializer 0x0121F86F (landed) already binds it; literal "SG_GAZE_OUTSIDE" at 0x01289B48.
// Size mode: 0x008FDBCB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_GazeOutside.h"                // declares static GetName()

class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);       // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};

CCharString FABLE_FASTCALL CAIStateGroup_GazeOutside::GetName()
{
    return CCharString("SG_GAZE_OUTSIDE", -1);   // 0x01289B48
}
