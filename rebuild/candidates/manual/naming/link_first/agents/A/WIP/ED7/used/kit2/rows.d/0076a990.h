//T std::__uninitialized_copy over vector<AttackParticleAndEndPoints>: every vector gets a block of its own, every copied particle pointer is counted by its thing
//P heap pointer string
struct Attack { Str Start, End; long Effect, Next; Pointer Particle; };      // 24 bytes
extern "C" Vec* __fastcall Function(Vec* first, Vec* last, Vec* result, const void* tag);
//OWN 16
static void Drop(Attack* a) { StrDtor(&a->Start); StrDtor(&a->End); Destroy(&a->Particle); }
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Attack block[4][5]; int key[4][5], size[4], count[8] = { 0 }, n = Random(5), all = 0, i, k; Vec from[4], to[5]; Fresh(); memset(to, 0x5B, sizeof to); g_strings = 0;
        for (i = 0; i < n; ++i) {
            size[i] = Random(5); all += size[i]; from[i].First = (char*)block[i]; from[i].Last = (char*)(block[i] + size[i]); from[i].End = (char*)(block[i] + 5);
            for (k = 0; k < size[i]; ++k) { Attack* a = &block[i][k]; StrMake(&a->Start, 0, g_text[Random(6)], 0); StrMake(&a->End, 0, g_text[Random(6)], 0); a->Effect = Random(1000); a->Next = Random(1000); key[i][k] = Random(6) - 1; Make(&a->Particle, key[i][k]); if (key[i][k] >= 0) ++count[key[i][k]]; }
        }
        FreshHeap(); CHECK(Function(from, from + n, to, 0) == to + n); CHECK(to[n].First == (char*)0x5B5B5B5B); CHECK(g_strings == 4 * all);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 2 * count[i]);
        for (i = 0; i < n; ++i) {
            Attack* b = (Attack*)to[i].First; CHECK(to[i].Last == (char*)(b + size[i]) && to[i].End == to[i].Last); if (!size[i]) { CHECK(b == 0); continue; }
            CHECK(b != block[i] && SizeOf(b) == size[i] * sizeof(Attack) && EndIsClean(b));
            for (k = 0; k < size[i]; ++k) { Attack* a = &block[i][k]; CHECK(b[k].Start.Text == a->Start.Text && b[k].End.Text == a->End.Text && b[k].Effect == a->Effect && b[k].Next == a->Next && Holds(&b[k].Particle, key[i][k])); }
        }
        for (i = 0; i < n; ++i) for (k = 0; k < size[i]; ++k) Drop(&block[i][k]);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);                  // the copies outlive the source
        for (i = 0; i < n; ++i) { for (k = 0; k < size[i]; ++k) Drop((Attack*)to[i].First + k); free(to[i].First); }
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0); CHECK(g_strings == 0); HeapIsEmpty();
    }
