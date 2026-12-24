import re
def rd(f): return open(f).read()
def sub(t,o,n,c=1):
    assert t.count(o)==c,(t.count(o),o[:80]); return t.replace(o,n)
P='rebuild/include/engine/'; U='const CParticleUpdateParameters<unsigned long,unsigned long>&'
V={
'GUP':' virtual bool GetUpdateParam(C3DVector&,unsigned long,float,bool,%s,unsigned long);'%U,
'DC':' virtual CPSCBase* DatabaseClone() const;','GCT':' virtual CCharString GetClassTypeName() const;','GT':' virtual EPSCType GetComponentType() const;',
'GST':' virtual EPSCSubType GetComponentSubType() const;','GGN':' virtual CCharString GetGUIName() const;',
'UPD':' virtual void Update(CParticleSystem&,%s,bool&);'%U,'CUP':' virtual void CollectUpdateParameters(CParticleUpdateParameters<unsigned long,unsigned long>&,const unsigned long&);',
'UAP':' virtual void UpdateAddParticle(CParticleSystem&,%s,C3DVector,C3DVector,float);'%U,
'PP':' virtual void PreparePrimitives(const float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,%s,CEnginePrimitiveHandle&);'%U,
'IT':' virtual void InterpolateTo(const CPSCBase&,const float);','RB':' virtual void ReadBinary(CDataInputStream&);','WB':' virtual void WriteBinary(CDataOutputStream&) const;',
'DS':' virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);','DCP':' virtual void DatabaseCopy(const CPSCBase&);',
'ABS':' virtual bool AddToBoundingSphere(C3DBoundingSphere&,const float,CParticleSystem&,%s);'%U,
'GCC':' virtual void GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float);','GPL':' virtual bool GetParticleLifeSecs(float&);',
'GNP':' virtual bool GetNumberOfParticles(float&,const float);','GND':' virtual bool GetNumberOfDecals(float&,const float);','ETE':' virtual void EnterTimelineEnd();',
'GPC':' virtual long GetParticleCount();','GDC':' virtual long GetDecalCount();','INI':' virtual bool Initialise(CIEngine*,CParticleSystem&,%s,CEnginePrimitiveHandle&);'%U,
'ASL':' virtual float GetApproximateSplineLength();','KILL':' virtual void Kill();'}
def blk(vt,rows,extra=''):
    o=' // Every virtual function of the class, in slot order of the retail vftable %s; spellings and access from Ego_r.pdb and FableWin.pdb.\n%s'%(vt,extra)
    for k,s,a in rows: o+='%-150s // slot %d 0x%s\n'%(V[k],s,a)
    return o
E=blk('0x012A002C',[('GUP',1,'00B11BD0'),('DC',2,'00B15B00'),('GCT',3,'00B15A90'),('GT',4,'00B15AB0'),('GST',5,'00B15AC0'),('GGN',6,'00B15AD0'),('UPD',9,'00B11C70'),('CUP',10,'00B158A0'),('IT',14,'00B122C0'),('RB',15,'00B149D0'),('WB',16,'00B12EF0'),('DS',17,'00B13530'),('DCP',18,'00B131E0'),('GCC',20,'00B0FBE0'),('GNP',22,'00B0FBF0'),('GND',24,'00B0FFC0'),('ETE',25,'00B15AF0'),('ASL',31,'00B109B0')],' // The destructor is compiler-made.\n')
f=P+'CPSCEmitterGeneric.h'; t=rd(f)
t=sub(t,'public: virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);\n','public:\n'+E)
a=t.index('#ifdef FABLE_RETAIL_CPSCEMITTERGENERIC_COLLECT_PARAMS_PASS30'); b=t.index('#ifdef FABLE_RETAIL_CPSCEMITTERGENERIC_CTOR'); t=t[:a]+t[b:]
a=t.index(' virtual CPSCBase* DatabaseClone() const;\n virtual CCharString'); b=t.index('#endif\nprivate:',a); t=t[:a]+t[b:]
t=sub(t,' // Opt-in (NF462, ruling r460d; the engine/NParticleEngine_CPSCOrbit.h pattern): the class factory and the members a TU needs to `new`\n // the class (the ctor comes from FABLE_RETAIL_CPSCEMITTERGENERIC_CTOR above). Ego_r.pdb + FableWin.pdb\n',' // Opt-in (NF462, ruling r460d; the engine/NParticleEngine_CPSCOrbit.h pattern): the class factory (the ctor comes from\n // FABLE_RETAIL_CPSCEMITTERGENERIC_CTOR above). Ego_r.pdb + FableWin.pdb\n')
t=sub(t,'RegisterPSCs 0x00AF8170 binds it)\n // and the ten overrides of CPSCBase\'s pure virtuals (DatabaseClone 0x00B15B00 = vtable 0x012A002C slot 2, its only retail reference).\n // Declarations only: the virtuals override CPSCBase slots, no new slot, no layout change.\n','RegisterPSCs 0x00AF8170 binds it).\n // Declaration only.\n')
a=t.index('#ifdef FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE\n'); b=t.index(' };\n}\nFABLE_STATIC'); 
t=t[:a]+'''#ifdef FABLE_RETAIL_CPSCEMITTERGENERIC_UPDATE
 // Opt-in (MC2, row 0x00B11C70): the private ?CalcIsFinishedGeneratingParticles@CPSCEmitterGeneric@NParticleEngine@@ABE_NXZ of both PDBs
 // (out of line, 0x00B10220). Declaration only: no layout change.
    bool CalcIsFinishedGeneratingParticles() const;                                    // 0x00B10220
#endif
'''+t[b:]
open(f,'w').write(t)
R=[('DC',2,'00B1AE70'),('GCT',3,'00B1AE00'),('GT',4,'00B1AE20'),('GST',5,'00B1AE30'),('GGN',6,'00B1AE40'),('UPD',9,'00B18820'),('PP',13,'00B19C60'),('IT',14,'00B18C60'),('RB',15,'00B193D0'),('WB',16,'00B18950'),('DS',17,'00B1A870'),('DCP',18,'00B1A700'),('ABS',19,'00B18AF0'),('GCC',20,'00B187D0'),('ETE',25,'00B1AE60'),('KILL',32,'00B19C20')]
Lb=blk('0x012A0624',R,' // The destructor is compiler-made.\n')
f=P+'CPSCLight.h'; t=rd(f); ds='    virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);\n'
t=sub(t,ds,Lb,2)
t=sub(t,'''    // Ego_r and FableWin virtual signature, retail slot 13 (0x00B19C60).
    virtual void PreparePrimitives(float, const CEnginePrimitivePrepareInfo&, CParticleSystem&,
        const CParticleUpdateParameters<unsigned long, unsigned long>&, CEnginePrimitiveHandle&);
''','')
t=sub(t,'''    float SmoothFadeValue(float) const;
#endif
''','''    float SmoothFadeValue(float) const;
#endif
#ifdef FABLE_RETAIL_CPSCLIGHT_CTOR
    CPSCLight();                                                       // 0x00B1A640 (Ego_r.pdb + FableWin.pdb ??0CPSCLight@NParticleEngine@@QAE@XZ)
#endif
''')
a=t.index('    virtual CPSCBase* DatabaseClone() const;\n'); b=t.index('#endif\n',a); t=t[:a]+t[b:]
t=sub(t,'''    // Opt-in (NF462, ruling r460d; the engine/NParticleEngine_CPSCOrbit.h pattern): the class factory and the members a TU needs to `new`
    // the class. Ego_r''','''    // Opt-in (NF462, ruling r460d; the engine/NParticleEngine_CPSCOrbit.h pattern): the constructor and the class factory. Ego_r''')
t=sub(t,'''RegisterPSCs 0x00AF8170 binds it) and the
    // ten overrides of CPSCBase's pure virtuals (DatabaseClone 0x00B1AE70 = vtable 0x012A0624 slot 2, its only retail reference).
    // Declarations only: the virtuals override CPSCBase slots, no new slot, no layout change.
''','''RegisterPSCs 0x00AF8170 binds it).
    // Declarations only.
''')
open(f,'w').write(t)
R=[('GUP',1,'00B0A6D0'),('DC',2,'00B0F970'),('GCT',3,'00B0F880'),('GT',4,'00B0F8A0'),('GST',5,'00B0F8B0'),('GGN',6,'00B0F8C0'),('UPD',9,'00B0DC20'),('CUP',10,'00B0F210'),('UAP',12,'00B0CAD0'),('PP',13,'00B0C910'),('IT',14,'00B0A920'),('RB',15,'00B0B860'),('WB',16,'00B0B5C0'),('DS',17,'00B0D360'),('DCP',18,'00B0B370'),('GCC',20,'00B0C7B0'),('GPL',21,'00B0F8E0'),('GPC',26,'00B0C830'),('GDC',27,'00B0C8A0'),('INI',28,'00B0A710')]
D='''#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_INLINE
 // NF158 opt-in (row 0x00B0F990 ??_GCPSCUpdateNormal): the destructor body (Ego_r.pdb ??1CPSCUpdateNormal@NParticleEngine@@UAE@XZ,
 // retail 0x00B0CA90: store the vtable, KillAllDecalEmitters, then the members) visible, so the scalar deleting destructor expands it.
 virtual ~CPSCUpdateNormal() { KillAllDecalEmitters(); }
protected:
 void KillAllDecalEmitters();   // 0x00B0C730 (Ego_r + FableWin ?KillAllDecalEmitters@CPSCUpdateNormal@NParticleEngine@@IAEXXZ)
#else
 virtual ~CPSCUpdateNormal();                                         // 0x00B0CA90, both PDBs (slot 0 is 0x00B0F990)
#endif
'''
Nb=blk('0x0129FC1C',R)
f=P+'CPSCUpdateNormal.h'; t=rd(f)
a=t.index('#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_COLLECT_PARAMS_PASS30'); b=t.index('protected:\n float GetCurrentFadeValue()const;',a)
t=t[:a]+Nb+'''#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_CTOR
 CPSCUpdateNormal();                                                  // 0x00B0C9C0 (Ego_r.pdb + FableWin.pdb ??0CPSCUpdateNormal@NParticleEngine@@QAE@XZ)
#endif
'''+D+t[b:]
h=t.index('#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS\n// Add-only')
a=t.index(' virtual void Update(CParticleSystem&',h); b=t.index('#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_ALLOC',h); assert t[a:b].count('\n')==1
t=t[:a]+Nb+' virtual ~CPSCUpdateNormal();                                         // 0x00B0CA90, both PDBs (slot 0 is 0x00B0F990)\n'+t[b:]
a=t.index(' virtual CPSCBase* DatabaseClone() const;\n virtual CCharString',h); b=t.index('#endif\n',a); t=t[:a]+t[b:]
t=sub(t,'''the class factory and the members a TU needs to `new`
 // the class. Ego_r''','''the constructor and the class factory. Ego_r''')
t=sub(t,''' // and the ten overrides of CPSCBase's pure virtuals. Declarations only: the virtuals override CPSCBase slots, no new slot, no layout change.
''',''' // Declarations only.
''')
t=sub(t," || defined(FABLE_RETAIL_CPSCUPDATENORMAL_UPDATE_ADD) || defined(FABLE_RETAIL_CPSCUPDATENORMAL_DATABASE_SERIALISE)","")
t=sub(t,"cannot be combined with the typed view's _DTOR_INLINE / _UPDATE_ADD / _DATABASE_SERIALISE opt-ins","cannot be combined with the typed view's _DTOR_INLINE opt-in")
open(f,'w').write(t)
import glob
def w(a,s): open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],'w').write(s)
T='''// Leaf: ??_G%s@NParticleEngine@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.
// Identity: 0x%s is slot 0 of the vftable 0x%s, which RTTI gives to NParticleEngine::%s, and stands in no other table;
//   the spelling is in Ego_r.pdb and FableWin.pdb.
// Option S thin row: the landed unit 0x%s constructs the class, stores its vftable and emits this function as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/%s"
'''
def thin(a,c,vt,p):
    fp=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%p)[0].split('src/compiled/')[1]; A=a.upper()
    w(a,"// NParticleEngine::%s::`scalar deleting destructor'(unsigned int) -- destroys the component, then deletes it when bit 0 of the flags is set\n"%c+T%(c,A,A,vt,c,p.upper(),fp))
thin('00b15b20','CPSCEmitterGeneric','012A002C','00b103f0'); thin('00b1ae90','CPSCLight','012A0624','00b1a640')
w('00b0fbe0','''// NParticleEngine::CPSCEmitterGeneric::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) -- an emitter costs nothing
// Leaf: ?GetComponentCost@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0FBE0, `ret 10h`. Slot 20 of CPSCEmitterGeneric's vftable 0x012A002C and of no other table; the spelling
//   is in Ego_r.pdb and FableWin.pdb.
#include "engine/CPSCEmitterGeneric.h"

namespace NParticleEngine {
void CPSCEmitterGeneric::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) { }
}
''')
w('00b1ae40','''// NParticleEngine::CPSCLight::GetGUIName() -- the component's editor name: "Light"
// Leaf: ?GetGUIName@CPSCLight@NParticleEngine@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1AE40; returns CCharString by value from the literal, length -1. Slot 6 of CPSCLight's vftable
//   0x012A0624 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING                     // fable_string.h: CCharString(const char*, long length = -1) 0x0099EBF0
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPSCLIGHT_NO_CONTAINERS
#include "fable_string.h"
#include "engine/CPSCLight.h"

CCharString NParticleEngine::CPSCLight::GetGUIName() const
{
    return CCharString("Light", -1);
}
''')
f=glob.glob('rebuild/src/compiled/*/*/*_00b1a640.cpp')[0]; t=rd(f)
a=t.index('class CRGBColour { public:'); b=t.index('CPSCLight::CPSCLight()\n    :')
t=t[:a]+'''#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE               // the complete class of engine/CPSCLight.h
#define FABLE_RETAIL_CPSCLIGHT_CTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR                            // no destructor of its own between CPSCLight and ~CBaseClassNonCopyable
#define FABLE_RETAIL_CPSCBASE_CTOR
#include "engine/CPSCLight.h"

namespace NParticleEngine {
'''+t[b:]
open(f,'w').write(t)
f=glob.glob('rebuild/src/compiled/*/*/*_00b0c9c0.cpp')[0]; t=rd(f)
a=t.index('extern "C" void* __cdecl malloc'); b=t.index('CPSCUpdateNormal::CPSCUpdateNormal()\n    :')
t=t[:a]+'''#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCUPDATENORMAL_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                         // as 0x00B0F990: _List_base::clear is 0x00B0F630
#include "fable_compiler.h"
#include "engine/CPSCUpdateNormal.h"

namespace NParticleEngine {
'''+t[b:]
t=sub(t,'// Leaf: ??0CPSCUpdateNormal\n','// Leaf: ??0CPSCUpdateNormal@NParticleEngine@@QAE@XZ\n')
open(f,'w').write(t)
f=glob.glob('rebuild/src/compiled/*/*/*_00b103f0.cpp')[0]; t=rd(f)
t=sub(t,'#define FABLE_RETAIL_DEF_CLASS_BASE\n','''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPSCBASE_IMPLICIT_DTOR                            // no destructor of its own between here and ~CBaseClassNonCopyable
''')
open(f,'w').write(t)
