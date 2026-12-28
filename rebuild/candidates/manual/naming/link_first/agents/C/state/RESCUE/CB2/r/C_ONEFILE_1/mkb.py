R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_1/b/'
HEAD={
'0054b360':('CSlider::~CSlider','the destructor itself','??1CSlider@NUISystem@@UAE@XZ','@Destroy@4','extern "C" void __fastcall Destroy(void* slider);','Destroy(g_slider);','',0),
'0054c1b0':('the deleting destructor of CSlider','the object is released only when bit 0 of the argument is set','??_GCSlider@NUISystem@@UAEPAXI@Z','@DeletingDestructor@12','extern "C" void* __fastcall DeletingDestructor(void* slider, int, unsigned int flags);','Check(DeletingDestructor(g_slider, 0, flags) == g_slider);','flags',0),
'0054c140':('the entry of the class table at +0x04 of a CSlider','it moves the pointer back by 4 and goes on into the deleting destructor','??_ECSlider@NUISystem@@W3AEPAXI@Z','@FromObserver@12','extern "C" void* __fastcall FromObserver(void* observer, int, unsigned int flags);','Check(FromObserver(g_slider + 0x04, 0, flags) == g_slider);','flags',0),
'0054c150':('the entry of the class table at +0x18 of a CSlider','it moves the pointer back by 0x18 and goes on into the deleting destructor','??_ECSlider@NUISystem@@WBI@AEPAXI@Z','@FromActionParam@12','extern "C" void* __fastcall FromActionParam(void* param, int, unsigned int flags);','Check(FromActionParam(g_slider + 0x18, 0, flags) == g_slider);','flags',0),
}
BODY=r'''
static unsigned char g_slider[0x1ec]; static bool g_bad; static void Check(bool good) { if (!good) g_bad = true; }
static char g_log[200]; static int g_n; static void Log(char a, char b) { if (g_n < 190) { g_log[g_n++] = a; g_log[g_n++] = b; } g_log[g_n] = 0; }

// Every block that the function may give back has a letter; free writes f and the letter, operator delete d and the letter
struct Block { void* Memory; char Name; }; static Block g_blocks[24]; static int g_count;
static void Known(void* memory, char name) { g_blocks[g_count].Memory = memory; g_blocks[g_count].Name = name; ++g_count; }
static char NameOf(void* memory) { for (int i = 0; i < g_count; ++i) if (g_blocks[i].Memory == memory) return g_blocks[i].Name; return '?'; }
extern "C" void __cdecl free(void* block) { char name = NameOf(block); if (name != '?') Log('f', name); }   // the C library frees blocks of its own at the end
void operator delete(void* block) { Log('d', NameOf(block)); }

// A counted pointer: object and count block (count, deleter, object)
struct Info { unsigned long Count; void (__fastcall* Deleter)(void*); void* Data; }; struct Counted { void* Data; Info* Info; };
static void __fastcall Deleter(void* data) { Log('D', NameOf(data)); }
static void Count(Info* info, unsigned long count, void* data, char name) { info->Count = count; info->Deleter = Deleter; info->Data = data; Known(info, name); }

// An action: its list of parameters (+0x04) begins with a float target, whose value stands at +0x08
struct Node { Node* Next; Node* Prev; Counted Item; }; struct Param { void* Table; long Type; float Value; }; struct Action { void* Table; Node* Params; };
static Action g_actions[3]; static Node g_paramHeads[3], g_params[3]; static Param g_targets[3]; static Counted g_storage[3]; static Info g_actionInfos[3];
struct List { Node* Head; }; static List g_back, g_select; static Node g_backHead, g_selectHead, g_backNodes[2]; static Info g_backInfos[2]; static int g_objects[2];

// The manager: slot 14 of its class table runs an action
static float g_start; static void* g_table[40]; static void* g_manager = g_table;
extern "C" void* __fastcall GetInstance() { return &g_manager; }
static bool __fastcall RunAction(void* manager, int, Counted* action)
{
    int at = action - g_storage; Check(manager == &g_manager && at >= 0 && at < 3);
    if (at >= 0 && at < 3) { Log('a', (char)('0' + at)); Check(g_targets[at].Value == g_start); }   // the value is there before the action runs
    return true;
}
extern "C" void __fastcall SpriteDestructor(void* sprite) { Check(sprite == g_slider); Log('S', g_slider[0x1ac] == 1 ? '1' : '0'); }   // behind S: the flag Move
extern "C" const float g_epsilon = 0.0001f;

static void Set(int at, float x, float y) { std::memcpy(g_slider + at, &x, 4); std::memcpy(g_slider + at + 4, &y, 4); }
static void Set(int at, void* p) { std::memcpy(g_slider + at, &p, 4); }
static void Run(const char* name, float x, float y, float startX, float startY, int actions, bool back, bool select, unsigned int flags, const char* expected)
{
    int i; g_n = 0; g_log[0] = 0; g_count = 0; g_start = startX; std::memset(g_slider, 0xcd, sizeof g_slider); g_slider[0x1ac] = 0; Known(g_slider, 'X');
    for (i = 0; i < 40; ++i) g_table[i] = (void*)&Unexpected; g_table[14] = (void*)&RunAction;
    Set(0x1a4, x, y); Set(0x1b5, startX, startY);
    for (i = 0; i < 3; ++i) {
        g_targets[i].Value = 99.0f; g_params[i].Item.Data = &g_targets[i]; g_params[i].Next = g_params[i].Prev = &g_paramHeads[i]; g_paramHeads[i].Next = g_paramHeads[i].Prev = &g_params[i]; g_actions[i].Params = &g_paramHeads[i];
        g_storage[i].Data = &g_actions[i]; g_storage[i].Info = &g_actionInfos[i]; Known(&g_actions[i], (char)('0' + i)); Count(&g_actionInfos[i], i == 1 ? 2 : 1, &g_actions[i], (char)('0' + i));   // the second one has another owner
    }
    Known(g_storage, 'V'); Set(0x1c0, actions ? g_storage : 0); Set(0x1c4, actions ? g_storage + actions : 0); Set(0x1c8, actions ? g_storage + 3 : 0);
    g_back.Head = &g_backHead; Known(&g_back, 'B'); Known(&g_backHead, 'H'); g_select.Head = &g_selectHead; g_selectHead.Next = g_selectHead.Prev = &g_selectHead; Known(&g_select, 'L'); Known(&g_selectHead, 'K');
    g_backHead.Next = &g_backNodes[0]; g_backNodes[0].Next = &g_backNodes[1]; g_backNodes[1].Next = &g_backHead; g_backHead.Prev = &g_backNodes[1]; g_backNodes[1].Prev = &g_backNodes[0]; g_backNodes[0].Prev = &g_backHead;
    for (i = 0; i < 2; ++i) { char letter = (char)('p' + i); g_backNodes[i].Item.Data = &g_objects[i]; g_backNodes[i].Item.Info = &g_backInfos[i]; Known(&g_objects[i], letter); Count(&g_backInfos[i], 1, &g_objects[i], letter); Known(&g_backNodes[i], letter); }
    Set(0x1cc, back ? &g_back : 0); Set(0x1d0, select ? &g_select : 0);
    CALL
    if (actions > 1) Check(g_actionInfos[1].Count == 1);
    g_count = 0; if (std::strcmp(g_log, expected)) { std::printf("%s: %s\n   expected %s\n", name, g_log, expected); g_bad = true; }
}

int main()
{
MAIN    if (g_bad) { std::printf("LOW_TEST FAIL\n"); return 1; }
    std::printf("LOW_TEST PASS\n"); return 0;
}
'''
for a,(what,more,sym,tgt,decl,call,fl,_) in HEAD.items():
    t='// Behaviour test for 0x%s, %s: %s. It links the row\'s object, so everything that\n'%(a.upper(),what,more)
    t+='//   this file defines runs: the comparison of the two values, the release of the actions and of the two lists.\n// A slider that stands within 0.0001 of its first value leaves its actions alone; else every action gets the first value back and runs again. Then the two\n//   lists, the actions and the sprite go, each block once.\n'
    t+='//@T %s %s\n'%(sym,tgt)
    for s,n in (('?DELTA_NOTIONAL_ZERO@@3MB','_g_epsilon'),('??1CSprite@NUISystem@@UAE@XZ','@SpriteDestructor@4'),('?GetInstance@CManager@NUISystem@@SIPAV12@XZ','@GetInstance@0')): t+='//@S %s %s\n'%(s,n)
    t+='//@K __ftol2\n'+decl+'\n'+BODY
    B='DpdpfpDqdqfqfHdB'; S='fKdL'; V='D0d0D2d2fV'
    runs=[('moved, both lists',3,4,1,4,3,1,1,'a0a1a2'+B+S+V+'S1'),('not moved',3,4,'3.00005f',4,3,1,0,B+V+'S0'),('only the second part moved',3,4,3,'4.5f',2,0,1,'a0a1'+S+'D0d0fVS1'),('no actions',3,4,7,4,0,0,0,'S1')]
    M=''
    for n,x,y,sx,sy,na,b,s,e in runs:
        for f in ((0,1) if fl else (0,)):
            c=lambda v: v if isinstance(v,str) else '%d.0f'%v
            M+='    Run("%s%s", %s, %s, %s, %s, %d, %s, %s, %d, "%s");\n'%(n,', released' if f else '',c(x),c(y),c(sx),c(sy),na,'true' if b else 'false','true' if s else 'false',f,e+('dX' if f else ''))
    body=t.replace('CALL',call if fl else call+' Check(!flags);').replace('MAIN',M).replace('LOW',a)
    open(R+a+'.cpp','w').write(body)
