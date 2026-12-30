"""b9.py: the prepared texts that keep their code: a head comment of one form, code from s0 (own changes named here)"""
import re
exec(open('b4.py').read().split("W('00771230'")[0])
def C(r,title,note='',code=None,names=N,flags=''):
    t=open('s0/%s.cpp'%r,encoding='latin1').read(); lf=re.search(r'^// Leaf: *(\S+)',t,re.M); lf=lf and lf[1]
    if r=='0045087c': lf='?_M_erase@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@2@@Z'
    c=code or '\n'.join(l for l in t.split('\n') if not l.startswith('//')).strip('\n')
    c=re.sub(r' *// (frame pointer kept in this TU|retyped onto.*)','',c)
    h='// %s\n%s// Leaf: %s\n// Name: %s.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, SIZE bytes.\n'%(title,flags,lf,names,r.upper())
    h+=''.join('// '+l+'\n' for l in note.split('\n') if l)
    open('v/%s.cpp'%r,'w').write(h+c+'\n')
TR='Body: the shared template of stlport/fable_map.h, instantiated on the proven types.'
CO='Body: the shared template of stlport/fable_containers.h, instantiated on the proven types.'
C('004426e0','CMiniMapDisplay::`scalar deleting destructor\'(unsigned int)','Unit: thin row of 0x0082A460, the constructor: that file writes the class table and with it this function.',names='all three PDBs')
C('0051a080','NThingMap::CThingMapManager::`scalar deleting destructor\'(unsigned int)','Unit: thin row of 0x005191E0, the constructor: that file writes the class table and with it this function.',names='all three PDBs')
C('00450774','std::_Rb_tree<ECombatCreatureType, pair<const ECombatCreatureType, long>, ..>::_M_erase(node) -- frees a node and everything below it',TR)
C('0045087c','std::_Rb_tree<EOpinionAttitudeType, pair<const EOpinionAttitudeType, bool>, ..>::_M_erase(node) -- frees a node and everything below it',TR)
C('00450930','std::_Rb_tree<EWeaponClass, EWeaponClass, _Identity, ..>::_M_erase(node) -- frees a node and everything below it',TR+' The tree is a set<EWeaponClass>.')
C('0048bc40','CThing::IsIncludedInThingScans() const -- in the scans, activated, alive and not in limbo (the state bits of +0x91)','Most callers expand it; 0x005800D6, 0x005C0D9D, 0x0065F6DA and 0x0065F744 call it. Body: engine/CThing.h, the alive test as IsAlive().',names='all three PDBs',code=open('s0/0048bc40.cpp').read().split("test cl,1`).\n")[1].strip())
C('004aa610','std::__copy(CIntelligentPointer<CThing>* first, last, result, random access) -- copies the pointers one by one',CO+'\nCallees: CBaseIntelligentPointer::GetPItem 0x00A01B50, SetPItem 0x00A01B90.',flags='')
C('004ae9d0','CNetworkClient::Update(long, unsigned long, unsigned long) -- a local game takes over the frame number and the two checksums','',names='all three PDBs',code='''#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#include "engine/CNetworkClient.h"

void CNetworkClient::Update(long frame, unsigned long checksum1, unsigned long checksum2)
{
    if (LocalGame) {
        LocalFrame = frame;
        Checksum1 = checksum1;
        Checksum2 = checksum2;
    }
}''')
C('004e8bff','std::uninitialized_fill_n(CDefIndex* first, unsigned int n, const CDefIndex& value) -- n copies of the value into raw memory',CO,flags='// Flags: /Gr\n')
f=open('s0/00518850.cpp',encoding='latin1').read(); 
C('00518850','CThingSearchTools::GetAllThings(filter, result) const for things in a quest region with a component inside an area','The filter is CFilter_Bind3<CThingFilter_IsInQuestOrNullQuest, CThingFilter_HasTC, CThingFilter_InArea>, the result a vector<const CThing*>.\nIts one caller is CWorldMap::GetMapNavigationAreaInit 0x0050A650. Callees: PeekClassList 0x0049C770, the three filters 0x006A7C60, 0x006A80A0,\n0x006A7990, vector<const CThing*>::_M_insert_overflow 0x0049C370. Body: the member template of engine/CThingSearchTools.h.',names='all three PDBs')
C('0056d5c0','std::_Rb_tree<NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, ..>::_M_insert(x, y, value, w) -- a new node below y',TR)
C('0056dab0','std::pair<const long, vector<NUISystem::CMenuEntry*> >::pair(const pair<long, vector<NUISystem::CMenuEntry*> >&) -- copies the number and the vector',CO)
C('0057f929','std::__copy_ptrs(CHeroMarriageInfo* first, last, result, __false_type) -- passes the range to std::__copy 0x0057F29E',CO+' The callee is only declared.',code='''#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)
namespace std {
template <> CHeroMarriageInfo* FABLE_FASTCALL __copy<CHeroMarriageInfo*, CHeroMarriageInfo*, int>(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const random_access_iterator_tag&, int*);
template CHeroMarriageInfo* FABLE_FASTCALL __copy_ptrs<CHeroMarriageInfo*, CHeroMarriageInfo*>(CHeroMarriageInfo*, CHeroMarriageInfo*, CHeroMarriageInfo*, const __false_type&);
}''')
C('0057feb1','std::_Rb_tree<void*, pair<void* const, float>, ..>::_M_lower_bound(key) const -- the first node whose key is not less',TR)
C('0059266b','std::__copy(CTCInventory::CContextSensitiveItem* first, last, result, random access) -- assigns the items one by one',CO+' Caller: the __copy_ptrs of the same type 0x00592D0A.')
C('00592d0a','std::__copy_ptrs(CTCInventory::CContextSensitiveItem* first, last, result, __false_type) -- passes the range to std::__copy 0x0059266B',CO)
C('00592d68','std::__copy_ptrs(CFadeInFadeOutBase* first, last, result, __false_type) -- passes the range to std::__copy 0x005926CE',CO+' The callee is only declared.')
C('005ba81b','std::__copy_ptrs(pair<EClothingSuitPart, NUISystem::CComponent*>* first, last, result, __false_type) -- passes the range to std::__copy 0x005BA371',CO+' The callee is only declared.')
C('005bac98','std::_Rb_tree<long, pair<const long, CEnginePrimitiveHandle>, ..>::_M_lower_bound(key) const -- the first node whose key is not less',TR)
C('005bad11','std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, _Identity, ..>::_M_lower_bound(key) const -- the first node whose key is not less',TR+' The tree is a set<EClothingSuitPart>.')
C('005bad36','std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, _Identity, ..>::_M_upper_bound(key) const -- the first node whose key is greater',TR+' The tree is a set<EClothingSuitPart>.',code='''#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
enum EClothingSuitPart;
template std::_Rb_tree_node<EClothingSuitPart> * std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart>, std::less<EClothingSuitPart>, std::allocator<EClothingSuitPart> >::_M_upper_bound(EClothingSuitPart const&) const;''')
open('v/004dce57.cpp','w').write(open('s0/004dce57.cpp').read()); open('v/0052c610.cpp','w').write(open('s0/0052c610.cpp').read())
W('004dce88','CTCSoundAtmosphereVillage::`scalar deleting destructor\'(unsigned int) -- destroys the component; frees it when bit 0 is set','??_GCTCSoundAtmosphereVillage@@UAEPAXI@Z',28,'CTCBASE','engine/CTCBase.h','''class CTCSoundAtmosphere : public CTCBase {
public:
    CTCSoundAtmosphere(CThing& thing);                                   // 0x007F5370
    virtual ~CTCSoundAtmosphere();                                       // 0x004DB47D
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x004DCE6F
    virtual void OnInitialActivate();                                    // slot 6, 0x007F53A0
    virtual bool HasFrameUpdate() const;                                 // slot 8, 0x004DCE75
    virtual void FrameUpdate();                                          // slot 9, 0x007F53B0
    virtual float GetGain(const CCharString& name) = 0;                  // slot 28, pure in the class table 0x01271DFC
};

class CTCSoundAtmosphereVillage : public CTCSoundAtmosphere {
public:
    CTCSoundAtmosphereVillage(CThing& thing) : CTCSoundAtmosphere(thing) { }
    virtual CCharString GetClassTypeName() const;                        // slot 22
    virtual void OnInitialActivate();                                    // slot 6, 0x007F50B0
    virtual float GetGain(const CCharString& name);                      // slot 28, 0x007F5150
};

// Fidelity: scaffolding, not retail: makes one component, so that the compiler writes the constructor (row 0x004DCE57), the class table 0x0124111C
// and with it this function.
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCSoundAtmosphereVillage(thing);
}
}''','Callees: ~CTCSoundAtmosphere 0x004DB47D (the destructor of this class is implicit and expanded), operator delete 0x00BFE9BC.\nNo shared header has the two classes; members and slots as in all three PDBs and in the class table.',opt=SZ)
C('004dce57','CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing& thing) -- the base constructor 0x007F5370, then the class table 0x0124111C','Unit: thin row of 0x004DCE88, the deleting destructor of the class: that file holds the constructor inline and writes it beside the class table.',names='all three PDBs',code='#include "../src/compiled/00/4d/CTCSoundAtmosphereVillage_scalardeletingdestructor_004dce88.cpp"')
C('0052c610',"CThingManager::`scalar deleting destructor'(unsigned int)",'Unit: thin row of 0x00523540, the constructor: that file writes the class table 0x01245C44 and with it this function.',names='all three PDBs',code='#include "../src/compiled/00/52/CThingManager_CThingManager_00523540.cpp"')
import shutil,glob
for f in glob.glob('fixed/*.cpp'): shutil.copy(f,'v/')      # four texts by hand, not those of b1.py and b5.py
