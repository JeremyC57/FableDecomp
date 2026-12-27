# writes b/ROW.cpp of the history rows from shared pieces (each test stands alone in the kit)
import os
C=os.environ['L']+'/r/C_CONSOLE_1/b/'
TYPES='''struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
'''
ASSIGN='''static int g_assigned, g_emptied;
extern "C" Data** __fastcall AssignString(Data** to, int, Data** from) { ++g_assigned; *to = *from; return to; }
'''
EMPTY='''extern "C" Data** __fastcall AssignText(Data** to, int, const char* text) { if (!text || *text) std::exit(3); ++g_emptied; *to = 0; return to; }
'''
# kinds: one letter a node from the newest on, u = a user entry, m = a message
HIST='''static Data g_texts[8] = { { "0", 1 }, { "1", 1 }, { "2", 1 }, { "3", 1 }, { "4", 1 }, { "5", 1 }, { "6", 1 }, { "7", 1 } }, g_front = { "front", 5 }, g_back = { "back", 4 };
static Node g_nodes[9];   // the last one used is the end of the list
static int Build(Console& c, const char* kinds)
{
    int n = (int)std::strlen(kinds);
    std::memset(g_nodes, 0xCD, sizeof g_nodes); std::memset(&c, 0xCD, sizeof c);
    for (int i = 0; i <= n; ++i) {
        g_nodes[i].Next = &g_nodes[i == n ? 0 : i + 1]; g_nodes[i].Prev = &g_nodes[i ? i - 1 : n];
        if (i < n) { g_nodes[i].Value.Text = &g_texts[i]; g_nodes[i].Value.User = kinds[i] == 'u'; g_nodes[i].Value.Cursor = 100 + i; }
    }
    c.Front.Text = &g_front; c.Front.User = false; c.Front.Cursor = 5; c.Back.Text = &g_back; c.Back.User = false; c.Back.Cursor = 4;
    c.History = &g_nodes[n]; c.HistoryMode = false; c.Guess = false;
    return n;
}
static void Show(Console& c, int i) { c.Front.Text = &g_texts[i]; c.Front.User = true; c.Front.Cursor = 100 + i; }
'''
def w(a,desc,ln,body): open(C+a+'.cpp','w').write('// Behaviour test for 0x%s, CConsole::%s. It links the row\'s object.\n'%(a.upper(),desc)+''.join('//@%s\n'%x for x in ln)+body)
AS='S ??4CCharString@@QAEABV0@ABV0@@Z @AssignString@12'; AT='S ??4CCharString@@QAEABV0@PBD@Z @AssignText@12'
w('009ea5a0','ResetCommandLineBuffers()\n// Both command lines become empty (no text, no user entry, cursor 0), the guess and history modes end, and nothing else changes'.replace('\n','.\n',1),['T @Reset@4 ?ResetCommandLineBuffers@CConsole@@AAEXXZ',AT],TYPES+'''extern "C" void __fastcall Reset(Console* console);

static int g_emptied;
'''+EMPTY+'''
int main()
{
    Data text = { "x", 1 };
    for (int modes = 0; modes < 4; ++modes) {
        Console c, want;
        std::memset(&c, 0xCD, sizeof c);
        c.Front.Text = c.Back.Text = &text; c.HistoryMode = (modes & 1) != 0; c.Guess = (modes & 2) != 0;
        want = c;
        want.Front.Text = want.Back.Text = 0; want.Front.User = want.Back.User = false; want.Front.Cursor = want.Back.Cursor = 0; want.HistoryMode = want.Guess = false;
        g_emptied = 0;
        Reset(&c);
        if (g_emptied != 2 || std::memcmp(&c, &want, sizeof c)) { std::printf("009ea5a0_TEST FAIL modes %d\\n", modes); return 1; }
    }
    std::printf("009ea5a0_TEST PASS\\n");
    return 0;
}
''')
w('009ea660','RevertToUserEntry().\n// Out of a guess or out of the history the saved line comes back into the front line, and only the mode that was looked at first ends (the guess before the\n// history). Without a mode the front line becomes empty',['T @Revert@4 ?RevertToUserEntry@CConsole@@AAEXXZ',AS,AT],TYPES+'''extern "C" void __fastcall Revert(Console* console);

'''+ASSIGN+EMPTY+'''
int main()
{
    Data front = { "front", 5 }, back = { "back", 4 };
    for (int modes = 0; modes < 4; ++modes) for (int user = 0; user < 2; ++user) {
        Console c, want;
        std::memset(&c, 0xCD, sizeof c);
        c.Front.Text = &front; c.Front.User = !user; c.Front.Cursor = 5; c.Back.Text = &back; c.Back.User = user != 0; c.Back.Cursor = 4;
        c.HistoryMode = (modes & 1) != 0; c.Guess = (modes & 2) != 0;
        want = c;
        if (modes) {
            want.Front.Text = &back; want.Front.User = user != 0; want.Front.Cursor = 4;
            if (modes & 2) want.Guess = false; else want.HistoryMode = false;
        } else { want.Front.Text = 0; want.Front.User = false; want.Front.Cursor = 0; }
        g_assigned = g_emptied = 0;
        Revert(&c);
        if (g_assigned != (modes ? 1 : 0) || g_emptied != (modes ? 0 : 1) || std::memcmp(&c, &want, sizeof c)) { std::printf("009ea660_TEST FAIL modes %d\\n", modes); return 1; }
    }
    std::printf("009ea660_TEST PASS\\n");
    return 0;
}
''')
w('009ea980','PrevInHistory().\n// The position goes to the next older user entry, which is copied into the front line; messages are passed over. Without one the position stays',['T @Prev@4 ?PrevInHistory@CConsole@@AAEXXZ',AS],TYPES+'''extern "C" void __fastcall Prev(Console* console);

'''+ASSIGN+HIST+'''
static bool Run(const char* kinds, int from, int to)   // to: the entry that must be shown, -1 = none
{
    Console c; int n = Build(c, kinds);
    c.Position = &g_nodes[from];
    Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
    if (to >= 0) { Show(want, to); want.Position = &g_nodes[to]; }
    g_assigned = 0;
    Prev(&c);
    return n == (int)std::strlen(kinds) && g_assigned == (to >= 0) && !std::memcmp(&c, &want, sizeof c) && !std::memcmp(nodes, g_nodes, sizeof nodes);
}

int main()
{
    bool ok = Run("", 0, -1) && Run("u", 0, -1) && Run("u", 1, -1) && Run("uu", 0, 1) && Run("umu", 0, 2) && Run("umu", 1, 2) && Run("umm", 0, -1) && Run("mmmuuu", 0, 3)
           && Run("mmmuuu", 3, 4) && Run("mmmuuu", 5, -1) && Run("mmmuuu", 6, -1);
    std::printf(ok ? "009ea980_TEST PASS\\n" : "009ea980_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009ea9e0','NextInHistory().\n// The position goes to the next newer user entry, which is copied into the front line; messages are passed over. Without one the position ends at the newest\n// line, and RevertToUserEntry is called once',['T @Next@4 ?NextInHistory@CConsole@@AAEXXZ',AS,'S ?RevertToUserEntry@CConsole@@AAEXXZ @Revert@4'],TYPES+'''extern "C" void __fastcall Next(Console* console);

'''+ASSIGN+'''static int g_reverted; static Console* g_console; static Node* g_position;
extern "C" void __fastcall Revert(Console* console) { ++g_reverted; if (console != g_console) std::exit(3); g_position = console->Position; }
'''+HIST+'''
static bool Run(const char* kinds, int from, int to)   // to: the entry that must be shown, -1 = none
{
    Console c; Build(c, kinds);
    c.Position = &g_nodes[from];
    Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
    if (to >= 0) Show(want, to);
    want.Position = &g_nodes[to >= 0 ? to : 0];
    g_assigned = g_reverted = 0; g_console = &c; g_position = 0;
    Next(&c);
    return g_assigned == (to >= 0) && g_reverted == (to < 0) && (to >= 0 || g_position == &g_nodes[0]) && !std::memcmp(&c, &want, sizeof c) && !std::memcmp(nodes, g_nodes, sizeof nodes);
}

int main()
{
    bool ok = Run("", 0, -1) && Run("u", 0, -1) && Run("u", 1, 0) && Run("uu", 1, 0) && Run("umu", 2, 0) && Run("umu", 3, 2) && Run("mmu", 2, -1) && Run("mmm", 3, -1)
           && Run("uuummm", 6, 2) && Run("uuummm", 2, 1) && Run("uuummm", 0, -1);
    std::printf(ok ? "009ea9e0_TEST PASS\\n" : "009ea9e0_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009eab80','SetHistoryMode().\n// The position goes to the newest user entry, which is copied into the front line, and the history mode begins. Without a user entry the position is the end of\n// the list and the mode stays as it was',['T @SetMode@4 ?SetHistoryMode@CConsole@@AAEXXZ',AS],TYPES+'''extern "C" void __fastcall SetMode(Console* console);

'''+ASSIGN+HIST+'''
static bool Run(const char* kinds, int to)   // to: the entry that must be shown, -1 = none
{
    for (int mode = 0; mode < 2; ++mode) {
        Console c; int n = Build(c, kinds);
        c.HistoryMode = mode != 0;
        Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
        if (to >= 0) { Show(want, to); want.HistoryMode = true; }
        want.Position = &g_nodes[to >= 0 ? to : n];
        g_assigned = 0;
        SetMode(&c);
        if (g_assigned != (to >= 0) || std::memcmp(&c, &want, sizeof c) || std::memcmp(nodes, g_nodes, sizeof nodes)) return false;
    }
    return true;
}

int main()
{
    bool ok = Run("", -1) && Run("u", 0) && Run("m", -1) && Run("uu", 0) && Run("mu", 1) && Run("mmmmu", 4) && Run("mmmmm", -1) && Run("mumu", 1);
    std::printf(ok ? "009eab80_TEST PASS\\n" : "009eab80_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009eac80','ScrollToHistoryBeginning().\n// The visible window begins at the newest line and spans as many lines as fit on the screen, or the whole list when it is shorter. The number of lines on the\n// screen is compared as an unsigned number, so a negative one shows the whole list',['T @Scroll@4 ?ScrollToHistoryBeginning@CConsole@@AAEXXZ'],TYPES+'''extern "C" void __fastcall Scroll(Console* console);

'''+HIST+'''
static bool Run(const char* kinds, long lines, int finish)
{
    Console c; Build(c, kinds);
    c.LinesOnScreen = lines;
    Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
    want.Start = &g_nodes[0]; want.Finish = &g_nodes[finish];
    Scroll(&c);
    return !std::memcmp(&c, &want, sizeof c) && !std::memcmp(nodes, g_nodes, sizeof nodes);
}

int main()
{
    bool ok = Run("", 0, 0) && Run("", 9, 0) && Run("u", 0, 0) && Run("u", 1, 1) && Run("umumumu", 3, 3) && Run("umumumu", 6, 6) && Run("umumumu", 7, 7) && Run("umumumu", 8, 7)
           && Run("umumumu", 0, 0) && Run("umumumu", -2, 7);
    std::printf(ok ? "009eac80_TEST PASS\\n" : "009eac80_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009eaf80','AddCommandLineToHistory(line).\n// A copy of the line becomes the newest one of the list. A list that holds 256 lines or more loses its oldest line first: the line\'s deleting destructor is called\n// with 0 and its node is given back once. Then the window is scrolled to the beginning, once',
['T @Add@12 ?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z','S ??0CBaseClass@@QAE@XZ @BaseConstructor@4','S ??0CCharString@@QAE@ABV0@@Z @CopyString@12','S ?ScrollToHistoryBeginning@CConsole@@AAEXXZ @Scroll@4','K _malloc _free'],
TYPES+'''extern "C" void __fastcall Add(Console* console, int, const Line* line);

static void* g_freed[4];
static int g_frees, g_bases, g_copies, g_scrolls, g_deleted, g_bad;
static bool g_watch;
static Console g_console;
static Node* g_oldest; static Node* g_newest;
extern "C" void __cdecl free(void* p) { if (p && g_watch) { if (g_deleted != 1) g_bad = 1; if (g_frees < 4) g_freed[g_frees] = p; ++g_frees; } }   // notes the block and gives nothing back
extern "C" void* __fastcall BaseConstructor(void* base) { ++g_bases; return base; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { ++g_copies; *to = *from; return to; }
extern "C" void __fastcall Scroll(Console* console) { if (console != &g_console || g_copies != 1) g_bad = 1; ++g_scrolls; g_newest = console->History->Next; }
static void* __fastcall DeleteLine(Line* line, int, unsigned flags) { if (line != &g_oldest->Value || flags != 0 || g_frees || g_copies) g_bad = 1; ++g_deleted; return line; }
static void* g_lineTable[] = { (void*)&DeleteLine };

static bool Run(int n)
{
    Node* nodes = new Node[n + 1]; Data text = { "line", 4 };
    Line line; std::memset(&line, 0xCD, sizeof line); line.Text = &text; line.User = (n & 1) != 0; line.Cursor = 7;
    for (int i = 0; i <= n; ++i) {
        nodes[i].Next = &nodes[i == n ? 0 : i + 1]; nodes[i].Prev = &nodes[i ? i - 1 : n];
        nodes[i].Value.Table = i == n ? 0 : g_lineTable; nodes[i].Value.Text = 0; nodes[i].Value.User = false; nodes[i].Value.Cursor = i;
    }
    std::memset(&g_console, 0xCD, sizeof g_console); g_console.History = &nodes[n];
    Console want = g_console; Line same = line;
    g_oldest = n ? &nodes[n - 1] : 0; g_newest = 0; g_frees = g_bases = g_copies = g_scrolls = g_deleted = g_bad = 0;
    g_watch = true; Add(&g_console, 0, &line); g_watch = false;
    int gone = n >= 256 ? 1 : 0;
    if (g_bad || g_deleted != gone || g_frees != gone || (gone && g_freed[0] != g_oldest) || g_bases != 1 || g_copies != 1 || g_scrolls != 1) return false;
    if (std::memcmp(&g_console, &want, sizeof want) || std::memcmp(&line, &same, sizeof line)) return false;
    Node* end = &nodes[n]; Node* first = end->Next;
    if (first != g_newest || (first >= nodes && first <= end) || first->Prev != end) return false;
    if (first->Value.Table == g_lineTable || !first->Value.Table || first->Value.Text != &text || first->Value.User != line.User || first->Value.Cursor != 7) return false;
    Node* before = first; int count = 0;
    for (Node* p = first->Next; p != end; before = p, p = p->Next, ++count)
        if (p != &nodes[count] || p->Prev != before || p->Value.Table != g_lineTable || p->Value.Cursor != count) return false;
    return end->Prev == before && count == n - gone;
}

int main()
{
    static const int sizes[] = { 0, 1, 2, 7, 254, 255, 256, 257, 300 };
    for (int i = 0; i < 9; ++i) if (!Run(sizes[i])) { std::printf("009eaf80_TEST FAIL size %d\\n", sizes[i]); return 1; }
    std::printf("009eaf80_TEST PASS\\n");
    return 0;
}
''')
w('009eb220','GetRegisteredConsoleInput(name).\n// The name is looked up in small letters in the map of inputs; a name that is not there gives null. The small-letter string is destroyed once, after the search',
['T @GetInput@12 ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z','S ??MCCharString@@QBE_NABV0@@Z @Less@12','S ??1CCharString@@QAE@XZ @StringDestructor@4','S ?GetAsLowerCase@CCharString@@QBE?AV1@XZ @LowerCase@12'],
'''struct Data { const char* Chars; long Length; };
struct Node { long Colour; Node *Parent, *Left, *Right; Data* Key; void* Object; void* Count; };
struct Console { unsigned char Before[0x40]; Node* Header; unsigned long Size; unsigned char Rest[0x54]; };
extern "C" void* __fastcall GetInput(Console* console, int, Data** name);

static Data** g_argument;
static int g_live, g_lowered, g_bad;
static char g_text[32];
static Data g_lower = { g_text, 0 };
extern "C" Data** __fastcall LowerCase(Data** string, int, Data** result)
{
    if (string != g_argument) g_bad = 1;
    int i = 0;
    for (const char* p = (*string)->Chars; *p; ++p) g_text[i++] = *p >= 'A' && *p <= 'Z' ? *p + 32 : *p;
    g_text[i] = 0; g_lower.Length = i; *result = &g_lower; ++g_live; ++g_lowered;
    return result;
}
extern "C" void __fastcall StringDestructor(Data** string) { if (*string != &g_lower) g_bad = 1; --g_live; }
extern "C" bool __fastcall Less(Data** a, int, Data** b) { if (g_live != 1) g_bad = 1; return std::strcmp((*a)->Chars, (*b)->Chars) < 0; }

static bool Run(int n, const char* text, int wanted)   // wanted: the number of the input, -1 = null
{
    // a balanced tree over the first n names
    static const char* names[7] = { "addgold", "god", "herogold", "listall", "noclip", "quit", "zoom" };
    static const int parent[7] = { 1, 3, 1, -1, 5, 3, 5 };
    Data keys[7]; int inputs[7]; Node nodes[7], header; Data name = { text, 0 }; Data* argument = &name; Console c, same;
    std::memset(&header, 0, sizeof header); std::memset(nodes, 0, sizeof nodes); std::memset(&c, 0xCD, sizeof c);
    header.Left = header.Right = &header;
    for (int i = 0; i < n; ++i) { keys[i].Chars = names[i]; keys[i].Length = 1; nodes[i].Key = &keys[i]; nodes[i].Object = &inputs[i]; }
    if (n == 7) {
        for (int i = 0; i < 7; ++i) { Node* p = parent[i] < 0 ? &header : &nodes[parent[i]]; nodes[i].Parent = p; if (p == &header) continue; if (i < parent[i]) p->Left = &nodes[i]; else p->Right = &nodes[i]; }
        header.Parent = &nodes[3]; header.Left = &nodes[0]; header.Right = &nodes[6];
    } else if (n == 1) { nodes[0].Parent = &header; header.Parent = header.Left = header.Right = &nodes[0]; }
    c.Header = &header; c.Size = n; same = c; g_argument = &argument; g_live = g_lowered = g_bad = 0;
    void* found = GetInput(&c, 0, &argument);
    return !g_bad && g_live == 0 && g_lowered == 1 && !std::memcmp(&c, &same, sizeof c) && found == (wanted < 0 ? 0 : &inputs[wanted]);
}

int main()
{
    bool ok = Run(0, "god", -1) && Run(1, "AddGold", 0) && Run(1, "god", -1) && Run(7, "god", 1) && Run(7, "GOD", 1) && Run(7, "HeroGold", 2) && Run(7, "listall", 3) && Run(7, "NoClip", 4)
           && Run(7, "QUIT", 5) && Run(7, "Zoom", 6) && Run(7, "", -1) && Run(7, "gol", -1) && Run(7, "zz", -1);
    std::printf(ok ? "009eb220_TEST PASS\\n" : "009eb220_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009eb260','SendMessageToUser(message).\n// The message goes into the history once, as a line that is no user entry with the cursor at its end; a string without text counts as length 0. The line is\n// destroyed afterwards, its string before its base',
['T @SendToUser@12 ?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z','S ??1CBaseClass@@UAE@XZ @BaseDestructor@4','S ??1CCharString@@QAE@XZ @StringDestructor@4','S ??0CCharString@@QAE@ABV0@@Z @CopyString@12','S ??0CBaseClass@@QAE@XZ @BaseConstructor@4','S ?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z @Add@12'],
'''struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Console { unsigned char Bytes[0x9C]; };
extern "C" void __fastcall SendToUser(Console* console, int, Data** message);

static Console g_console;
static Data** g_message;
static Line* g_line;
static int g_step, g_bad;   // the calls in their order: 1 base, 2 string, 3 added, 4 string destroyed, 5 base destroyed
static void* const BASE = (void*)0x11223344;
extern "C" void* __fastcall BaseConstructor(Line* line) { if (++g_step != 1) g_bad = 1; g_line = line; line->Table = BASE; return line; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { if (++g_step != 2 || to != &g_line->Text || from != g_message) g_bad = 1; *to = *from; return to; }
extern "C" void __fastcall Add(Console* console, int, Line* line)
{
    if (++g_step != 3 || console != &g_console || line != g_line || !line->Table || line->Table == BASE) g_bad = 1;
    if (line->Text != *g_message || line->User || line->Cursor != (*g_message ? (*g_message)->Length : 0)) g_bad = 1;
}
extern "C" void __fastcall StringDestructor(Data** string) { if (++g_step != 4 || string != &g_line->Text || *string != *g_message) g_bad = 1; }
extern "C" void __fastcall BaseDestructor(Line* line) { if (++g_step != 5 || line != g_line) g_bad = 1; }

static bool Run(Data* text)
{
    Data* message = text; Console same;
    std::memset(&g_console, 0xCD, sizeof g_console); same = g_console; g_message = &message; g_step = g_bad = 0; g_line = 0;
    SendToUser(&g_console, 0, &message);
    return !g_bad && g_step == 5 && message == text && !std::memcmp(&g_console, &same, sizeof same);
}

int main()
{
    Data hello = { "hello", 5 }, empty = { "", 0 };
    bool ok = Run(&hello) && Run(&empty) && Run(0);
    std::printf(ok ? "009eb260_TEST PASS\\n" : "009eb260_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
w('009eea10','X',['T @Construct@12 ??0CConsoleCommandLine@@QAE@ABVCCharString@@@Z','S ??0CCharString@@QAE@ABV0@@Z @CopyString@12','S ??0CBaseClass@@QAE@XZ @BaseConstructor@4'],
'''struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
extern "C" Line* __fastcall Construct(Line* line, int, Data** text);

static Data** g_text;
static Line* g_line;
static int g_step, g_bad;
static void* const BASE = (void*)0x11223344;
extern "C" void* __fastcall BaseConstructor(Line* line) { if (++g_step != 1 || line != g_line) g_bad = 1; line->Table = BASE; return line; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { if (++g_step != 2 || to != &g_line->Text || from != g_text) g_bad = 1; *to = *from; return to; }

static bool Run(Data* text)
{
    Line lines[3], want; Data* argument = text;
    std::memset(lines, 0xCD, sizeof lines); want = lines[1]; g_line = &lines[1]; g_text = &argument; g_step = g_bad = 0;
    Line* result = Construct(&lines[1], 0, &argument);
    want.Table = lines[1].Table; want.Text = text; want.User = false; want.Cursor = text ? text->Length : 0;
    if (g_bad || g_step != 2 || result != &lines[1] || argument != text || !lines[1].Table || lines[1].Table == BASE || std::memcmp(&lines[1], &want, sizeof want)) return false;
    return !std::memcmp(&lines[0], &lines[2], sizeof want) && ((unsigned char*)lines)[0] == 0xCD;
}

int main()
{
    Data hello = { "hello", 5 }, empty = { "", 0 };
    bool ok = Run(&hello) && Run(&empty) && Run(0);
    std::printf(ok ? "009eea10_TEST PASS\\n" : "009eea10_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
p=C+'009eea10.cpp'; t=open(p).read().split('\n',1)
open(p,'w').write("// Behaviour test for 0x009EEA10, CConsoleCommandLine::CConsoleCommandLine(text). It links the row's object.\n// The line has the text, is no user entry, and its cursor stands at the end of the text; a string without text counts as length 0. The base comes first.\n"+t[1])
for f in os.listdir(C):   # head sentence order
    t=open(C+f).read(); a=t.split('\n')
    if a[0].endswith(". It links the row's object.") : continue
    i=t.index(". It links the row's object."); h=t[:i]; r=t[i+len(". It links the row's object."):]
    first,rest=h.split('\n',1); open(C+f,'w').write(first+" It links the row's object.\n"+rest+'.'+r)
