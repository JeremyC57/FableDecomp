# C_CAMPT_1: ctor and deleting destructor of CTCCameraPointScripted on shared headers
import subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; G=S+'/wt_cb4_t'; I=L+'in/C_R3HDR_1/'
def show(p): return subprocess.run(['git','show','origin/FullDecomp-C:'+p],cwd=G,capture_output=True,check=True).stdout.decode()
def out(h,t):
    for d in (I+'hdr/',L+'q/engine/'): os.makedirs(d,exist_ok=True); open(d+h,'w',newline='').write(t)
t=show('rebuild/include/engine/CTCCameraPointGeneralCase.h'); nl='\r\n' if '\r\n' in t else '\n'
def ins(a,x,after):
    global t
    x=x.replace('\n',nl); a=a.replace('\n',nl); assert t.count(a)==1,(t.count(a),a); t=t.replace(a,a+x if after else x+a)
ins(' virtual void UpdateActiveCameraPosition();                           // 34 0x004D3A32\nprivate:\n bool IsAngleValid()const;','',1)
k=' virtual void UpdateActiveCameraPosition();                           // 34 0x004D3A32\n'.replace('\n',nl)
i=t.index(k,t.index(' virtual bool IsLeafCriteriaMet();'))+len(k)
t=t[:i]+'''#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR
// Opt-in (row 0x0075CC60, the constructor of the leaf CTCCameraPointScripted): the constructor and the two virtuals that the block above does
// not declare, so that a leaf's table names the function each slot of retail's table holds. Names: Ego_r.pdb / FableWin.pdb. Declarations only.
 virtual class C3DVector GetActiveCameraPosition()const;              // 35 0x0075C1E0
public:
 virtual void OnSerialise(CPersistContext&,bool);                     //  1 0x0075C670
 CTCCameraPointDefinitionBase(CThing&);                               // 0x0075C180
#endif
'''.replace('\n',nl)+t[i:]
out('CTCCameraPointGeneralCase.h',t)
out('CTCCameraPointScripted.h','''#ifndef FABLE_ENGINE_CTCCAMERAPOINTSCRIPTED_H
#define FABLE_ENGINE_CTCCAMERAPOINTSCRIPTED_H
// CTCCameraPointScripted : CTCCameraPointDefinitionBase (Ego_r.pdb struct_layouts_egor.tsv, 136 bytes, RTTI base CTCCameraPointDefinitionBase).
// Members: Ego_r.pdb. Virtual functions: Ego_r.pdb / FableWin.pdb, in the slots of Fable.exe's class table 0x01269C84. The PDBs also list
// SetHeightDeltaZ, SetLeafDataInWindow and GetLeafDataFromWindow; Fable.exe's table keeps the base functions in slots 31 and 32, so the
// class does not declare them here. The deleting destructor 0x0075F290 (slot 0) is implicit.
// Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE and FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR.
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointGeneralCase.h"
class CTCCameraPointScripted : public CTCCameraPointDefinitionBase {
public:
    enum EEditorPointAcquisionType { };                                  // the enumerators are in no name set
    CTCCameraPointScripted(CThing&);                                     // 0x0075CC60
    virtual bool HasFrameUpdate() const;                                 //  8 0x0075EE10
    virtual bool Validate(CCharString&) const;                           // 17 0x0075CDF0
    virtual CCharString GetClassTypeName() const;                        // 22 0x0075EDD0
    virtual ECameraPointType GetCameraPointType() const;                 // 28 0x0075EDF0
    virtual bool IsLeafCriteriaMet();                                    // 29 0x0075EE00
    virtual void OnSerialseLeaf(CPersistContext&);                       // 33 0x0075D320
private:
    C3DVector StartPos;                                                  // +0x40
    C3DVector EndPos;                                                    // +0x4c
    C3DVector LookPos;                                                   // +0x58
    C3DVector LookPosEnd;                                                // +0x64
    unsigned __int64 ThingUID;                                           // +0x70
    EEditorPointAcquisionType PAT;                                       // +0x78
    float TransitionTime;                                                // +0x7c
    bool LookDirSet;                                                     // +0x80
    bool StartPosSet;                                                    // +0x81
    bool EndPosSet;                                                      // +0x82
};
FABLE_STATIC_ASSERT(sizeof(CTCCameraPointScripted) == 0x88);
#endif
''')
o=[x for x in subprocess.run(['git','ls-files','rebuild/src/compiled/00/75/*_0075cc60.cpp'],cwd=G,capture_output=True,text=True).stdout.split()][0]
t=show(o)
a=t.index('// Local model: no engine header'); b=t.index('CTCCameraPointScripted::CTCCameraPointScripted(CThing& thing)\n')
t=t[:a]+'''// Unit: it also makes the deleting destructor 0x0075F290, a row of its own that includes this file.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR
#include "engine/CTCCameraPointScripted.h"

'''+t[b:].replace('PAT(EDITOR_POINT_ACQUISITION_0)','PAT((EEditorPointAcquisionType)0)')
t=t.replace('// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).\n','')
t=t.replace('(CThing*)','(CThing&)')
open(I+'src/0075cc60.cpp','w').write(t)
open(I+'src/0075f290.cpp','w').write('''// CTCCameraPointScripted scalar deleting destructor -- destroy, then free the block if bit 0 of the flags is set; slot 0 of the class table 0x01269C84
// Leaf: ??_GCTCCameraPointScripted@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F290, 30 bytes (`ret 4`). Callees: CTCBase::~CTCBase 0x00686830 (the destructors of
// CTCCameraPointScripted and CTCCameraPointDefinitionBase are implicit), operator delete 0x00BFE9BC.
// Unit: the compiler makes it where the class table is stored, in the constructor's file.
#include "../src/compiled/'''+o.split('compiled/')[1]+'''"
''')
