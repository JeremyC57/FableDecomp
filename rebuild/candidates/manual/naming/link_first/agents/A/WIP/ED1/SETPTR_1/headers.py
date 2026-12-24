PDB=lambda n:'// Opt-in (E1_SETPTR_1, row 0x%s): declaration only. Ego_r.pdb and FableWin.pdb %s.\n'%n
hd('CPlayer.h',("    CThing* GetPPlayerCharacterThing() const;                    // 0x00487B70\n","    CThing* GetPPlayerCharacterThing() const;                    // 0x00487B70\n#ifdef FABLE_RETAIL_CPLAYER_SETPLAYERCHARACTER\n    "+PDB(('00487B80','?SetPlayerCharacter@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z'))+"    void SetPlayerCharacter(CThingPlayerCreature* character);    // 0x00487B80\n#endif\n"))
hd('CTCHero.h',("#endif // FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE\n","""#endif // FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE
#ifdef FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER
public:
    // Opt-in (E1_SETPTR_1, row 0x004AB270): the function above for the row that defines it, with the member it sets at its retail place. Both PDBs
    // ?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z. Not together with the options that lay out the members before +0x30.
    void SetTeleportParticle(CThing& particle);                          // 0x004AB270
private:
    unsigned char _before_teleport_particle[0x30 - sizeof(CTCBase)];     // +0x0C WeaponsUsable .. LastWeaponEquippedID
    CIntelligentPointer<CThing> PTeleportParticle;                       // +0x30
#endif
"""),('class CTCHero : public CTCBase {\n','#ifdef FABLE_RETAIL_CTCHERO_TELEPORTPARTICLE_MEMBER\n#include "engine/CIntelligentPointer.h"\n#endif\nclass CTCHero : public CTCBase {\n'))
hd('CTCCreatedEntity.h',("    void SetPCreator(const CThing& creator) { PCreator = &creator; }     // ?SetPCreator@CTCCreatedEntity@@QAEXABVCThing@@@Z (inline)\n","""#ifdef FABLE_RETAIL_CTCCREATEDENTITY_SETPCREATOR_OUTOFLINE
    // Opt-in (E1_SETPTR_1, row 0x005ED440): declaration only, for the row that defines the out-of-line copy.
    void SetPCreator(const CThing& creator);                             // 0x005ED440 ?SetPCreator@CTCCreatedEntity@@QAEXABVCThing@@@Z
#else
    void SetPCreator(const CThing& creator) { PCreator = &creator; }     // ?SetPCreator@CTCCreatedEntity@@QAEXABVCThing@@@Z (inline)
#endif
"""))
hd('CThingDeadCreature.h',("    const CThingCreatureBase* GetKiller() const { return PKiller.Get(); }\n#endif\n","    const CThingCreatureBase* GetKiller() const { return PKiller.Get(); }\n#endif\n#ifdef FABLE_RETAIL_CTHINGDEADCREATURE_SETKILLER\n    "+PDB(('00669230','?SetKiller@CThingDeadCreature@@QAEXPBVCThingCreatureBase@@@Z'))+"    void SetKiller(const CThingCreatureBase* killer);                    // 0x00669230\n#endif\n"))
hd('CTCWillLightning.h',("    unsigned char    WeaponState[0x4];                       // +0x0c EWEAPON_STATE (CTCSpecialAbilities)\n    bool             LeftHandAnim;                           // +0x10\n    CIntelligentPointer<CThing> PItemRemoved;","#ifdef FABLE_RETAIL_CTCWILLLIGHTNING_SETTARGETOVERRIDE\n    "+PDB(('0079F910','?SetTargetOverride@CTCWillLightning@@QAEXAAVCThing@@@Z'))+"    void SetTargetOverride(CThing& target);                  // 0x0079F910\n#endif\n    unsigned char    WeaponState[0x4];                       // +0x0c EWEAPON_STATE (CTCSpecialAbilities)\n    bool             LeftHandAnim;                           // +0x10\n    CIntelligentPointer<CThing> PItemRemoved;"))
hd('CTCTargetingAI.h',("#ifdef FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE\n","#ifdef FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE_OUTOFLINE\n    "+PDB(('008ABBA0','?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z'))+"    void SetScriptTargetOverride(CThingCreatureBase* target);            // 0x008ABBA0\n#elif defined(FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE)\n"))
CALLERS='0072ddb0 0072df50 008b9c90 009331e0 008a0260 00663f50 008a03f0'.split()
def cl(a,*p):
    f=G(a); t=rd(f)
    for o,n in p: assert t.count(o)==1,(a,o,t.count(o)); t=t.replace(o,n)
    wr(f,t)
cl('0072ddb0',('    void SetPCreator(CThing* creator);                // 0x005ED440','    void SetPCreator(const CThing& creator);          // 0x005ED440'),('created->SetPCreator(ParentThing);','created->SetPCreator(*ParentThing);'))
cl('0072df50',('    void SetPCreator(CThing* creator);                // 0x005ED440','    void SetPCreator(const CThing& creator);          // 0x005ED440'),('created->SetPCreator(ParentThing);','created->SetPCreator(*ParentThing);'),
 ('    void AddOwnedEntityTC(CThing* created);           // 0x0072DD60\n    private:\n','    private:\n    void AddThingToOwnerTC(CThing& created);          // 0x0072DD60\n'),('AddOwnedEntityTC(building);','AddThingToOwnerTC(*building);'))
cl('008b9c90',('void SetTargetOverride(CThing*); // 0x0079F910','void SetTargetOverride(CThing&); // 0x0079F910'),('force->SetTargetOverride(POptionalItem.GetPItem());','force->SetTargetOverride(*POptionalItem.GetPItem());'))
cl('009331e0',('    void SetCriminalHandler(CThing* guard);     // 0x00933280','    void SetGuardWarningHero(class CThingAICreature* guard);   // 0x00933280'),('village->SetCriminalHandler(0);','village->SetGuardWarningHero(0);'))
cl('008a0260',('class CTCTargetingAI : public CTCBase_Retail { public: void SetScriptTargetOverride(CThing_Retail* target); };','class CThingCreatureBase;\nclass CTCTargetingAI : public CTCBase_Retail { public: void SetScriptTargetOverride(CThingCreatureBase* target); };'),
 ('->SetScriptTargetOverride(((CThing_Retail*)target.GetPThing()));','->SetScriptTargetOverride((CThingCreatureBase*)target.GetPThing());'))
cl('00663f50',('    void SetKiller(CThing* killer);                     // 0x00669230','    void SetKiller(const CThingCreatureBase* killer);   // 0x00669230'),('body->SetKiller(((CThing*)PLastAttackedByCreature.GetPItem()));','body->SetKiller((const CThingCreatureBase*)PLastAttackedByCreature.GetPItem());'))
t=rd(G('008a03f0')); t=re.sub(r'\bTargetingMethods\b','CTCTargetingAI',t)
o=' void SetScriptTargetOverride(CThingNative*);'; assert t.count(o)==1; t=t.replace(o,' void SetScriptTargetOverride(class CThingCreatureBase*);').replace('struct CTCTargetingAI{','class CTCTargetingAI{ public:'); wr(G('008a03f0'),t)
