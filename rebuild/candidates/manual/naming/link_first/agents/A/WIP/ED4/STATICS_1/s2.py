"""E4_STATICS_1, part 2: pairs: the initializer row defines the variable through the shared header, the exit-destructor row includes it"""
import os,sys,glob; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
GM='#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS\n#include "engine/ETCInterfaceType.h"\n#include "engine/CTCAIScratchpad.h"\n\nstd::map<CCharString, std::vector<CCharString> > CTCAIScratchpad::%s;   // 0x%s\n'
NA='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CSYMBOLMAP\n#include "fable_string.h"\n#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE\n#include "engine/NAnimationEvents_CManager.h"\n\nCCountedPointer<NAnimationEvents::CManager> NAnimationEvents::%s;   // 0x%s\n'
MAP='builds the empty STLport map (header node from malloc)'; PTR='the zero stores of its constructor are not needed for static storage'
#   init        exit      variable                       address      Ego_r object   what the initializer does   init size, exit size, second source, text
T=[('0121a110','01228a50','error','','ui_dirtydisc.obj','its constructor does nothing',12,1,'of the statics that Ego_r.pdb has between GConsoleDebugString (0x0121A0F0 here) and DEMO_WORLD_NAME (0x0121A11C, directly behind this function, as 0x0100C52C behind 0x0100C520 there) only `error` has an exit destructor of 1 byte; the others have 60 and 65','''// CDirtyDiscError has no data and does nothing in the PC game: every member function has 1 byte in Ego_r.pdb. The address of the object is used nowhere.
class CDirtyDiscError {
public:
    CDirtyDiscError() { }
    ~CDirtyDiscError() { }
};

static CDirtyDiscError error;
'''),
('0121ae40','012290c0','CAnimationEntry::RegisteredComponentsByToken','013B8C1C','animation_set.obj',MAP,60,84,'the landed 0x005DD670 fills it','''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CAnimationEntry.h"

std::map<CCharString, CIVCountedPointer<CAnimComponentBase> > CAnimationEntry::RegisteredComponentsByToken;   // 0x013B8C1C
'''),
('0121e070','012292e0','CCreatureActionBase::RegisteredActions','013BA8C8','',MAP,60,84,'the landed 0x006F5C10 StatRegisterClass fills it','#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CCREATUREACTIONBASE\n#define FABLE_RETAIL_CCREATUREACTIONBASE_REGISTEREDACTIONS\n#include "engine/CCreatureActionBase.h"\n\nstd::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase> > CCreatureActionBase::RegisteredActions;   // 0x013BA8C8\n'),
('0121e440','01229560','NAnimationEvents::PGameEventManager','013BABB4','',PTR,12,57,'the landed 0x006F90B0 GetGameEventManager reads it',NA%('PGameEventManager','013BABB4')),
('0121e450','012295a0','NAnimationEvents::PSoundEventManager','013BABBC','',PTR,12,57,'the landed 0x006F90C0 GetSoundEventManager reads it',NA%('PSoundEventManager','013BABBC')),
('0121f1a0','01229d00','CTCAIScratchpad::GossipVillages','013BAE50','',MAP,60,84,'the landed 0x008AA1B0 reads it',GM%('GossipVillages','013BAE50')),
('0121f1e0','01229d60','CTCAIScratchpad::GossipFactions','013BAE5C','',MAP,60,84,'the landed 0x008AA410 reads it',GM%('GossipFactions','013BAE5C')),
('01224290','0122aa00','CTexture::BlankTexture','013CB4FC','lib_texture.obj',PTR,12,57,'0x009FBA70 creates a CTexture and stores it here','#define FABLE_RETAIL_CTEXTURE\n#define FABLE_RETAIL_CTEXTURE_BLANKTEXTURE\n#include "engine/CCountedPointer.h"\n#include "engine/CTexture.h"\n\nCCountedPointer<CTexture> CTexture::BlankTexture;   // 0x013CB4FC\n'),
('012244e0','0122ac30','NParticleEngine::PEnvironmentInteraction','013D2E2C','',PTR,12,57,'the landed 0x00AEAB20 SetEnvironmentInteraction stores to it','namespace NParticleEngine { class CAEnvironmentInteraction; }\n#include "engine/CCountedPointer.h"\nnamespace NParticleEngine {\nCCountedPointer<CAEnvironmentInteraction> PEnvironmentInteraction;   // 0x013D2E2C\n}\n')]
ONLY=set(os.environ.get('ONLY','').split())
E={}
for l in open(os.environ['L']+'/egor_inits.tsv'):
    q=l.rstrip('\n').split('\t'); E.setdefault(q[3].split('::')[-1],[]).append(q[2].split('\\')[-1])
def head(n,ad,leaf,a,sz,o,what,kind,src):
    return "// `dynamic %s for '%s''%s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.\n// Name: Ego_r.pdb %s and FableWin.pdb have `dynamic %s for '%s''; second source: %s (kit E4_STATICS_1).\n"%(kind,n,' (0x%s)'%ad if ad else '',what,leaf,a.upper(),sz,o,kind,n.replace('NAnimationEvents::',''),src)
def pair(i,d,n,ad,o,what,s1,s2,src,t):
    o=o or E[n.split('::')[-1]][0]; fresh(i,d)
    t0,nl=rd(path(i)); wr(path(i),head(n,ad,'_$E1',i,s1,o,what+'; registers the exit destructor 0x%s with atexit'%d.upper(),'initializer',src)+t,nl)
    t0,nl=rd(path(d)); wr(path(d),head(n,ad,'_$E2',d,s2,o,'destroys the static at exit','atexit destructor',src)+'// Shape: the variable is defined in the row of its initializer 0x%s; the compiler writes both functions from that definition.\n#include "../src/compiled/%s"\n'%(i.upper(),path(i).split('src/compiled/')[1]),nl)
if __name__=='__main__':
    for x in T:
        if not ONLY or x[0] in ONLY: pair(*x)
    if not ONLY or '0121a6d0' in ONLY:
        fresh('0121a6d0'); n='NUISystem::CHoverable::GAlreadyHovered'; t0,nl=rd(path('0121a6d0'))
        wr(path('0121a6d0'),head(n,'013B8AD4','_$E1','0121a6d0',31,'ui_hoverable.obj','builds the empty STLport list (sentinel node from malloc); registers the exit destructor 0x01228E50 with atexit','initializer','the landed exit destructor 0x01228E50 and the CHoverable member functions use it')+'// Shape: the shared ~_List_base stays out of line (0x0055C300), so the exit destructor only jumps to it; the constructor is inline.\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE\n#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/NUISystem_CScrollBar.h"   // class NUISystem::CHoverable stands in engine/NUISystem_CClickable.h\n\nstd::list<NUISystem::CHoverable*> NUISystem::CHoverable::GAlreadyHovered;   // 0x013B8AD4\n',nl)
    if not ONLY or '0121f740' in ONLY:
        fresh('0121f740'); t0,nl=rd(path('0121f740'))
        wr(path('0121f740'),head('SThingNullName','013BAFCC','_$E1','0121f740',29,'game_script_thing.obj','constructs the default name of a script thing; registers the exit destructor 0x0122A1C0 with atexit','initializer','the string "%%%NULL", and only CGameScriptThing code reads it (0x008CFF60, 0x008CFFE0)')+'#include "fable_string.h"      // CCharString: ctor @ 0x0099EBF0, ~CCharString @ 0x0099EAE0\n\nnamespace {\nCCharString SThingNullName("%%%NULL", -1);    // 0x013BAFCC\n}\n',nl)
