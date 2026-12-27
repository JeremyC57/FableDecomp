import sys
S='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/GAZ/'
t=open(S+'base.cpp').read(); v=sys.argv[1]
inc='#include "engine/CAIStateGroup_Gaze.h"\n'; ib='#include "engine/CAIStateGroupBase.h"\n'; assert t.count(inc)==1 and t.count(ib)==1
D='namespace { void DestroyBase(CAIStateGroupBase* p) { p->CAIStateGroupBase::~CAIStateGroupBase(); } }\n'
G=D.replace('GroupBase','Group_Gaze').replace('DestroyBase','DestroyGaze')
X='namespace {\nclass __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };\n#pragma inline_depth(0)\nCAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }\n#pragma inline_depth()\n}\n'
P='#include "engine/CIntelligentPointer.h"\n#include "engine/CGameDefinitionManager.h"\n#pragma optimize("s", on)\n'+ib+'#pragma optimize("s", on)\n'+X+'#pragma optimize("", on)\n'
if v=='p': t=t.replace(ib,P)
if v=='q': t=t.replace(ib,P.replace('#pragma optimize("", on)','')).replace(inc,inc+'#pragma optimize("", on)\n')
if v=='e': t=t.replace(inc,inc+G)
if v=='f': t=t.replace(ib,P).replace(inc,inc+G)
if v=='g': t=t.replace(ib,P).replace(inc,inc+D+G)
if v=='h': t=t.replace(ib,P).replace(inc,D+inc+G)
open(S+'e/00918190.cpp','w').write(t)
