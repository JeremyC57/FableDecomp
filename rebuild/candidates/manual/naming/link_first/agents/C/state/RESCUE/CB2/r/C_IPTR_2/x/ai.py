import re
E='#include "engine/fable_ai_action_enums.h"'
def ed(a,rs):
    t=open(a+'.cpp',newline='').read()
    nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    for o,n in rs:
        assert t.count(o)==1,(a,o,t.count(o)); t=t.replace(o,n)
    open(a+'.cpp','w',newline='').write(t.replace('\n',nl))
PE='enum EAIActionRepeat { AI_ACTION_REPEAT_NONE, AI_ACTION_REPEAT_ONCE };\nenum EAIActionReturn { AI_ACTION_RETURN_NONE, AI_ACTION_RETURN_IN_PROGRESS, AI_ACTION_RETURN_COMPLETED };\n'
ed('009352c0',[('enum EAIActionReturn;                           // NF35: MS forward enum (as engine/CAIStateGroupBase.h)\n',E+'\n'),
 ('    long AIAction_LookAtThing(long repeat, CIntelligentPointer<const CThing> thing, long frames, float speed);   // 0x0097D6F0\nprotected:\n','protected:\n    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed);   // 0x0097D6F0\n'),
 ('public:\n    long AIAction_SpeakToTarget(long repeat,','    EAIActionReturn AIAction_SpeakToTarget(EAIActionRepeat repeat,'),
 ('AIAction_LookAtThing(2, ','AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, '),('0.013888889f) == 4','0.013888889f) == AI_ACTION_IN_PROGRESS'),
 ('AIAction_SpeakToTarget(2, ','AIAction_SpeakToTarget(ACTION_REPEAT_CALLBACK, '),('            long result;','            EAIActionReturn result;'),('if (result == 4)','if (result == AI_ACTION_IN_PROGRESS)')])
ed('0094ce60',[('enum EAIActionRepeat { AI_ACTION_REPEAT_NONE, AI_ACTION_REPEAT_1, AI_ACTION_REPEAT_2 };\nenum EAIActionReturn { AI_RET_0, AI_RET_1, AI_RET_2, AI_RET_3, AI_RET_4 };\n',E+'\n'),
 ('(AI_ACTION_REPEAT_2,','(ACTION_REPEAT_CALLBACK,'),('== AI_RET_4','== AI_ACTION_IN_PROGRESS'),('== AI_RET_1)','== AI_ACTION_TERMINATE_PROCESS)')])
for a in ('009857d0','009859a0'):
    ed(a,[(PE,E+'\n'),('    EAIActionReturn AIAction_SpeakAISpeechToTarget','protected:\n    EAIActionReturn AIAction_SpeakAISpeechToTarget'),('(AI_ACTION_REPEAT_ONCE,','(ACTION_REPEAT_UNTIL_FINISHED,'),('== AI_ACTION_RETURN_COMPLETED','== AI_ACTION_FINISHED')])
ed('00929820',[('class CAIStateGroupBase { public:\n',E+'\nclass CAIStateGroupBase { public:\n'),('    long AIAction_SpeakAISpeechToTarget(long repeat','protected:\n    EAIActionReturn AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat'),
 ('AIAction_SpeakAISpeechToTarget(1, ','AIAction_SpeakAISpeechToTarget(ACTION_REPEAT_UNTIL_FINISHED, '),('0x93) == 2)','0x93) == AI_ACTION_FINISHED)')])
ed('009812c0',[('enum EAIActionRepeat { AI_ACTION_REPEAT_NONE };\nenum EAIActionReturn { AI_ACTION_RETURN_NONE };\n',E+'\n'),('    EAIActionReturn AIAction_SpeakToTarget(','protected:\n    EAIActionReturn AIAction_SpeakToTarget(')])
ed('00911630',[('enum EAIActionRepeat { AI_ACTION_REPEAT_NONE, AI_ACTION_REPEAT_ONCE };\nenum EAIActionReturn { AI_ACTION_RETURN_NONE, AI_ACTION_RETURN_1, AI_ACTION_RETURN_SUCCEEDED };\nenum EMovementType { MOVEMENT_TYPE_0, MOVEMENT_TYPE_1, MOVEMENT_TYPE_2, MOVEMENT_TYPE_WALK };\n',''),
 ('struct CAIStateGroupBaseA : CAIStateGroupBase {\n    EAIActionReturn AIAction_Look','__X__')] if 0 else [])
