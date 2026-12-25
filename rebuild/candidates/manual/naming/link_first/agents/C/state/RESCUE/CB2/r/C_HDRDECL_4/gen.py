import glob,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
def rep(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
show=lambda f: subprocess.run(['git','-C',S+'/wt_cb2_g','show','origin/FullDecomp-C:rebuild/'+f],capture_output=True,text=True).stdout
t=show('include/engine/CThingBuilding.h')
t=rep(t,"""#ifdef FABLE_RETAIL_CTHINGBUILDING_SETISAVAILABLEFORRESIDENCY_DECL
""","""#ifdef FABLE_RETAIL_CTHINGBUILDING_CTOR
    // Opt-in (row 0x0052AC10 CThingBuilding::Alloc, which expands it; needs FABLE_RETAIL_CTHINGBUILDING and FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR):
    // FableWin.pdb ??0CThingBuilding@@QAE@XZ. Body only: no layout change.
public:
    CThingBuilding() : CThingGameObject(3), ForceOpenCount(0) { OverrideAutomaticLocking = false; }
#endif
#ifdef FABLE_RETAIL_CTHINGBUILDING_OVERRIDES
    // Opt-in (row 0x0052AC10, whose object holds the class table): the overrides of the retail vftable 0x0124509C that the opt-ins above
    // leave undeclared. Spellings: Ego_r.pdb and FableWin.pdb. The destructor is compiler generated and stays undeclared (slot 0 0x005299A0
    // calls ~CThingGameObject 0x00838A00). Declarations only: an override adds no slot and no layout.
public:
    virtual bool WorldUpdate();                                          // slot 19
    virtual bool IsEntitySerialisable() const;                           // slot 22
    virtual bool DrawGetEditDrawInfo(float, CEditEngineDrawInfo*) const; // slot 25
    virtual bool DrawGetThingDisplayInformation(CThingDrawInformation*) const;                   // slot 34
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);          // slot 36
#ifndef FABLE_RETAIL_CTHINGBUILDING_VSLOTS
    virtual bool DrawIsDisplayingInformation() const;                    // slot 33, 0x0082D070
    virtual bool IsAffectedByDamage() const;                             // slot 47, 0x00529990
    virtual unsigned long GetProperties() const;                         // slot 48, 0x0082D0B0
#endif
#ifndef FABLE_RETAIL_CTHINGBUILDING_DEFINITION
    virtual long GetMaterialOnHitByMelee() const;                        // slot 70, 0x0082D6B0
    virtual long GetFloorMaterial() const;                               // slot 40, 0x0082D7D0
    virtual bool UseHighDetailQuadTree() const;                          // 0x0082D870
protected:
    virtual bool OnCreate();                                             // slot 8, 0x0082D6F0
    virtual CDefPointer<const class CMaterialDef> PeekPMaterial() const; // 0x0082D5C0
public:
#endif
#endif
#ifdef FABLE_RETAIL_CTHINGBUILDING_SETISAVAILABLEFORRESIDENCY_DECL
""")
a='class CThingBuilding : public CThingGameObject {\n'
t=rep(t,a,'#if defined(FABLE_RETAIL_CTHINGBUILDING_OVERRIDES) && !defined(FABLE_RETAIL_CTHINGBUILDING_DEFINITION)\n#include "engine/CDefPointer.h"\n#endif\n'+a)
open(R+'inc/engine/CThingBuilding.h','w').write(t)
v=open(glob.glob(G+'src/compiled/00/52/*_005299c0.cpp')[0]).read(); i=v.index('#define'); j=v.index('#include "fable_string.h"')
D=v[i:j].replace('CTHINGVILLAGE_CTOR','CTHINGBUILDING').replace('CTHINGVILLAGE_OVERRIDES','CTHINGBUILDING_CTOR').replace('CTHINGVILLAGE_CURRENTGRAPHIC','CTHINGBUILDING_OVERRIDES').replace('#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR\n','').replace('#define FABLE_RETAIL_CTHING_OPERATORDELETE\n','#define FABLE_RETAIL_CTHING_OPERATORDELETE\n#define FABLE_RETAIL_CTHING_OPERATORNEW\n')
s=open(glob.glob(G+'src/compiled/00/52/*_0052ac10.cpp')[0]).read(); i=s.index('#define FABLE_RETAIL_CTHING\n'); j=s.index('CClass* __fastcall CThingBuilding::Alloc()')
open(R+'e/0052ac10.cpp','w').write(s[:i]+D+'#include "fable_string.h"\n#include "engine/CThingBuilding.h"\n\n'+s[j:])
