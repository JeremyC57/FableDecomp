import glob,os,sys
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/var/'
B='{ if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } } Data = 0; Info = 0; }\n'
T='class CScriptThing;\nclass CScriptGameResourceObjectScriptedThingBase;\ntemplate<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer() '+B+'template<> FABLE_FORCEINLINE CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::~CCountedPointer() '+B
for p in glob.glob(R+'*.cpp'):
    t=open(p).read(); a='#include "engine/CCountedPointer.h"\n'; assert a in t
    open(p[:-4]+'F.cpp','w').write(t.replace(a,a+T,1))
