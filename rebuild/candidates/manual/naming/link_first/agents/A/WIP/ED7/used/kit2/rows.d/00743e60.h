//T CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>::Insert: the pair goes to the end, out of order, the list grows and is marked unsorted
//P heap grow8
extern "C" void __fastcall Function(void* self, void*, const int* key, const int* value);
//OWN 16
//X 00743270 Grow 28
int main()
{
    for (int turn = 0; turn < 300; ++turn) {
        char self[0x10]; Pair8 model[40]; int n = Random(40), i; memset(self, 0, sizeof self); self[0xC] = 0x77; FreshHeap(); Vec* v = &At<Vec>(self, 0);
        for (i = 0; i < n; ++i) { model[i] = NewPair(); self[0xD] = (char)Random(2); const int *key = &model[i].Key, *value = &model[i].Value; Pair8* d = (Pair8*)v->First; if (i && Random(3) == 0) { int q = Random(i); key = &d[q].Key; model[i].Key = model[q].Key; }        // the key may be one of the list's own
            Function(self, 0, key, value); CHECK(Length(v) == i + 1 && self[0xC] == 0x77 && self[0xD] == 1 && SizeOf(v->First) == (unsigned)(v->End - v->First) && g_mallocs == g_frees + 1); if (Length(v) != i + 1) break; }
        for (i = 0; i < Length(v); ++i) CHECK(Same(((Pair8*)v->First)[i], model[i])); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
