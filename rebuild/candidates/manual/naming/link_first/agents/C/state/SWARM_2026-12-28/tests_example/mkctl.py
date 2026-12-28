import sys
W=sys.argv[1]; F='stlport/fable_map.h'; o=[]
e=lambda s:s.replace('\\','\\\\').replace('|','\\|').replace('\n','\\n')
def A(a,x,y,h=''): o.append('%s%s | %s | %s'%(a,' @'+h if h else '',e(x),e(y)))
reb="_Rebalance_for_erase(position._M_node,this->_M_header._M_data->_M_parent,\n            this->_M_header._M_data->_M_left,this->_M_header._M_data->_M_right);"
tail="this->_M_header.deallocate(y,1);\n        --_M_node_count;\n    }\n#else\n    void erase(iterator position);"
for a in '0042adb6 006e6e50 00782f60 008131b0 00883230'.split():
    A(a,reb,reb.replace('_M_left','_M_X').replace('_M_right','_M_left').replace('_M_X','_M_right'),F)
    A(a,'_Link_type y=(_Link_type)_Rb_global_inst::'+reb,'_Rb_global_inst::'+reb+'_Link_type y=(_Link_type)position._M_node;',F)
    A(a,tail,tail.replace('--_M','++_M'),F)
    A(a,tail,tail.replace('this->_M_header.deallocate(y,1);\n',''),F)
    if a!='0042adb6': A(a,'_Destroy(&y->_M_value_field);\n        '+tail,tail.replace('--_M_node_count;','--_M_node_count; _Destroy(&y->_M_value_field);'),F); A(a,'_Destroy(&y->_M_value_field);','',F)
A('00782f60','std::map<unsigned __int64, CIntelligentPointer<CThing> >::erase(std::map<unsigned __int64, CIntelligentPointer<CThing> >::iterator);','std::map<unsigned __int64, CIntelligentPointer<CThing> >::erase(std::map<unsigned __int64, CIntelligentPointer<CThing> >::iterator);\n// no change')
o.pop()
A('008131b0','CIntelligentPointer<const CThingAICreature> PMember;\n bool IsActive;\n unsigned long JoinedFrame;','bool IsActive;\n unsigned long JoinedFrame;\n CIntelligentPointer<const CThingAICreature> PMember;','engine/CGroupMemberData.h')
a='006f4e40'
A(a,reb,reb.replace('_M_left','_M_X').replace('_M_right','_M_left').replace('_M_X','_M_right'),F)
A(a,tail,tail.replace('--_M','++_M'),F); A(a,tail,tail.replace('this->_M_header.deallocate(y,1);\n',''),F); A(a,'_Destroy(&y->_M_value_field);','',F)
r='if(first==begin()&&last==end()) clear();\n        else while(first!=last) erase(first++);\n    }\n#if defined(FABLE_RETAIL_STLP_TREE_ERASE_KEY_CALLS)'
for x,y in (('if(first==begin()&&last==end()) clear();\n        else ',''),('first==begin()&&',''),('&&last==end()',''),('while(first!=last) erase(first++);','if(first!=last) erase(first++);'),('begin()&&last==end()','end()')): A(a,r,r.replace(x,y),F)
c='this->_M_header._M_data->_M_left=this->_M_header._M_data;\n            this->_M_header._M_data->_M_parent=0;\n            this->_M_header._M_data->_M_right=this->_M_header._M_data;\n            _M_node_count=0;\n        }\n    }\n#endif\nprotected:'
for x in c.split('\n')[:4]: A(a,c,c.replace(x.strip()+'\n','\n',1),F)
A(a,'CAttackingCombatantInfo AttackerInfo;CDefendingCombatantInfo DefenderInfo;};\n#endif','CDefendingCombatantInfo DefenderInfo;CAttackingCombatantInfo AttackerInfo;};\n#endif','engine/CCombatantInfo.h')
a='00694020'
L='''RunningTimeSeconds == 0.0f && TotalTime == 0~TotalTime == 0
LastRunningTimeSeconds = RunningTimeSeconds;~
SetProgress(RunningTimeSeconds / TotalTime)~SetProgress(RunningTimeSeconds * TotalTime)
CDispatchActionEventIfActivationFrame(FramesRunning, this)~CDispatchActionEventIfActivationFrame(StartFrame, this)
ActionEvents.erase(std::remove_if(ActionEvents.begin(), ActionEvents.end(), NCreatureAction::CIsActionEventFinished()), ActionEvents.end());~std::remove_if(ActionEvents.begin(), ActionEvents.end(), NCreatureAction::CIsActionEventFinished());
ActionEvents.erase(std::remove_if(ActionEvents.begin(), ActionEvents.end(), NCreatureAction::CIsActionEventFinished()), ActionEvents.end());~ActionEvents.erase(std::remove_if(ActionEvents.begin(), ActionEvents.end(), NCreatureAction::CIsActionEventFinished()));
ActionEvents.erase(std::remove_if(ActionEvents.begin(), ActionEvents.end(), NCreatureAction::CIsActionEventFinished()), ActionEvents.end());~
    UpdateAnimation();\\n~
GetAnimationLength() + StartFrame && !Finished~GetAnimationLength() + StartFrame
GetAnimationLength() + StartFrame~GetAnimationLength()
TotalTime >= 0 && FramesRunning >= TotalTime && !Finished~FramesRunning >= TotalTime && !Finished
FramesRunning >= TotalTime && !Finished)~FramesRunning >= TotalTime)
        Finish();\\n        return;~        Finish();
PauseTimer-- == 0~--PauseTimer == 0
haste->UnsetActionSpeedMultiplier(this);~haste->SetActionSpeedMultiplier(this, 0.0f);
PauseFrame = -1;~
(1.0f - GetSpeedScale()) * 5.0f~GetSpeedScale() * 4.0f
while ((creature = ~if ((creature = 
CCharString name("CTCHaste");~CCharString name("CTCHast");
AddTC(name, false, 0)~AddTC(name, true, 0)
SetActionSpeedMultiplier(this, 0.0f);~SetActionSpeedMultiplier(this, 1.0f);
FindInline(0x8c)~FindInline(0x42)
ActionTime >= 0 && FramesRunning >= ActionTime~FramesRunning >= ActionTime
FramesRunning >= ActionTime~FramesRunning > ActionTime
 && !PerformedAction~
(AddedActionAnim || PAnimEntry == 0 || *PAnimEntry == 0)~(PAnimEntry == 0 || *PAnimEntry == 0)
PAnimEntry == 0 || *PAnimEntry == 0)~PAnimEntry == 0)
PerformedAction = true;~
GetInterface(&sound, 0x10)~GetInterface(&sound, 0x42)
CSoundInit(), true, false, false)~CSoundInit(), false, false, false)
CSoundInit(), true, false, false)~CSoundInit(), true, true, false)
CSoundInit(), true, false, false)~CSoundInit(), true, false, true)
FramesRunning < node->Frame~FramesRunning <= node->Frame
0x42 >> 5] & (1UL << (0x42 & 31))~0x10 >> 5] & (1UL << (0x10 & 31))
CutSceneEvents._M_header->Left->Name~CutSceneEvents._M_header->Right->Name
CutSceneEvents.erase(CutSceneEvents._M_header->Left);~--CutSceneEvents._M_node_count;
erased->Name.~CCharString();~
            free(erased);~            ;
        FramesRunning = TotalTime;~        ;'''
for l in L.split('\n'):
    x,y=l.split('~',1) if not l.startswith('erased->') else (l[:-1],''); A(a,x.replace('\\n','\n'),y.replace('\\n','\n'))
open(W+'/ctl.txt','w').write('\n'.join(o)+'\n'); print(len(o))
