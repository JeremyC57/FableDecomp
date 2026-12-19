ja=open('src3/00d95910.cpp').read()
pre=ja[:ja.index('#define JA_T')]
pre=pre.replace('// NScript::CQ_HobbeCaveScript::CJames::Main() -- the boy James in the Hobbe Cave quest\n// Leaf: ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ\n',
 '// NScript::CQ_HobbeCaveScript::CNymph::Main() -- the nymph in the Hobbe Cave quest\n// Leaf: ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ\n')
pre=pre.replace('#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN\n','#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN\n#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33\n#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n')
pre=pre.replace('#include "engine/CSpawnedFunc1.h"\n','#include "engine/CQ_SunnyvaleMasterData.h"\n#include "engine/CScriptDef.h"\n#include "engine/CDefPointer.h"\n#include "engine/EHeroAbility.h"\n')
a=pre.index('#pragma inline_depth(0)\ntemplate <> FABLE_FORCEINLINE CSpawnedFunc1'); b=pre.index('#pragma inline_depth()\n',a)+len('#pragma inline_depth()\n')
pre=pre[:a]+pre[b:]
pre=pre.replace('void FABLE_FASTCALL RunCutsceneMacro','extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C\nvoid FABLE_FASTCALL RunCutsceneMacro')
open('ny/pre.inc','w',newline='\n').write(pre)
import sys
body=open(sys.argv[1]).read()
open(sys.argv[2],'w',newline='\n').write(pre+body)
