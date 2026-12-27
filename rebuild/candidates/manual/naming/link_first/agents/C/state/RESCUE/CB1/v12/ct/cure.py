# cure.py: writes the cure of the used size copy of the deleting destructor of CIntelligentPointer<CThing> (0x004A9710) into the two parent files
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/ct/'
SP='''// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x%s and 0x%s are. Members of a class template
// take the setting that stands at the end of the file, and there the deleting destructor of CIntelligentPointer<CThing> needs the command line's (home 0x004A9710).
'''
BODY='''template<> FABLE_FORCEINLINE void CDefPointer<const %(d)s>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<const %(d)s>::~CDefPointer() { Release(); }
'''
END='\n#pragma optimize("", on)   // back to the command line, for the members of the class templates\n'
t=open(D+'keep1/004defa7.cpp').read().rstrip('\n')+'\n'; h='#include "engine/CTCKraken.h"\n'; assert t.count(h)==1
t=t.replace(h,'#include "engine/CDefPointer.h"\nclass CKrakenDef;\n'+SP%('004D6B08','004D9AAF')+'#pragma optimize("s", on)\n'+BODY%{'d':'CKrakenDef'}+'#pragma optimize("", on)\n'+h)+END
open(D+'src/004defa7.cpp','w').write(t)
t=open(D+'keep1/004e2250.cpp').read().rstrip('\n')+'\n'; h='#include "engine/CTCTargetingPlayer.h"\n'; assert t.count(h)==1
t=t.replace(h,'#include "engine/CDefPointer.h"\nclass CTargetingDef;\n'+SP%('004D6954','004D9947')+BODY%{'d':'CTargetingDef'}+h)+END
open(D+'src/004e2250.cpp','w').write(t)
