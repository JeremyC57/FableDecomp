//T CEngineTextureMorphSet::ClearTextureMorph: every morph of the texture goes, the others move down with a blend list of their own
//P heap owner
struct Morph { int Texture, Id; Vec Blends; };
//A 006cade0 OwnerSet 12
extern "C" void __fastcall Function(Vec* self, void*, int texture);
//OWN 12
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        static Morph m[10]; int n = Random(10), texture = Random(3), left = 0, key[10][3], i; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) { int t = Random(3), id = Random(1000), b = Some(); m[i].Texture = t; m[i].Id = id; Fill(&m[i].Blends, b); if (t != texture) { key[left][0] = t; key[left][1] = id; key[left++][2] = b; } }
        Vec v = { (char*)m, (char*)(m + n), (char*)(m + 10) }; int before = g_frees;
        Function(&v, 0, texture); CHECK(v.First == (char*)m && v.Last == (char*)(m + left) && v.End == (char*)(m + 10));
        for (i = 0; i < left; ++i) CHECK(m[i].Texture == key[i][0] && m[i].Id == key[i][1] && ValueOf(&m[i].Blends) == key[i][2]);
        for (i = 0; i < left; ++i) { for (int q = i; q < left; ++q) CHECK(ValueOf(&m[q].Blends) == key[q][2]); Empty(&m[i].Blends); }
        HeapIsEmpty();                                                                   // the lists of the morphs that went are freed, each once
    }
