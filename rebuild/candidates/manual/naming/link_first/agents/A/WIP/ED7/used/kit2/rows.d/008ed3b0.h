//T CCreateItemNamesFromIndices::operator(): the name of each item's definition goes to the end of the list, which grows
//P heap string grow_text
struct Number { int Value; }; static char g_manager[4]; extern "C" void* __fastcall Manager() { return g_manager; }
//A 0044c6b0 Manager 0
extern "C" Number* __fastcall NameOf(void* manager, void*, Number* result, int index) { CHECK(manager == g_manager); result->Value = index * 7; return result; }
//A 009accc0 NameOf 16
extern "C" char g_strings_table[4]; char g_strings_table[4]; extern "C" Str* __fastcall TextOf(void* table, void*, Str* result, int at) { CHECK(table == g_strings_table && at % 7 == 0); StrMake(result, 0, g_text[at / 7 % 6], 0); return result; }
//A 013ca828 _g_strings_table
//A 009d49b0 TextOf 16
extern "C" void __fastcall Function(Vec** self, void*, const int* item);
//OWN 12
//X 00433530 Grow 28
int main()
{
    for (int turn = 0; turn < 200; ++turn) {
        Vec v = { 0, 0, 0 }; Vec* self = &v; int key[24], n = Random(24), i; FreshHeap(); g_strings = 0;
        for (i = 0; i < n; ++i) { int item[2] = { Random(1000), 0 }; key[i] = item[0] % 6; Function(&self, 0, item); CHECK(Length(&v) == i + 1 && g_strings == i + 1 && SizeOf(v.First) == (unsigned)(v.End - v.First)); if (Length(&v) != i + 1) break; }
        for (i = 0; i < Length(&v); ++i) CHECK(At<Str>(v.First, 4 * i).Text == g_text[key[i]]); Drop(&v); CHECK(g_strings == 0); HeapIsEmpty();
    }
    GrowthTest();
