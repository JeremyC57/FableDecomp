# mkb.py : b/*.cpp, the seven new tests (common parts once)
import os
R=os.path.dirname(os.path.abspath(__file__))+'/b/'
LIST='''struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[6]; static void* g_manager[2] = { 0, &g_nodes[5] }; static void* g_world[0x80 / 4]; static bool g_bad;
static void* g_brain[8]; static void* g_group[0x70 / 4]; static void* g_creature[0x170 / 4];
static void Queue(int at, long type, long low, long high, long fromLow, long fromHigh)
{
    Node* head = &g_nodes[5]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[8] = fromLow; n->Message[9] = fromHigh; n->Message[10] = low; n->Message[11] = high;
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
'''
SL='''//@S ??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z @IsTargettedAtThing@12
//@S ??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z @IsOfType@12
//@S ??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z @TargettedAtThing@12
'''
SW='//@S ?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ @PeekWorld@4\n'
SI='//@S ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ @GetPItem@4\n'
def w(a,t): open(R+a+'.cpp','w').write(t)
w('006af290','''// Behaviour test for 0x006AF290, CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&). It links the row's object.
// The filter takes both halves of the thing's id (+0x18), writes nothing else, reads nothing of the filter, and gives back its own address.
//@T ??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z @Construct@12
extern "C" void* __fastcall Construct(void* filter, int, const void* thing);

int main()
{
    static unsigned long thing[0x40 / 4], was[0x40 / 4], filter[4]; int i, turn;
    for (turn = 0; turn < 2; ++turn) {
        for (i = 0; i < 0x40 / 4; ++i) was[i] = thing[i] = (turn ? 0x9A000000ul : 0x01000000ul) + i;
        std::memset(filter, 0xCD, sizeof filter);
        void* back = Construct(filter + 1, 0, thing);
        if (back != filter + 1 || filter[0] != 0xCDCDCDCD || filter[1] != was[6] || filter[2] != was[7] || filter[3] != 0xCDCDCDCD || std::memcmp(thing, was, sizeof was) != 0) {
            std::printf("006af290_TEST FAIL turn %d\\n", turn); return 1;
        }
    }
    std::printf("006af290_TEST PASS\\n");
    return 0;
}
''')
def drunk(a,fn,sig,decl,extra_s,extra,head,run):
    w(a,head+'//@T %s @%s@8\n'%(sig,fn)+SL+SW+extra_s+decl+LIST+'''struct Entry { long Key; void* Component; };
static unsigned char g_drunk[0x10], g_other[0x10]; static Entry g_entries[3] = { { 0xC2, g_other }, { 0xC3, g_drunk }, { 0xC4, g_other } };
'''+extra+run)
RUN0='''    void* before[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(before, g_group, sizeof before); std::memset(g_drunk, 0xCD, sizeof g_drunk); g_drunk[0xC] = drunk;
    Queue(0, 0x14, 71, 73, 71, 72); Queue(1, 0x15, 71, 72, 0, 0); Queue(2, 0x14, 70, 72, 71, 72); if (aimed) Queue(3, 0x14, 71, 72, 5, 5);   // only the last one is a player interaction aimed at this creature
'''
drunk('009226b0','IsStillValid','?IsStillValid@CAIStateGroup_Drunk@@UBE_NXZ','extern "C" bool __fastcall IsStillValid(const void* group, int);\n\n','','',
'''// Behaviour test for 0x009226B0, CAIStateGroup_Drunk::IsStillValid. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// The group stays valid while the creature's drunkenness component (interface 0xC3) says drunk (+0x0C) and no player interaction (message type 0x14) is aimed at the
// creature. A message that comes from the creature, or one of the same type for another thing, does not count. The group is not written.
''','''static bool Run(const char* what, bool aimed, bool drunk, bool want)
{
'''+RUN0+'''    bool got = IsStillValid(g_group, 0), good = !g_bad && got == want && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("009226b0_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_creature[0x38 / 4] = (void*)8; g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 3;
    if (!Run("drunk, no message", false, true, true) || !Run("sober", false, false, false) || !Run("drunk, message", true, true, false) || !Run("sober, message", true, false, false)) return 1;
    std::printf("009226b0_TEST PASS\\n");
    return 0;
}
''')
drunk('00922600','IsRunnable','?IsRunnable@CAIStateGroup_Drunk@@UAE_NXZ','extern "C" bool __fastcall IsRunnable(void* group, int);\n\n','//@S ?PeekCurrentStateGroupName@CAIBrain@@QBEPBVCCharString@@XZ @PeekName@4\n','static void* g_name; extern "C" void* __fastcall PeekName(void* brain) { if (brain != g_brain) g_bad = true; return g_name; }\n',
'''// Behaviour test for 0x00922600, CAIStateGroup_Drunk::IsRunnable. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// The group can start when no player interaction (message type 0x14) is aimed at the creature, the brain runs no state group, and the creature has a drunkenness
// component (interface 0xC3) that says drunk (+0x0C). A message from the creature, or one of the same type for another thing, does not count. The group is not written.
''','''static bool Run(const char* what, bool aimed, bool named, bool there, bool drunk, bool want)
{
'''+RUN0+'''    g_name = named ? g_other : 0; g_creature[0x38 / 4] = (void*)(there ? 8 : 0xFFFFFFF7);
    bool got = IsRunnable(g_group, 0), good = !g_bad && got == want && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("00922600_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 3;
    if (!Run("drunk", false, false, true, true, true) || !Run("sober", false, false, true, false, false) || !Run("message", true, false, true, true, false)
        || !Run("another group runs", false, true, true, true, false) || !Run("no component", false, false, false, true, false)) return 1;
    std::printf("00922600_TEST PASS\\n");
    return 0;
}
''')
w('0092c5a0','''// Behaviour test for 0x0092C5A0, CAIStateGroup_MinionSleep::IsStillValid. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// False when the creature has a village and an attack (message type 4) is aimed at it, when it sleeps in a bed (mode 13) more than 0.1 from BedPos (+0x3C, height not
// counted), when it died (event 6) or was hit (event 1), and when the bed (+0x14) is gone or dead (+0x91 bit 0). Otherwise true. The group is not written.
//@T ?IsStillValid@CAIStateGroup_MinionSleep@@UBE_NXZ @IsStillValid@8
'''+SL+SW+SI+'''//@S ?HasEventOfType@CTCEntityEvents@@QBE_NW4EEventType@NEntityEvents@@@Z @HasEventOfType@12
//@S ?GetPos@CThing@@QBEABVC3DVector@@XZ @GetPos@4
//@S ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ @GetCurrentMode@4
//@S ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ @GetPVillage@4
extern "C" bool __fastcall IsStillValid(const void* group, int);

'''+LIST+'''struct Entry { long Key; void* Component; };
static int g_member, g_modes, g_events, g_other;
static Entry g_entries[7] = { { 0x22, &g_other }, { 0x23, &g_member }, { 0x24, &g_other }, { 0x31, &g_modes }, { 0x32, &g_other }, { 0x42, &g_events }, { 0x43, &g_other } };
static unsigned char g_bed[0xA0]; static bool g_village, g_far; static long g_mode, g_event; static float g_pos[3];
extern "C" void* __fastcall GetPVillage(void* member) { if (member != &g_member) g_bad = true; return g_village ? &g_other : 0; }
static unsigned long __fastcall GetType(void*) { return g_mode; }
static void Never() { Unexpected(); }
static void* g_modeTable[8] = { (void*)&Never, (void*)&GetType, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never }; static void* g_modeObject[2] = { g_modeTable, 0 };
extern "C" void* __fastcall GetCurrentMode(void* modes) { if (modes != &g_modes) g_bad = true; return g_modeObject; }
extern "C" const float* __fastcall GetPos(void* thing) { if (thing != g_creature) g_bad = true; return g_pos; }
extern "C" bool __fastcall HasEventOfType(void* events, int, long type) { if (events != &g_events || (type != 1 && type != 6)) g_bad = true; return type == g_event; }
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_group + 5) g_bad = true; return pointer[1]; }

static bool Run(const char* what, bool aimed, bool village, long mode, float dx, float dy, long event, int bed, bool want)
{
    void* before[0x70 / 4]; float place[3] = { 10.0f, 20.0f, 30.0f };
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[6] = bed ? g_bed : 0; std::memcpy(g_group + 15, place, sizeof place); std::memcpy(before, g_group, sizeof before);
    Queue(0, 4, 71, 73, 71, 72); Queue(1, 5, 71, 72, 0, 0); if (aimed) Queue(2, 4, 71, 72, 5, 5);   // only the last one is an attack aimed at this creature
    g_bed[0x91] = bed == 2 ? 0x0D : 0x0C; g_village = village; g_mode = mode; g_event = event; g_pos[0] = 10.0f + dx; g_pos[1] = 20.0f + dy; g_pos[2] = 99.0f;
    bool got = IsStillValid(g_group, 0), good = !g_bad && got == want && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("0092c5a0_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_creature[0x24 / 4] = (void*)0x20008; g_creature[0x28 / 4] = (void*)4; g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 7;
    if (!Run("asleep at the bed", false, true, 13, 0.0625f, 0.0625f, 0, 1, true) || !Run("attack", true, true, 13, 0, 0, 0, 1, false) || !Run("attack, no village", true, false, 13, 0, 0, 0, 1, true)
        || !Run("off the bed in x", false, true, 13, 0.125f, 0, 0, 1, false) || !Run("off the bed in y", false, true, 13, 0, -0.125f, 0, 1, false) || !Run("off the bed in both", false, true, 13, 0.09375f, 0.09375f, 0, 1, false)
        || !Run("far, not in bed", false, true, 12, 50, 50, 0, 1, true) || !Run("died", false, true, 13, 0, 0, 6, 1, false) || !Run("hit", false, true, 13, 0, 0, 1, 1, false)
        || !Run("no bed", false, true, 13, 0, 0, 0, 0, false) || !Run("dead bed", false, true, 13, 0, 0, 0, 2, false)) return 1;
    std::printf("0092c5a0_TEST PASS\\n");
    return 0;
}
''')
w('0091cdc0','''// Behaviour test for 0x0091CDC0, CAIStateGroup_MinionReactToNoise::IsRunnable. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// More than 120 seconds after FrameOfLastInteraction (+0x24): false, nothing else is asked. A group that investigates already (+0x20): true. Else a thing that was heard
// (perception component, interface 0x34, +0x32) inside the creature's home starts it, unless a "dealing with noise in house" message (type 0x1F) is aimed at the home:
// NoisePosition (+0x14) is taken, the message is sent for two seconds, +0x20 is set and FoundNoiseMaker (+0x21) cleared.
//@T ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ @IsRunnable@8
'''+SL+SI+'''//@S ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ @PeekWorld@4
//@S ?GetPos@CThing@@QBEABVC3DVector@@XZ @GetPos@4
//@S ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ @GetPerceivedThing@4
//@S ?GetFrame@CWorld@@SIJXZ @GetFrame@0
//@S ?IsPointInside@CThingBuilding@@QBE_NABVC3DVector@@@Z @IsPointInside@12
//@S ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z @AddMessage@40
//@S ?ConstantFPS@CMainGameComponent@@1JA _ConstantFPS
//@K __ftol2
extern "C" bool __fastcall IsRunnable(void* group, int);

'''+LIST+'''struct Entry { long Key; void* Component; };
extern "C" long ConstantFPS = 30;
static unsigned char g_perceive[0x40]; static int g_other; static Entry g_entries[3] = { { 0x33, &g_other }, { 0x34, g_perceive }, { 0x35, &g_other } };
static long g_frame; static void* g_home[16]; static void* g_noise; static float g_noisePos[3] = { 1.5f, -2.5f, 3.5f }; static bool g_inside; static int g_sent;
extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_creature + 0x168 / 4) g_bad = true; return pointer[1]; }
extern "C" void* __fastcall GetPerceivedThing(void* perceive) { if (perceive != g_perceive) g_bad = true; return g_noise; }
extern "C" const float* __fastcall GetPos(void* thing) { if (thing != &g_noise) g_bad = true; return g_noisePos; }
extern "C" bool __fastcall IsPointInside(void* home, int, const float* pos) { if (home != g_home || std::memcmp(pos, g_noisePos, 12) != 0) g_bad = true; return g_inside; }
extern "C" void* __fastcall AddMessage(void* manager, int, long type, unsigned long life, const float* pos, void* from, void* to, float sight, float hearing, long extra)
{
    ++g_sent; if (manager != g_manager || type != 0x1F || life != 60 || std::memcmp(pos, g_noisePos, 12) != 0 || from != g_creature || to != g_home || sight != 0 || hearing != 0 || extra != 0) g_bad = true;
    return 0;
}

static bool Run(const char* what, long frame, bool investigates, bool noise, bool home, bool aimed, bool heard, bool inside, bool starts, bool want)
{
    void* after[0x70 / 4]; long last = 1000;
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[9] = (void*)last; ((unsigned char*)g_group)[0x20] = investigates; std::memcpy(after, g_group, sizeof after);
    if (starts) { std::memcpy(after + 5, g_noisePos, 12); ((unsigned char*)after)[0x20] = 1; ((unsigned char*)after)[0x21] = 0; }
    Queue(0, 0x1F, 81, 83, 81, 82); Queue(1, 0x1E, 81, 82, 0, 0); Queue(2, 0x1F, 71, 72, 81, 82); if (aimed) Queue(3, 0x1F, 81, 82, 5, 5);   // only the last one is this kind of message aimed at the home
    g_frame = frame; g_noise = noise ? &g_noise : 0; g_creature[0x16C / 4] = home ? g_home : 0; std::memset(g_perceive, 0xCD, sizeof g_perceive); g_perceive[0x32] = heard; g_inside = inside; g_sent = 0;
    bool got = IsRunnable(g_group, 0), good = !g_bad && got == want && g_sent == (starts ? 1 : 0) && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("0091cdc0_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_home[6] = (void*)81; g_home[7] = (void*)82; g_world[0x60 / 4] = g_manager;
    g_creature[0x24 / 4] = (void*)0x100000; g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 3;
    if (!Run("a noise at home", 1000, false, true, true, false, true, true, true, true) || !Run("the last frame of the two minutes", 4600, false, true, true, false, true, true, true, true)
        || !Run("too late", 4601, false, true, true, false, true, true, false, false) || !Run("too late, investigates", 4601, true, true, true, false, true, true, false, false)
        || !Run("investigates", 1000, true, true, true, false, true, true, false, true) || !Run("no noise", 1000, false, false, true, false, true, true, false, false)
        || !Run("no home", 1000, false, true, false, false, true, true, false, false) || !Run("known already", 1000, false, true, true, true, true, true, false, false)
        || !Run("not heard", 1000, false, true, true, false, false, true, false, false) || !Run("outside", 1000, false, true, true, false, true, false, false, false)) return 1;
    std::printf("0091cdc0_TEST PASS\\n");
    return 0;
}
''')
w('009683a0','''// Behaviour test for 0x009683A0, CAIStateGroup_TavernKeeper::GetPaymentRequest. It links the row's object, its copies of AIAction_WaitForMessageCallback (0x00969760)
// and FindMostRecentMessage (0x008D46D0) included.
// One look for a payment request (message type 0x30) aimed at the tavern keeper. Found: PaymentRequestMessage (+0x64) is that message, PPayee (+0x2C) its sender when that is
// an AI creature (all five low bits of the type flags +0x6C) and nobody otherwise, JugSlot (+0x5C) its extra data; true. Not found: the brain waits a frame; false.
//@T ?GetPaymentRequest@CAIStateGroup_TavernKeeper@@QAE_NXZ @GetPaymentRequest@8
'''+SL+SW+SI+'''//@S ?IsStopping@CAIStateGroupBase@@IBE_NXZ @IsStopping@4
//@S ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z @SetPItem@12
//@S ??0CBaseIntelligentPointer@@QAE@XZ @PointerCtor@4
//@S ??1CBaseIntelligentPointer@@UAE@XZ @PointerDtor@4
extern "C" bool __fastcall GetPaymentRequest(void* group, int);

'''+LIST+'''static bool g_stop; static int g_waits, g_made, g_gone; static void* g_sender[0x80 / 4];
extern "C" bool __fastcall IsStopping(void* group) { if (group != g_group) g_bad = true; return g_stop; }
extern "C" void* __fastcall GetPItem(void** pointer) { return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { pointer[1] = item; }
extern "C" void* __fastcall PointerCtor(void** pointer) { ++g_made; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void** pointer) { ++g_gone; pointer[1] = (void*)0xDDDDDDDD; }
static void __fastcall Wait(void* brain) { ++g_waits; if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, bool stop, bool aimed, bool sender, unsigned long flags, bool payee, int waits, bool want)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(after, g_group, sizeof after);
    Queue(0, 0x30, 71, 73, 71, 72); Queue(1, 0x2F, 71, 72, 0, 0); if (aimed) Queue(2, 0x30, 71, 72, 5, 5);   // only the last one is a payment request aimed at this creature
    g_nodes[2].Message[15] = 7; g_nodes[2].Message[19] = (long)(sender ? g_sender : 0); g_sender[0x6C / 4] = (void*)flags; g_stop = stop; g_waits = g_made = g_gone = 0;
    if (want) { after[12] = payee ? g_sender : 0; after[23] = (void*)7; after[25] = g_nodes[2].Message; } else if (!stop) after[25] = 0;
    bool got = GetPaymentRequest(g_group, 0), good = !g_bad && got == want && g_waits == waits && g_made == g_gone && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("009683a0_TEST FAIL %s\\n", what);
    return good;
}

int main()
{
    g_brain[0] = g_brainTable; g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    if (!Run("a request", false, true, true, 0xFF, true, 0, true) || !Run("the sender is no AI creature", false, true, true, 0x0F, false, 0, true) || !Run("no sender", false, true, false, 0xFF, false, 0, true)
        || !Run("no request", false, false, true, 0xFF, false, 1, false) || !Run("the group stops", true, true, true, 0xFF, false, 0, false)) return 1;
    std::printf("009683a0_TEST PASS\\n");
    return 0;
}
''')
w('00969760','''// Behaviour test for 0x00969760, CAIStateGroupBase::AIAction_WaitForMessageCallback with the filter "of this type and aimed at this thing". It links the row's object.
// A group that stops gives 1 before anything is asked. Else the newest message that fits is written to the caller's place (null when there is none): found gives 2.
// Not found: the brain waits a frame, a group that stops now gives 1, repeat "callback" (2) gives 4, repeat "until finished" (1) looks again.
//@T ??$AIAction_WaitForMessageCallback@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z @WaitForMessage@20
//@S ??$FindMostRecentMessage@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CMessageEventManager@@QBEPBVCMessageEvent@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@Z @FindMessage@12
'''+SW+'''//@S ?IsStopping@CAIStateGroupBase@@IBE_NXZ @IsStopping@4
extern "C" int __fastcall WaitForMessage(void* group, int, int repeat, const void* filter, void** message);

static void* g_group[8]; static void* g_brain[8]; static void* g_world[0x80 / 4]; static int g_manager, g_filter[2], g_message; static bool g_bad;
static char g_log[24]; static int g_n, g_looks, g_foundAt, g_stopAt, g_asked;
static void Log(char c) { if (g_n < 23) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" bool __fastcall IsStopping(void* group) { Log('?'); if (group != g_group) g_bad = true; return ++g_asked == g_stopAt; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" void* __fastcall FindMessage(void* manager, int, const void* filter) { Log('F'); if (manager != &g_manager || filter != g_filter) g_bad = true; return ++g_looks == g_foundAt ? &g_message : 0; }
static void __fastcall Wait(void* brain) { Log('W'); if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, int repeat, int foundAt, int stopAt, const char* log, int want, void* place)
{
    void* message[3] = { (void*)0x11111111, (void*)0x22222222, (void*)0x33333333 }; g_n = g_looks = g_asked = 0; g_log[0] = 0; g_foundAt = foundAt; g_stopAt = stopAt;
    int got = WaitForMessage(g_group, 0, repeat, g_filter, message + 1);
    bool good = !g_bad && got == want && std::strcmp(g_log, log) == 0 && message[0] == (void*)0x11111111 && message[1] == place && message[2] == (void*)0x33333333;
    if (!good) std::printf("00969760_TEST FAIL %s (%s, %d)\\n", what, g_log, got);
    return good;
}

int main()
{
    g_group[1] = g_brain; g_brain[0] = g_brainTable; g_world[0x60 / 4] = &g_manager;
    if (!Run("stops at once", 1, 1, 1, "?", 1, (void*)0x22222222) || !Run("there", 2, 1, 0, "?F", 2, &g_message) || !Run("one look", 2, 0, 0, "?FW?", 4, 0)
        || !Run("the third look", 1, 3, 0, "?FW?FW?F", 2, &g_message) || !Run("stops while it waits", 1, 0, 3, "?FW?FW?", 1, 0) || !Run("one look, stops", 2, 0, 2, "?FW?", 1, 0)) return 1;
    std::printf("00969760_TEST PASS\\n");
    return 0;
}
''')
