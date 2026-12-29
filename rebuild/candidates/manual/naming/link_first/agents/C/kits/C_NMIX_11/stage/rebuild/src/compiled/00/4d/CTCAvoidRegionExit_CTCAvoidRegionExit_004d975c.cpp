// CTCAvoidRegionExit::CTCAvoidRegionExit(CThing& thing) -- CTCBase(thing), own vtable, the EntranceMarker and ExitMarker intelligent pointers constructed, NextFrameCheck = 0
// Leaf: ??0CTCAvoidRegionExit@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D975C, length 61 bytes; a size-optimised TU
// (`push dword ptr [esp+10h]` pass-through, `and dword ptr [esi+1Ch],0`, the CIntelligentPointer vtable
// held in ebx for both member stores).
// Unit: the class table is written here, and with it the deleting destructor 0x004D97B2 and the destructor 0x004D97CE (thin rows of this file).
#define FABLE_RETAIL_CTCAVOIDREGIONEXIT_CLASS_TABLE
#define FABLE_RETAIL_CTCAVOIDREGIONEXIT_LIFECYCLE
#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CBaseObject;
class CBaseObjectPointer;
#include "engine/CIntelligentPointer.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CTCAvoidRegionExit.h"

CTCAvoidRegionExit::CTCAvoidRegionExit(CThing& thing)
    : CTCBase(thing)
    , NextFrameCheck(0)
{
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
