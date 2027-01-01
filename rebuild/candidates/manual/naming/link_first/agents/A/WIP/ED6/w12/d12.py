"""w12/d12.py : 0096a7a0 on the shared classes: its stand-in body of GetPFirstThing (0x0056D050) goes, the shared body is seen instead"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
hdr('engine/CAIStateGroup_WhisperRetreat.h',(''' void UseWill();                                                          // 0x0096AE50
#endif
''',''' void UseWill();                                                          // 0x0096AE50
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_ISRUNNABLELEAF
 // Opt-in (row 0x0096A7A0): Ego_r.pdb and FableWin.pdb ?IsRunnableLeaf@CAIStateGroup_WhisperRetreat@@MAE_NXZ, the override of slot 15 of
 // CAIStateGroup_EnemyCreatureBase (FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS). Declaration only; no layout change.
protected:
 virtual bool IsRunnableLeaf();                                           // 0x0096A7A0
#endif
'''))
t=get('0096a7a0'); i=t.index('// Shape: '); 
head=t[:i]+'''// Shape: the bodies of GetSubDef and GetPFirstThing are seen and write only their out slot, so neither the def slot nor `arenaCentre` is
//          address-exposed: the frame packs to 0x10 (the HasScriptName filter temporary reuses the def slot, the intelligent-pointer
//          temporary the name's) and the zeros are stored as immediates. Both come from the shared headers, as in the sibling 0x0096C2E0.
'''
SW='''CCHARSTRING CCLASS DEF_CLASS_BASE BASE_OBJECT CTCBASE CTHING CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN
C3DVECTOR CWORLD CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAIBRAIN_GETCREATURE CAISTATEGROUPBASE_GETCREATURE CTHING_SCANINCLUSION_ISALIVE CTHING_STATEACCESS CTHING_STATTYPEFLAGS
CTHINGSEARCHTOOLS_ALLTHINGSBODY CTHINGSEARCHTOOLS CTHINGSEARCHTOOLS_FIRSTTHING CTHINGSEARCHTOOLS_FIRSTTHING_BODY CAISTATEGROUPBASE_GOTOBED_WORLD CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PEEK_PROTECTED
CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY CRESOURCELIST CDEFINITIONMANAGER CDEFSTRINGTABLE CDEFCLASSBASE_GETSUBDEF_NOINLINE CAISTATEGROUP_ENEMYCREATUREBASE CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
CAISTATEGROUP_WHISPERRETREAT CAISTATEGROUP_WHISPERRETREAT_ISRUNNABLELEAF'''.split()
INC='''fable_string.h engine/CIntelligentPointer.h engine/fable_ai_action_enums.h engine/C3DVector.h engine/CThingAICreature.h engine/CAIStateGroupBase.h engine/CAIBrain.h engine/CDefPointer.h
engine/CThingBaseDef.h engine/CWhisperBattleDef.h engine/CDefinitionManager.h engine/CDefClassBase_GetSubDef.h engine/CThingSearchTools.h engine/CThingFilter_HasScriptName.h engine/CWorld.h
engine/CAIStateGroup_WhisperRetreat.h'''.split()
body='''
bool CAIStateGroup_WhisperRetreat::IsRunnableLeaf()
{
    CThing* arenaCentre = 0;
    if (FindHitEvent()) {
        FrameOfLastHit = GetWorld().GetFrame();
        ++NumHits;
        CDefPointer<const CWhisperBattleDef> def;
        GetCreature().PeekBaseDef().GetSubDef(&def);
        if (NumHits >= def->NumGetHitsBeforeSommersault) {
            NumHits = 0;
            {
                CCharString name("WhisperArenaCentre");
                PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arenaCentre);
            }
            PArenaCentre = CIntelligentPointer<CThing>(arenaCentre);
            return true;
        }
    }
    return false;
}
'''
out('0096a7a0',head+'\n'.join('#define FABLE_RETAIL_'+s for s in SW)+'\n'+'\n'.join('#include "%s"'%x for x in INC)+'\n'+body)
