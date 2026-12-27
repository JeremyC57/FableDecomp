import sys,glob,os; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/gen')
from g3 import *
for f in glob.glob(R+'var/*'): os.remove(f)
B='{ if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } } Data = 0; Info = 0; }\n'
FD='class CScriptThing;\ntemplate<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer() '+B
AL='inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }\ninline bool CScriptThing::IsDead() const { return !IsAlive(); }\n'
AF=AL.replace('inline','FABLE_FORCEINLINE')
a='00eff930'; inc,sw,decl,body,kind=Q[a]; body=body.replace('Game.','Game->').replace('Please(Game)','Please(*Game)')
for d,al,eq in itertools.product(sys.argv[1],sys.argv[2],sys.argv[3]):
    pre=D(*BASE,*sw,HT,'SCRIPT_MOVE_ENUM',*(('CSCRIPTTHING_INLINE_EQUAL',) if eq=='1' else ()),*MOV)+I('fable_string.h','engine/CCountedPointer.h')+(FD if d=='F' else '')+I('engine/CScriptThing.h',*inc,*INC1,'engine/ETextGroupSelectionMethod.h',*RET)+{'0':'','a':AL,'f':AF}[al]+decl
    var(a,d+al+eq,pre,body,'')
