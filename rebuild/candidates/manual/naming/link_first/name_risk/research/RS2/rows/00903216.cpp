// CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1() -- construct the state group and its two tracked things.
// Flags: /Os
// Leaf: ??0CAIStateGroup_JackOfBladesStage1@@QAE@XZ
// Identity: proven; own RTTI 0128D6B4 and exact PDB default ctor; original CAIStateGroup_JackOfBladesBase chain; tracked members PObstruction/PShieldThing and own template vtables; Stage1 member donor92/100->retail84/92 after two base vectors shrink8.
// Layout: generated state-group headers flatten CBaseClass polymorphism and tracked members, so local original inheritance and typed members retain real virtual construction. Base20 unchanged; Jack base76 after vector contraction, unaccessed base tail modeled as an external-constructor prefix. Stage1 primitives intentionally uninitialized. No CThing/creature object fields or sizes used.
// NF469 (r467a, ruling r469a): retail's ~CAIStateGroupBase is the implicit one, kept once at 0x008FD288 (Ego_r / FableWin flag it
//   compiler-generated). This local model's implicit copy was not retail's (a lone jmp ~CBaseClass: the model gives Name (+0x0C) no destructor), so the destructor is declared here and the
//   object references 0x008FD288's ??1CAIStateGroupBase@@UAE@XZ like the 640 landed local models; the row's own bytes are unchanged.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CAIBrain; class CCharString; class CThingAICreature; class CWorld; enum EAIStateGroupType; enum EScriptAIPriority;
class CAIBrain;class CCharStringData;class CCharString{public:CCharStringData* PStringData;};enum EScriptAIPriority{SCRIPT_PRIORITY_DEFAULT};
class CAIStateGroupBase:public CBaseClass{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual bool InitCreaturePosition();
    virtual bool AllowPriorityOverlap();
    virtual bool IsStillValid() const;
    virtual const CCharString *GetDebugText() const;
    virtual bool IsTimingCritical() const;
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Cleanup();
    virtual void OnReplace();
    virtual bool IsRunnable();
    virtual void Update() = 0;
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
public: virtual ~CAIStateGroupBase();CAIBrain* PBrain;EScriptAIPriority ScriptAIPriority;CCharString Name;bool Terminated;unsigned char Priority;bool Enabled;CAIStateGroupBase();};template<class T>class CAIStateGroup_WorkBase:public T{};
class CAIStateGroup_JackOfBladesBase:public CAIStateGroupBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual void Cleanup();
    virtual void OnReplace();
    virtual void OnActivate();
    virtual bool IsTimingCritical() const;
protected:
    virtual void SetupArena();
public:unsigned char _unmodeled14[0x4c-0x14];CAIStateGroup_JackOfBladesBase();};
class CBaseObject;class CBaseObjectPointer;class CThing;class CThingCreatureBase;class CBaseIntelligentPointer{public:CBaseIntelligentPointer();virtual ~CBaseIntelligentPointer();CBaseObjectPointer* PData;};template<class T>class CIntelligentPointer:public CBaseIntelligentPointer{public:CIntelligentPointer():CBaseIntelligentPointer(){}virtual ~CIntelligentPointer(){}};
class CAIStateGroup_JackOfBladesStage1:public CAIStateGroup_JackOfBladesBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Update();
    virtual void OnActivate();
protected:
    virtual bool IsRunnable();
public:bool HasAttacked;long ZigZagCounter; CIntelligentPointer<CThing> PObstruction,PShieldThing;CAIStateGroup_JackOfBladesStage1();};
CAIStateGroup_JackOfBladesStage1::CAIStateGroup_JackOfBladesStage1(){}