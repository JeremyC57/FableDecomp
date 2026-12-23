# group P1: CPersistContext::Transfer<enum> and CPersistTraits<enum>::TransferBinaryIn rows -> edits/P1.jsonl
import json
from common import *
I=src_index();rel=lambda a:I[a][len(W)+1:]
NS='#define FABLE_RETAIL_NSCRIPT\n'
# address of TransferBinaryIn, of Transfer (or None = that row is right already), old enum name in Transfer row, C++ type, header lines, zero default
X=[('00cdcb50','00cdca70',None,'EGameflowPosition','#include "engine/CQ_SunnyvaleMasterData.h"\n'),
   ('00cdceb0','00cdcdd0',None,'EPlaceInHeroSouls','#include "engine/CQ_SunnyvaleMasterData.h"\n'),
   ('00f2d5b0','00f2d4d0',None,'EFeatAttackType','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CFeatDef.h"\n'),
   ('00e1e040',None,None,'NScript::CQR_EscortTraderScript::EscortTraderQuestStage',NS+'#include "engine/NScript_CQR_EscortTraderScript.h"\n'),
   ('00e38eb0',None,None,'NScript::CV_AssassinAttacksScript::AA_LocationIdentifier','#include "engine/CCountedPointer.h"\n'+NS+'#include "engine/CV_AssassinAttacksScript.h"\n'),
   ('00e258a0','00e257c0','EOrchardFarmTraderEscortPhase','NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase',NS+'class CGameScriptInterface;\n#include "engine/CQR_EscortTrader_ManagerScript.h"\n'),
   ('00e75920','00e75840','EStageNumber','NScript::CV_ExposeMayorScript::STAGE_IN_PATH',NS+'#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CV_ExposeMayorScript.h"\n'),
   ('00e75ad0','00e759f0','EPath','NScript::CV_ExposeMayorScript::PATH_ID',NS+'#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CV_ExposeMayorScript.h"\n'),
   ('00eb6680','00eb65a0','ESheriffState','NScript::CV_MurderTwistFinalScript::ESheriffState',NS+'#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CV_MurderTwistFinalScript.h"\n'),
   ('00eb6830','00eb6750','EAssassinState','NScript::CV_MurderTwistFinalScript::EAssassinState',NS+'#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CV_MurderTwistFinalScript.h"\n')]
def mang(t):
    p=t.split('::');return 'W4'+'@'.join(reversed(p))+'@@'
o=[];M=[]
def E(a,old,new,c=1):o.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
for bi,tr,old,ty,inc in X:
    m=mang(ty);S1='?TransferBinaryIn@?$CPersistTraits@%s@@QAEXAAVCMemoryDataInputStream@@AA%s@Z'%(m,m)
    M.append((bi,own(bi),S1))
    E(bi,'#include "fable_compiler.h"\n','#include "fable_compiler.h"\n#define FABLE_RETAIL_CDATAOUTPUTSTREAM\n#include "engine/CDataOutputStream.h"\n#include "engine/CPersistTraits.h"\n')
    E(bi,'void __stdcall TransferBinaryIn_%s(CMemoryDataInputStream* stream, long* out)\n{\n    long value;\n    stream->Read(&value, sizeof(value));\n    *out = value;\n}'%bi,
      inc+'\ntemplate <> void CPersistTraits<%s>::TransferBinaryIn(CMemoryDataInputStream& stream, %s& value)\n{\n    %s number;\n    stream.Read(&number, sizeof(number));\n    value = number;\n}'%(ty,ty,ty))
    if tr:
        E(tr,'    void TransferBinaryIn(CMemoryDataInputStream* stream, T* value);','    void TransferBinaryIn(CMemoryDataInputStream& stream, T& value);')
        E(tr,'template <class T> struct CPersistTraits {\n','template <class T> class CPersistTraits { public:\n')
        E(tr,'traits.TransferBinaryIn(PLoadStream, &value);','traits.TransferBinaryIn(*PLoadStream, value);')
        if old:
            E(tr,'enum %s { %s_Default };\n'%(old,old),inc)
            E(tr,'    CPersistTraits() : DefaultVal() {}\n','    CPersistTraits() : DefaultVal((T)0) {}       // `DefaultVal()` on a nested enum trips VC7.1 C2064\n')
            E(tr,'template void CPersistContext::Transfer<%s>(const char* name, %s& value, const %s& defaultValue);'%(old,old,old),
                 'template void CPersistContext::Transfer<%s>(const char* name, %s& value, const %s& defaultValue);'%(ty,ty,ty))
            M.append((tr,own(tr),'??$Transfer@%s@CPersistContext@@QAEXPBDAA%sABW4%s@@Z'%(m,m,'123' if '@NScript' in m else '1')))
json.dump(M,open(ME+'/tmp/P1.names.json','w'))
with open(ME+'/edits/P1.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
for x in M:print(*x)
