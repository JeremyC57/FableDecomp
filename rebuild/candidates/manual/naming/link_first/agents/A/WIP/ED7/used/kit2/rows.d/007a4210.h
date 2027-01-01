//T CCountedPointer<CTCWillLightning::CLightningBeam>(beam): the count block starts at one, and its deleter ends the beam: a living beam thing is killed, a dead one is left alone
//P heap
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; };
static int g_kills, g_ended; struct Thing { char Object[0x91]; unsigned char Dead; };
extern "C" void __fastcall Kill(Thing* t, void*, int now) { CHECK(now == 1 && !(t->Dead & 1)); t->Dead |= 1; ++g_kills; }
struct Beam { void* Table; void* PointerTable; Thing* Item; char Rest[0x40]; void** Beams; char More[0x28]; };     // the beam's thing stands behind an intelligent pointer at +4, a list of beams at +0x4C
extern "C" void __fastcall EndBeam(Beam* b) { ++g_ended; if (b->Item && !(b->Item->Dead & 1)) Kill(b->Item, 0, 1); b->Item = 0; free(b->Beams); }        // what ~CLightningBeam, 0x007A0770, does first
//A 007a0770 EndBeam 4
extern "C" void* __fastcall Function(void** self, void*, Beam* beam);
//OWN 12
int main()
{
    for (int turn = 0; turn < 12; ++turn) {
        void* p[3] = { (void*)7, (void*)7, (void*)7 }; Thing t; memset(&t, 0, sizeof t); t.Dead = turn % 3 == 1 ? 1 : 0; FreshHeap(); g_kills = g_ended = 0;
        if (turn % 4 == 3) { CHECK(Function(p, 0, 0) == p && p[0] == 0 && p[1] == 0 && p[2] == (void*)7 && g_mallocs == 0); HeapIsEmpty(); continue; }
        Beam* b = (Beam*)malloc(0x78); memset(b, 0, 0x78); b->Item = turn % 3 == 2 ? 0 : &t; b->Beams = (void**)malloc(16); b->Beams[0] = b->Beams[1] = b->Beams;
        if (turn == 8) { g_refuse = 0; CHECK(Function(p, 0, b) == p && p[0] == b && p[1] == 0); free(b->Beams); free(b); HeapIsEmpty(); continue; }       // no memory for the count block
        CHECK(Function(p, 0, b) == p && p[0] == b && p[2] == (void*)7); Info* info = (Info*)p[1]; CHECK(info && SizeOf(info) == 12 && info->Count == 1 && info->Object == b && !g_ended);
        info->Delete(info->Object); CHECK(g_ended == 1 && g_kills == (turn % 3 == 0) && SizeOf(b) == 0);        // killed only if it lived; the beam's block is freed
        info->Delete(0); CHECK(g_ended == 1); free(info); HeapIsEmpty();
    }
