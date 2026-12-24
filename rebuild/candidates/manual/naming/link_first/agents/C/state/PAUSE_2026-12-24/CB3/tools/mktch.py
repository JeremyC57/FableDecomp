# mktch.py: the eight row sources and six tests of C_TCHOMES_1 into in/C_TCHOMES_1/src and tests
import os
I=os.environ['L']+'/in/C_TCHOMES_1/'; S={}; T={}
S['004d959d']='''// CTCObstacle::OnKill() -- the thing is killed: delete the steering agent and the navigator interface, if there is an agent
// Leaf: ?OnKill@CTCObstacle@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D959D, 50 bytes, thiscall, slot 14 of the class table 0x0123E28C (RTTI .?AVCTCObstacle@@).
// Name: Ego_r.pdb and FableWin.pdb. Members SteeringAgent +0x0C and PInterface +0x10: Ego_r.pdb.
// Callees: ~CSteeringAgent 0x00A1C950, operator delete 0x00BFE9BC, and slot 23 of PInterface with argument 1, which is the destructor of
//   CObstacleNavigatorExternalInterface (`delete` of a pointer to a class with a virtual destructor).
// Shape: a size-optimised unit (`pop ecx`, `and dword ptr [..],0`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSTEERINGAGENT_DTOR_DECL
#include "engine/CTCObstacle.h"
#include "engine/CSteeringAgent.h"
#include "engine/CObstacleNavigatorExternalInterface.h"

void CTCObstacle::OnKill()
{
    if (SteeringAgent) {
        delete SteeringAgent;
        delete PInterface;
        SteeringAgent = 0;
        PInterface = 0;
    }
}
'''
for a,f,s,c,k in(('0073b110','OnCreate','4','SetupDefaultMode','0x0073AF60'),('0073b120','InitialActivate','5','SetupInitialMode','0x0073AFC0')):
    S[a]=f'''// CTCCreatureModeManager::{f}() -- {c}()
// Leaf: ?{f}@CTCCreatureModeManager@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 5 bytes (`jmp {k}`), slot {s} of the class table 0x01268854 (RTTI .?AVCTCCreatureModeManager@@).
// Name: Ego_r.pdb and FableWin.pdb; so is the callee's, ?{c}@CTCCreatureModeManager@@AAEXXZ {k}.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_CREATE_SLOTS
#include "engine/CTCCreatureModeManager.h"

void CTCCreatureModeManager::{f}()
{{
    {c}();
}}
'''
    T[a]=f'''// Test for 0x{a.upper()} CTCCreatureModeManager::{f}: it calls {c} once, on the same object. The row's own source is compiled in.
#include <stdio.h>
#include "../src/compiled/00/73/CTCCreatureModeManager_{f}_{a}.cpp"
static int calls = 0;
static void* called_on = 0;
void CTCCreatureModeManager::{c}() {{ ++calls; called_on = this; }}
struct Caller : CTCCreatureModeManager {{   // {f} is protected; the call is not a virtual one, so no class table is needed
    void Run() {{ CTCCreatureModeManager::{f}(); }}
}};
int main()
{{
    void* storage[16] = {{ 0 }};
    ((Caller*)storage)->Run();
    if (calls != 1 || called_on != (void*)storage) {{ printf("FAIL_{a}\\n"); return 1; }}
    printf("PASS_{a}\\n");
    return 0;
}}
'''
S['007b7a70']='''// CTCOverheadDisplay::FrameUpdate() -- age the damage, repair and renown values shown over the thing by one frame and erase the expired ones
// Leaf: ?FrameUpdate@CTCOverheadDisplay@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B7A70, 226 bytes, thiscall, slot 9 of the class table 0x0126DA94 (RTTI .?AVCTCOverheadDisplay@@).
// Name: Ego_r.pdb and FableWin.pdb. Members: Ego_r.pdb, at retail's offsets (engine/CTCOverheadDisplay.h).
// Callees: free 0x00BFEA14 (the erased list node). Data: 0x013BAE68, the number of frames that a value stays on the screen. Retail keeps it in an anonymous namespace
//   (VALUE_DISPLAY_DURATION, see 0x0121F220), so no other unit can name it; the name used here is made up and shared with 0x007B7C30.
// Shape: `--value->first` stands inside the comparison: retail converts the new count from the stack before it stores it in the node.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCOverheadDisplay.h"
extern float g_OverheadValueExpiryFrames;               // 0x013BAE68

typedef std::list<std::pair<long, float> > CValueList;

void CTCOverheadDisplay::FrameUpdate()
{
'''+''.join(('    CValueList::iterator value = ' if k=='Damage' else '    value = ')+k+'Values.begin();\n    while (value != '+k+'Values.end()) {\n        if ((float)--value->first <= -g_OverheadValueExpiryFrames)\n            value = '+k+'Values.erase(value);\n        else\n            ++value;\n    }\n' for k in('Damage','Repair','Renown'))+'}\n'
T['007b7a70']='''// Test for 0x007B7A70 CTCOverheadDisplay::FrameUpdate: every value of the three lists is one frame older, and those at or below minus the limit are erased and freed.
// The row's own source is compiled in; `free` and the limit are the test's.
#include <stdio.h>
#include "../src/compiled/00/7b/CTCOverheadDisplay_vfunc9_007b7a70.cpp"
struct Node { Node* next; Node* prev; long first; float second; };      // a list node with its value
float g_OverheadValueExpiryFrames = 2.0f;
static void* g_freed[16]; static int g_nfree, g_armed;
extern "C" void __cdecl free(void* p) { if (g_armed) g_freed[g_nfree++] = p; }   /* spy; nodes below are static */
static Node nodes[3][4];
static void build(void** list, Node* hdr, const long* firsts, int n) {
    *list = hdr; hdr->next = hdr->prev = hdr;
    for (int i = 0; i < n; ++i) { Node* x = &hdr[1 + i]; x->first = firsts[i]; x->second = 0.5f * i;
        x->next = hdr; x->prev = hdr->prev; hdr->prev->next = x; hdr->prev = x; }
}
static int count(void* list) { int c = 0; Node* hdr = (Node*)list; for (Node* x = hdr->next; x != hdr; x = x->next) ++c; return c; }
int main() {
    void* d[sizeof(CTCOverheadDisplay) / 4] = { 0 };                     /* DamageValues +0x0c, RepairValues +0x10, RenownValues +0x14 */
    static const long dmg[3] = { 5, -1, 0 };      /* after --: 4 keep, -2 erase (<= -2), -1 keep */
    static const long rep[1] = { -1 };            /* -2 erase */
    static const long ren[2] = { -5, 10 };        /* -6 erase, 9 keep */
    build(&d[3], nodes[0], dmg, 3); build(&d[4], nodes[1], rep, 1); build(&d[5], nodes[2], ren, 2);
    g_armed = 1; ((CTCOverheadDisplay*)d)->CTCOverheadDisplay::FrameUpdate(); g_armed = 0;
    int ok = g_nfree == 3 && g_freed[0] == &nodes[0][2] && g_freed[1] == &nodes[1][1] && g_freed[2] == &nodes[2][1];
    ok = ok && count(d[3]) == 2 && count(d[4]) == 0 && count(d[5]) == 1;
    ok = ok && nodes[0][1].first == 4 && nodes[0][3].first == -1 && nodes[2][2].first == 9;
    ok = ok && nodes[0][1].next == &nodes[0][3] && nodes[0][3].prev == &nodes[0][1] && nodes[0][3].second == 1.0f;
    printf(ok ? "007b7a70_TEST PASS\\n" : "007b7a70_TEST FAIL\\n"); return ok ? 0 : 1;
}
'''
for a,c,d,e,v,by,x,own,other in(('004db03c','CTCSmashableBase','CTCSmashableBarrier','TCI_SMASHABLE','78 (0x4E)','4 bytes (`push 4Eh; pop eax; ret`)','0x4E','0x0127185C','CTCSmashableBarrier (0x0124017C) and CTCSmashableWindow (0x01240BA4)'),
                 ('007710f0','CTCDegradableBase','CTCDegradableBarrier','TCI_DEGRADABLE','103 (0x67)','6 bytes (`mov eax,67h; ret`)','0x67','0x01287F2C','CTCDegradableBarrier (0x0126A6A4)')):
    sm=a=='004db03c'
    S[a]=f'''// {c}::GetInterfaceType() const -- the component's interface type: {v}
// Leaf: ?GetInterfaceType@{c}@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {by}.
// Name: Ego_r.pdb and FableWin.pdb, which have this function for the base class only. Slot 21 of the class's own table {own} (RTTI .?AV{c}@@);
//   {other} inherit{'' if sm else 's'} it, and the row had the name of {d} before.
'''+('''#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)                                    // the unit is size-optimised (push / pop for the constant)
#include "engine/CTCSmashableBase.h"
''' if sm else '''#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDegradableBase.h"
''')+f'''
ETCInterfaceType {c}::GetInterfaceType() const
{{
    return {e};
}}
'''
    p='00/4d/CTCSmashableBarrier_GetInterfaceType_004db03c.cpp' if sm else '00/77/CTCDegradableBarrier_GetInterfaceType_007710f0.cpp'
    T[a]=f'''// Test for 0x{a.upper()} {c}::GetInterfaceType: it returns the class's interface type {x}.
// The row's own source is compiled in. The body reads no member, so no constructor (and no class table) is needed.
#include <stdio.h>
#include "../src/compiled/{p}"
int main()
{{
    void* storage[16] = {{ 0 }};
    const {c}* p = (const {c}*)storage;
    if ((long)p->{c}::GetInterfaceType() != {x}) {{ printf("{a}_TEST FAIL\\n"); return 1; }}
    printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
S['008b8900']='''// CCreatureAction_LeapLong::Clone() const -- a copy of the action
// Leaf: ?Clone@CCreatureAction_LeapLong@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8900, 59 bytes, thiscall, slot 11 of the class table 0x0127A9EC (RTTI .?AVCCreatureAction_LeapLong@@).
// Name: Ego_r.pdb and FableWin.pdb. Callees: operator new (0x118 bytes), the base's copy constructor ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0.
// Shape: the class's implicit copy constructor, expanded in place: base copy, this class's table, then the one byte Landed at +0x114.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCREATUREACTION_LEAPLONG_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LEAPLONG_NATURAL_TAIL
#include "engine/CCreatureAction_LeapLong.h"

CCreatureActionBase* CCreatureAction_LeapLong::Clone() const
{
    return new CCreatureAction_LeapLong(*this);
}
'''
t=open('rebuild/src/compiled/00/4d/CTCSmashableBarrier_Alloc_004dc6fe.cpp').read()
def r(a,b):
    global t; assert t.count(a)==1,a; t=t.replace(a,b)
r('#define FABLE_RETAIL_CTCBASE\n#include "engine/CTCBase.h"\n','#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CTCSmashableBase.h"\n')
r('class CTCSmashableBarrier : public CTCBase {','class CTCSmashableBarrier : public CTCSmashableBase {        // Fable.exe RTTI; the base declares GetInterfaceType 0x004DB03C')
r('    virtual ETCInterfaceType GetInterfaceType() const;\n','')
r('private:\n    unsigned char Members[0x18 - 0xC];              // the class\'s own members (not modelled); sizeof(CTCSmashableBarrier) = 0x18\n','')
r('re-authored on the shared engine/CTCBase.h as the 0x004D393C pattern, same bytes (CTCBase is the\n//   first base, so the upcast needs no adjustment)','re-authored on shared headers as the 0x004D393C pattern, same bytes (CTCBase is the\n//   first base, so the upcast needs no adjustment); since C_TCHOMES_1 the class derives from engine/CTCSmashableBase.h, which has all 0x18 bytes')
S['004dc6fe']=t
T['004d959d']='''// Test for 0x004D959D CTCObstacle::OnKill: without a steering agent nothing happens; with one, the agent is destroyed and freed, the navigator interface is deleted
// through its virtual destructor if there is one, and both members are cleared. The row's own source is compiled in.
#include <stdio.h>
#include <stdlib.h>
#include "../src/compiled/00/4d/CPoolSurfaceOwner004d959d_ReleaseDefaultPoolSurfaces_004d959d.cpp"
static int g_dtor = 0, g_free = 0, g_release = 0; static unsigned g_flag = 99; static void* g_freed = 0;
CSteeringAgent::~CSteeringAgent() { ++g_dtor; }
void __cdecl operator delete(void* p) { ++g_free; g_freed = p; }
struct Table {                                     // slot 23 of the interface's class table: the deleting destructor
    virtual void v00(){} virtual void v01(){} virtual void v02(){} virtual void v03(){} virtual void v04(){} virtual void v05(){} virtual void v06(){} virtual void v07(){}
    virtual void v08(){} virtual void v09(){} virtual void v10(){} virtual void v11(){} virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
    virtual void v16(){} virtual void v17(){} virtual void v18(){} virtual void v19(){} virtual void v20(){} virtual void v21(){} virtual void v22(){}
    virtual void* v23(unsigned flags) { ++g_release; g_flag = flags; return this; }
};
static void* agent[0x80];
static void* make_agent()                          // the destructor above also destroys the agent's three lists, +0x0c to +0x14: give it empty ones
{
    for (int i = 3; i < 6; ++i) { void** node = (void**)malloc(16); node[0] = node[1] = node; agent[i] = node; }
    return agent;
}
int main()
{
    Table table; void* o[5] = { 0, 0, 0, 0, &table };                      // SteeringAgent +0x0c, PInterface +0x10
    CTCObstacle* p = (CTCObstacle*)o;
    p->CTCObstacle::OnKill();
    if (g_dtor || g_free || g_release || o[4] != (void*)&table) { printf("004d959d_TEST FAIL\\n"); return 1; }
    o[3] = make_agent(); p->CTCObstacle::OnKill();
    if (g_dtor != 1 || g_free != 1 || g_freed != (void*)agent || g_release != 1 || g_flag != 1 || o[3] || o[4]) { printf("004d959d_TEST FAIL\\n"); return 1; }
    o[3] = make_agent(); p->CTCObstacle::OnKill();
    if (g_dtor != 2 || g_free != 2 || g_release != 1 || o[3]) { printf("004d959d_TEST FAIL\\n"); return 1; }
    printf("004d959d_TEST PASS\\n"); return 0;
}
'''
for k,v in S.items(): open(I+'src/'+k+'.cpp','w').write(v)
for k,v in T.items(): open(I+'tests/'+k+'.cpp','w').write(v)
print(len(S),len(T))
