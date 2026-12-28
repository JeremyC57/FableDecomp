# mkw.py : b/ROW.cpp for the four rows that wait for a message of one type, from one thing, aimed at this creature
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
HEAD='''// Behaviour test for 0x%(A)s, %(NAME)s. It links the row's object, its copies of AIAction_WaitForMessageCallback (0x0091A670) and
// FindMostRecentMessage (0x0091A5B0) included.
// %(WHAT)s
//@T %(SYM)s @Ask@%(NB)s
//@S ??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z @IsTargettedAtThing@12
//@S ??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z @IsOriginatedByThing@12
//@S ??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z @IsOfType@12
//@S ??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z @TargettedAtThing@12
%(EXTRA)s//@S ?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ @PeekWorld@4
//@S ?IsStopping@CAIStateGroupBase@@IBE_NXZ @IsStopping@4
%(DECL)s

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[8]; static void* g_manager[2] = { 0, &g_nodes[7] }; static void* g_world[0x80 / 4]; static bool g_bad, g_stop; static int g_waits;
static void* g_brain[8]; static void* g_group[0x70 / 4]; static void* g_creature[0xA0 / 4]; static void* g_partner[0xA0 / 4];%(DATA)s
static void Queue(int at, long type, void* const* from, void* const* to)
{
    Node* head = &g_nodes[7]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[8] = (long)from[6]; n->Message[9] = (long)from[7]; n->Message[10] = (long)to[6]; n->Message[11] = (long)to[7];
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsOriginatedByThing(const long* filter, int, const long* message) { return message[8] == filter[0] && message[9] == filter[1]; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
%(STUBS)sextern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" bool __fastcall IsStopping(void* group) { if (group != g_group) g_bad = true; return g_stop; }
static void __fastcall Wait(void* brain) { ++g_waits; if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

%(BODY)s'''
ORIG='//@S ??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z @OriginatedByThing@12\n'
ORIGF='extern "C" void* __fastcall OriginatedByThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }\n'
REM='''//@S ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ @GetPItem@4
//@S ?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z @RemoveMessage@12
//@S ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ @GetWorld@4
'''
REMF='''extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_group + 11) g_bad = true; return pointer[1]; }
extern "C" void* __fastcall GetWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" void __fastcall RemoveMessage(void* manager, int, const long* message) { ++g_removed; g_message = message; if (manager != g_manager) g_bad = true; }
'''
FILL='''    Queue(0, TYPE, g_partner, g_partner); Queue(1, TYPE, g_creature, g_creature); Queue(2, OTHER, g_partner, g_creature); if (there) Queue(3, TYPE, g_partner, g_creature); Queue(4, OTHER, g_partner, g_creature);   // only number 3 is right in all three
'''
IDS='''    g_brain[0] = g_brainTable; g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_partner[6] = (void*)81; g_partner[7] = (void*)72; g_world[0x60 / 4] = g_manager;
'''
def body(T,O,alive):
    a=', bool dead' if alive else ''; s='''static bool Run(const char* what, void* partner, bool there, bool stop%s, int waits, bool want)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[12] = partner; std::memcpy(after, g_group, sizeof after); g_stop = stop; g_waits = g_removed = 0; g_message = 0;
'''%a
    if alive: s+='    ((unsigned char*)g_partner)[0x91] = dead ? 0xFF : 0xFE;\n'
    s+=FILL+'''    bool got = Ask(g_group), good = !g_bad && got == want && g_waits == waits && g_removed == (want ? 1 : 0) && g_message == (want ? g_nodes[3].Message : 0) && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("ROW_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
'''+IDS
    d=', false' if alive else ''
    L=[('the message is there','g_partner','true','false'+d,0,'true'),('no such message','g_partner','false','false'+d,1,'false'),('the group stops','g_partner','true','true'+d,0,'false')]
    if alive: L+=[('nobody to wait for','0','true','false'+d,0,'false'),('the partner is dead','g_partner','true','false, true',0,'false')]
    for w,p,t,st,n,r in L: s+='    if (!Run("%s", %s, %s, %s, %d, %s)) return 1;\n'%(w,p,t,st,n,r)
    return s.replace('TYPE',T).replace('OTHER',O)+'    std::printf("ROW_TEST PASS\\n");\n    return 0;\n}\n'
SELL='''static bool Run(const char* what, bool there, bool stop, int waits)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(after, g_group, sizeof after); g_stop = stop; g_waits = 0;
'''+FILL.replace('TYPE','0x40').replace('OTHER','0x41')+'''    const long* got = Ask(g_group, 0, g_partner); bool good = !g_bad && got == (there && !stop ? g_nodes[3].Message : 0) && g_waits == waits && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("ROW_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
'''+IDS+'''    if (!Run("the answer is there", true, false, 0)) return 1;
    if (!Run("no answer", false, false, 1)) return 1;
    if (!Run("the group stops", true, true, 0)) return 1;
    std::printf("ROW_TEST PASS\\n");
    return 0;
}
'''
Q=[('00919a70','CAIStateGroup_BuyFromSeller::GetSellersReply','One look for an answer (message type TT) from the seller aimed at this creature: the message, or 0 when there is none, and then the brain waits a frame.','4',''),
('00947e20','CAIStateGroup_GoToPub::GetPaymentRequestReplyMessage','One look for a payment request (message type 0x30) from the barman (PBarman, +0x2C) aimed at this creature. Found: it is taken out of the manager, true. Not found: the brain waits a frame, false.','0',''),
('00968460','CAIStateGroup_TavernKeeper::GetPaymentFinishedMessage','One look for a payment request (message type 0x30) from the payee (PPayee, +0x2C) aimed at the tavern keeper, when the payee lives. Found: it is taken out of the manager, true. Else false.','0','a'),
('00968510','CAIStateGroup_TavernKeeper::GetPaymentCancelledMessage','One look for a cancelled payment (message type 0x31) from the payee (PPayee, +0x2C) aimed at the tavern keeper, when the payee lives. Found: it is taken out of the manager, true. Else false.','0','a')]
import re,sys
YES=sys.argv[1]
for a,n,w,_,al in Q:
    sym=re.search(r'// Leaf: (\S+)',open(R+'e/%s.cpp'%a).read())[1]; d=dict(A=a.upper(),NAME=n,WHAT=w.replace('TT',YES),SYM=sym)
    if a=='00919a70': d.update(NB='12',EXTRA=ORIG,DECL='extern "C" const long* __fastcall Ask(void* group, int, const void* seller);',DATA='',STUBS=ORIGF,BODY=SELL.replace('0x40',YES).replace('0x41','0x30'))
    else: d.update(NB='4',EXTRA=('' if al else ORIG)+REM,DECL='extern "C" bool __fastcall Ask(void* group);',DATA=' static int g_removed; static const long* g_message;',STUBS=('' if al else ORIGF)+REMF,BODY=body('0x31' if a=='00968510' else '0x30','0x30' if a=='00968510' else '0x31',al))
    if a in ('00968460','00968510'): d['STUBS']=d['STUBS']
    open(R+'b/%s.cpp'%a,'w').write((HEAD%d).replace('ROW_TEST',a+'_TEST'))
