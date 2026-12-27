exec(open(__import__('os').environ['L']+'/v12/o7/mk4.py').read())
def wr(a,head,sw,inc,body):
    t=head
    for s in sw: t+='#define '+s+'\n'
    for i in inc: t+=f'#include "{i}"\n'
    open(O+a+'.cpp','w').write(t+'\n'+body.strip()+'\n')
CT=['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CWORLD','FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CWIDESTRING','FABLE_RETAIL_CGAMESCRIPTINTERFACE_IMPLICIT_DTORS','FABLE_RETAIL_CGAMESCRIPTINTERFACE_HEROSTHING','FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP','FABLE_RETAIL_CGAMESCRIPTINTERFACE_LOGBOOK_CATEGORY','FABLE_RETAIL_STLP_MAP','FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY']
CI=['stlport/fable_containers.h','stlport/fable_map.h','fable_string.h','engine/CHeroLogBook.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CGameScriptInterface.h','engine/CWorld.h']
CTOR='?CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world, CPlayerManager& players, CDisplayEngine& display'[1:]
wr('006e7740',f"""// CGameScriptInterface::CGameScriptInterface({CTOR}) -- the interface of the scripts: keep the services of the engine, no current player, no script, an empty hero thing and no timers
// Leaf: ??0CGameScriptInterface@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCDisplayEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7740; its one call is 0x004A6638. Name: Ego_r.pdb and FableWin.pdb. Writes the class tables 0x01260F0C (918 slots) and 0x0126009C (917).
""",CT,CI,f"""inline CScriptThing::CScriptThing() {{ }}
extern CGameScriptInterface* g_pGameScriptInterfaceInstance;           // 0x0143E8F0
void __fastcall SetDSTGame(CGameScriptInterfaceBase&);                 // 0x00CBE0C0

CGameScriptInterface::CGameScriptInterface({CTOR.replace(', CWorld',',\n                                           CWorld')})
    : World(&world), Component(&component), DisplayEngine(&display), DefinitionManager(const_cast<CGameDefinitionManager*>(&definitions)), PlayerManager(&players),
      ThingSearchTools(&world.GetThingSearchTools()), CurrentPlayer(-1), CurrentLevelID(0), CurrentScriptLevelID(0), CurrentScriptID(0),
      InMovieSequence(false), AllowScreenFadingIfAlreadyFaded(false), CameraResetToViewBehindHeroCount(-1), CreateCreatureDelayFrames(0)
{{
    g_pGameScriptInterfaceInstance = this;
    SetDSTGame(*this);
}}

// The copies of the timer map's parts that the link keeps (0x004DD287 0x004DB948 0x004DB91F 0x004DA2AC) come from units built for size.
#pragma optimize("s", on)""")
TS=['FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN']
wr('008abba0',"""// CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase* target) -- the target that a script has chosen for the thing; none lets it choose for itself
// Leaf: ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ABBA0, 71 bytes, `ret 4`; its two calls are 0x008A0364 and 0x008A04B4. Name: Ego_r.pdb and FableWin.pdb.
""",['FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTHING','FABLE_RETAIL_CCLASS','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTHINGPHYSICAL','FABLE_RETAIL_CTHINGGAMEOBJECT','FABLE_RETAIL_CTHINGCREATUREBASE',]+TS+['FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32','FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE'],['fable_string.h','engine/CThingCreatureBase.h','engine/CTCTargetingAI.h'],"""void CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase* target)
{
    PScriptTargetOverride = target;
}""")
T8=['engine/CGameScriptInterface.h','fable_string.h']+I[1:]
w('008a0260',leaf('GiveThingBestEnemyTarget','UBEXABVCScriptThing@@0@Z'),'CGameScriptInterface::GiveThingBestEnemyTarget(const CScriptThing&, const CScriptThing&) const -- a script chooses the target of a thing, which becomes its enemy; a creature thinks again when the target is a new one',
 ['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CCHARSTRING']+B[1:]+['FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE']+TS[:1]+['FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE','FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME','FABLE_RETAIL_CTCENEMY_QUERIES','FABLE_RETAIL_CTCENEMY_ADDENEMYTHING','FABLE_RETAIL_CCLASS','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTHINGPHYSICAL','FABLE_RETAIL_CTHINGGAMEOBJECT','FABLE_RETAIL_CTHINGCREATUREBASE','FABLE_RETAIL_CTHINGAICREATURE','FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE','FABLE_RETAIL_CTHINGAICREATURE_REGIONLOAD'],T8+['engine/CTCTargetingAI.h','engine/CTCEnemy.h','engine/CThingAICreature.h'],"""void CGameScriptInterface::GiveThingBestEnemyTarget(const CScriptThing& thing, const CScriptThing& target) const
{
    if (thing.IsAlive()) {
        CThing* previous_target = 0;
        CTCTargetingAI* targeting;
        if (thing.GetPThing()->GetTCOfLeafType(&targeting)) {
            previous_target = targeting->GetPBestEnemyCreatureForAttack();
            if (target.IsAlive() && (target.GetPThing()->GetTypeFlags() & 8))
                targeting->SetScriptTargetOverride(static_cast<CThingCreatureBase*>(target.GetPThing()));
            else
                targeting->SetScriptTargetOverride(0);
        }
        if (target.IsAlive()) {
            CTCEnemy* enemy;
            if (thing.GetPThing()->GetTC(&enemy))
                enemy->AddEnemyThing(target.GetPThing());
        }
        if (previous_target != target.GetPThing() && thing.GetPThing()->GetType() == CThingAICreature::StatGetType())
            static_cast<CThingAICreature*>(thing.GetPThing())->ForceAIReset();
    }
}""",451)
def thin(a,desc,lf,rest):
    open(O+a+'.cpp','w').write(f"""// {desc}
// Leaf: {lf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {rest}
// Thin row of 0x006E7740: the classes declare none of these functions, and VC7.1 writes them beside the two class tables, which that file holds.
#include "../src/compiled/00/6e/CGameScriptInterface_CGameScriptInterface_006e7740.cpp"
""")
thin('006e7d50',"CGameScriptInterface::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x01260F0C","??_GCGameScriptInterface@@UAEPAXI@Z","48 bytes, `ret 4`. Name: Ego_d.pdb.")
thin('006e7150',"CGameScriptInterfaceBase::CGameScriptInterfaceBase() -- the compiler's own constructor; the constructor of CGameScriptInterface has it expanded and nothing calls this copy","??0CGameScriptInterfaceBase@@QAE@XZ","18 bytes. Name: FableWin.pdb; the class record of both PDBs marks it as made by the compiler.")
thin('006e7180',"CGameScriptInterfaceBase::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x0126009C","??_GCGameScriptInterfaceBase@@UAEPAXI@Z","30 bytes, `ret 4`. Name: Ego_d.pdb.")

J={'Ego_r':'Ego_r.pdb','FableWin':'FableWin.pdb','Ego_d':'Ego_d.pdb'}
for l in open(os.environ['L']+'/pm/rawname_o7.out'):
    m=__import__('re').match(r'(?:ok |DIFF) ([0-9a-f]{8}) raw: ([^|]*)\|',l)
    if not m: continue
    h=[J[x] for x in m[2].split()]; p=O+m[1]+'.cpp'; q=open(p).read().split('\n'); i=min(i for i,x in enumerate(q) if x.startswith('// Retail:'))
    a,_,b=q[i].partition(' Name: '); tail=''
    if b.startswith('FableWin.pdb; '): tail='; '+b[len('FableWin.pdb; '):].rstrip('.')
    elif 'Writes the class table' in b: a+=' '+b[b.index('Writes'):]
    q[i]=a; q.insert(i+1,'// Name: '+', '.join(h[:-1])+' and '+h[-1]+tail+'.'); open(p,'w').write('\n'.join(q))
