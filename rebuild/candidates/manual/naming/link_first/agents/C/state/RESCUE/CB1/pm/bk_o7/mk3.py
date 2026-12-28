exec(open(__import__('os').environ['L']+'/v12/o7/mk2.py').read())
ST="""// The empty handle is built in place at the last return (0x%s: ??0CBaseClass, the class table, two zero words).
inline CScriptThing::CScriptThing() {}

"""
PE=['FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL']
PB=['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTHING','FABLE_RETAIL_CTHING_STATEACCESS','FABLE_RETAIL_CTHING_GETTC_EXPANDED']
PI=['engine/CGameScriptInterface.h','fable_string.h','engine/C3DVector.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CThing.h']
w('0089f910',leaf('CreateEffect','UBE?AVCScriptThing@@ABVCCharString@@ABV2@00_N2@Z'),'CGameScriptInterface::CreateEffect(const CCharString&, const CScriptThing&, const CCharString&, const CCharString&, bool, bool) const -- an effect that is attached to a thing',
 PB+PE,PI+['engine/CTCDParticleEmitter.h'],ST%'0089F9AF'+"""CScriptThing CGameScriptInterface::CreateEffect(const CCharString& effect_name, const CScriptThing& thing, const CCharString& bone_name,
                                                const CCharString& script_name, bool never_cull, bool always_update) const
{
    if (thing.IsAlive()) {
        CThing* parent = thing.GetPThing();
        CThing* effect = CTCDParticleEmitter::Create(effect_name, parent->GetPos(), false);
        if (effect) {
            CTCDParticleEmitter* emitter;
            if (effect->GetTC(&emitter)) {
                emitter->AttachToThing(*parent, 10, bone_name, 0, 0.0f);
                emitter->SetAlwaysUpdate(always_update);
            }
            return effect->GetScriptThing();
        }
    }
    return CScriptThing();
}""",101)
w('0089f9e0',leaf('CreateEffect','UBE?AVCScriptThing@@ABVCCharString@@ABVC3DVector@@0M_N2@Z'),'CGameScriptInterface::CreateEffect(const CCharString&, const C3DVector&, const CCharString&, float, bool, bool) const -- an effect at a position, turned by an angle',
 PB+['FABLE_RETAIL_CTHING_GETTCDRIVER']+PE+['FABLE_RETAIL_CRIGHTHANDEDSET','FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE','FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE','FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY'],PI+['engine/CRightHandedSet.h','engine/CTCDParticleEmitter.h'],ST%'0089FA73'+"""CScriptThing CGameScriptInterface::CreateEffect(const CCharString& effect_name, const C3DVector& pos, const CCharString& script_name,
                                                float angle, bool never_cull, bool always_update) const
{
    CThing* effect = CTCDParticleEmitter::Create(effect_name, pos, false);
    CTCDParticleEmitter* emitter;
    if (effect && effect->GetTCDriver(&emitter)) {
        CRightHandedSet orientation;
        orientation.Rotate(orientation.GetUp(), angle);
        emitter->SetEmitterOrientation(orientation);
        emitter->SetAlwaysUpdate(always_update);
        return effect->GetScriptThing();
    }
    return CScriptThing();
}""",100)
w('0089fbb0',leaf('CreateExperienceOrb','UBE?AVCScriptThing@@ABVC3DVector@@J@Z'),'CGameScriptInterface::CreateExperienceOrb(const C3DVector&, long) const -- an experience orb that does not fade away',
 PB+['FABLE_RETAIL_IS_THING_ALIVE','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CDEFINITIONMANAGER','FABLE_RETAIL_CRESOURCELIST','FABLE_RETAIL_CGAMEDEFINITIONMANAGER','FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29','FABLE_RETAIL_CTCDEXPERIENCEORB_SETTODECAYOVERTIME'],PI+['engine/ThingAlive.h','engine/CGameDefinitionManager.h','stlport/fable_containers.h','engine/CTCDExperienceOrb.h'],ST%'0089FC57'+"""CScriptThing CGameScriptInterface::CreateExperienceOrb(const C3DVector& pos, long experience) const
{
    long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("THING_EXPERIENCE_ORB");
    if (def_index > 0) {
        CThing* thing = CTCDExperienceOrb::Create(def_index, pos);
        if (IS_THING_ALIVE(thing)) {
            CTCDExperienceOrb* orb;                                      // not set when the component is missing: retail goes on all the same
            thing->GetTC(&orb);
            orb->SetExperiencePoints(experience);
            orb->SetToDecayOverTime(false);
            return thing->GetScriptThing();
        }
    }
    return CScriptThing();
}""",103)
