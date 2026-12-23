// std::_Construct<T, T>(T*, const T&), T = CConsoleCommandLine -- STLport 4.6 _construct.h: null-tested placement copy of a console command line
// Leaf: ??$_Construct@VCConsoleCommandLine@@V1@@std@@YIXPAVCConsoleCommandLine@@ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EE180, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: vftable 0x0129C400 of CConsoleCommandLine (RTTI), stored by the expanded copy constructor, which both PDBs list as written by hand (it calls CBaseClass() 0x0099A2D0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CConsoleCommandLine.h"
#include "stlport/fable_containers.h"
typedef CConsoleCommandLine Value;
template void __fastcall std::_Construct(Value*, const Value&);
