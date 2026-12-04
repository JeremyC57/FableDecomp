#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(CBaseClassNonCopyable*,void*);
#pragma comment(linker, "/alternatename:@CallSelected@8=??1CBaseClassNonCopyable@@MAE@XZ")


extern "C" void* RootVtable[];
#pragma comment(linker,"/alternatename:_RootVtable=??_7CBaseClass@@6B@")
int main(){for(int i=0;i<8;++i){unsigned long guard[4]={0xAB01u+(unsigned)i,0x5566u+(unsigned)i,0x3344u+(unsigned)i,0xCD02u+(unsigned)i};CallSelected((CBaseClassNonCopyable*)(guard+1),0);if((void*)guard[1]!=RootVtable || guard[0]!=0xAB01u+(unsigned)i || guard[2]!=0x3344u+(unsigned)i || guard[3]!=0xCD02u+(unsigned)i)return 1;}puts("0099a300_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??_GCBaseClass@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClass@@UAEPAXI@Z=_UnusedActionBoundary0")