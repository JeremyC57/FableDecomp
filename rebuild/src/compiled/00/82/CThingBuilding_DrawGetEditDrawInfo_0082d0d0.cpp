// 0082d0d0 CThingBuilding::DrawGetEditDrawInfo -- editor label and original object colour
// Leaf: ?DrawGetEditDrawInfo@CThingBuilding@@UBE_NMPAVCEditEngineDrawInfo@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags:
#define CClass CClass_Layout
#include "engine/CClass.h"
#undef CClass
#define CResourceList CResourceList_Layout
#include "engine/CResourceList.h"
#undef CResourceList
#define CDefinitionManager CDefinitionManager_Layout
#include "engine/CDefinitionManager.h"
#undef CDefinitionManager
#define CThingPhysical CThingPhysical_Layout
#include "engine/CThingPhysical.h"
#undef CThingPhysical
#define CThingGameObject CThingGameObject_Layout
#include "engine/CThingGameObject.h"
#undef CThingGameObject
#define CThingCreatureBase CThingCreatureBase_Layout
#include "engine/CThingCreatureBase.h"
#undef CThingCreatureBase
#define CThingAICreature CThingAICreature_Layout
#include "engine/CThingAICreature.h"
#undef CThingAICreature
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CBaseClassNonCopyable:public CBaseClass { protected:virtual ~CBaseClassNonCopyable(); };
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CFailedAllocationHandler { public:virtual ~CFailedAllocationHandler(); };
class CResourceList:public CFailedAllocationHandler {
public:unsigned char unobservedResourceListState[sizeof(CResourceList_Layout)-sizeof(CFailedAllocationHandler)];
};
class CDefString;
class CDefinitionManager:public CResourceList {
public:
    unsigned char unobservedDefinitionManagerState[sizeof(CDefinitionManager_Layout)-sizeof(CResourceList)];
    CDefString GetDefNameFromGlobalIndex(long)const;
};
class CGameDefinitionManager:public CDefinitionManager { };

#pragma pack(push,1)
template<class T>class CBasicString {
protected:T*PData;unsigned char unobservedBasicStringState[9];
public:const T*PeekData()const{return PData;}
};
class CCharStringData {
public:CBasicString<char>Data;protected:long NoRefs;
};
// Naming (NF481 gen): 0x0129AAF4 ?NullChar@CCharString@@1DB (was ?CUnprovenGlobal_0129aaf4@@3QBDB, DATA)
class CCharString {
protected:
    CCharStringData*PStringData;
public:
    CCharString();
    CCharString(const char*,long=-1);
    CCharString(const CCharString&);
    ~CCharString();
    const CCharString& operator=(const CCharString&);
    const char* GetAsCharArray()const { return PStringData==0?(&CCharString::NullChar):PStringData->Data.PeekData(); }
protected: static char const NullChar;  /* NF481: PDB member added to the row's model */ };
// Layout: receiver-only table projection, no full object-size claim.
class CDefStringTable { public:CCharString GetString(long)const; };
extern CDefStringTable GDefStringTable;
class CDefString {
private:
    long TablePos;
public:
    operator CCharString()const { return GDefStringTable.GetString(TablePos); }
};
CCharString __fastcall operator+(const CCharString&,const CCharString&);
CCharString __fastcall operator+(const CCharString&,const char*);
#include "engine/C3DVector.h"
class CRGBColour {
public:
    unsigned char B,G,R,A;
    void Initialise(unsigned char r,unsigned char g,unsigned char b,unsigned char a) {
        B=b;A=a;R=r;G=g;
    }
};
class CEditEngineDrawInfo {
public:
    C3DVector Pos;float Radius;CCharString Fullname;CRGBColour Colour;
    // Layout: remaining original draw-record fields occupy16 unread bytes.
    unsigned char unobservedDrawTail[16];
};
class CClass:public CBaseObject {
public:unsigned char unobservedClassState[sizeof(CClass_Layout)-sizeof(CBaseObject)];
};
class CThing:public CClass {
protected:
    unsigned char unobservedThingPrefix[0x74-sizeof(CClass)];
    CCharString ScriptName;
    unsigned char unobservedThingLinks[0x8c-0x78];
    unsigned short DefGlobalIndex;
    unsigned char unobservedThingTail[0x98-0x8e];
public:
    const CGameDefinitionManager& PeekDefinitionManager()const;
};
class CThingPhysical:public CThing {
public:
    unsigned char unobservedPhysicalState[sizeof(CThingPhysical_Layout)-sizeof(CThing)];
    virtual bool DrawGetEditDrawInfo(float,CEditEngineDrawInfo*)const;
};
class CThingGameObject:public CThingPhysical {
public:unsigned char unobservedGameObjectState[sizeof(CThingGameObject_Layout)-sizeof(CThingPhysical)];
};
class CThingBuilding:public CThingGameObject {
public:virtual bool DrawGetEditDrawInfo(float,CEditEngineDrawInfo*)const;
};
class CThingCreatureBase:public CThingGameObject {
public:unsigned char unobservedCreatureState[sizeof(CThingCreatureBase_Layout)-sizeof(CThingGameObject)];
};
class CThingAICreature:public CThingCreatureBase {
public:
    unsigned char unobservedAICreatureState[sizeof(CThingAICreature_Layout)-sizeof(CThingCreatureBase)];
    virtual bool DrawGetEditDrawInfo(float,CEditEngineDrawInfo*)const;
};
#pragma pack(pop)
bool CThingBuilding::DrawGetEditDrawInfo(float time,CEditEngineDrawInfo* info)const {
    if(CThingPhysical::DrawGetEditDrawInfo(time,info)) {
        info->Fullname=CCharString("")+PeekDefinitionManager().GetDefNameFromGlobalIndex(DefGlobalIndex)+" - "+ScriptName.GetAsCharArray();
        info->Colour.Initialise(0,0,255,255);
        return true;
    }
    return false;
}