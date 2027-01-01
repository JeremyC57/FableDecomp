//T CSubtitleRenderer::IsTextReadyForClickPast: the cutscene can be skipped or the text asks for a click, and the text is complete and has stood for more than 0.2 seconds
extern "C" { char* g_component; }
//A 013b86a0 _g_component
extern "C" int __fastcall Function(const void* renderer); extern "C" int __fastcall Skippable(const void* renderer);
//OWN 4
//X 0048de44 Skippable 4
int main()
{
    static char component[0x40], settings[0x200], r[0x100]; g_component = component; At<char*>(component, 0x24) = settings; int yes = 0, skip = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        static const int flag[5] = { 0xDE, 0xE0, 0xDF, 0xE8, 0xF5 }; int i; for (i = 0; i < 0x100; ++i) r[i] = (char)Random(256);
        for (i = 0; i < 5; ++i) r[flag[i]] = (char)(Random(2) * (1 + Random(255))); r[0x7C] = (char)(Random(3) ? Random(256) & ~0x48 : Random(256)); At<int>(settings, 0x104) = Random(4) ? 0 : 1 + Random(1000);
        At<float>(r, 0x8C) = Random(8) ? (float)Random(64) / 128.0f : 0.2f; bool may = !At<int>(settings, 0x104) && (!r[0xDE] || r[0xE0] && !r[0xDF] && !(r[0x7C] & 0x48) && r[0xE8] && !r[0xF5]);
        CHECK(((Skippable(r) & 0xFF) != 0) == may); bool ready = (may || r[0x7C] & 0x48) && r[0x7C] & 2 && At<float>(r, 0x8C) > 0.2f; CHECK(((Function(r) & 0xFF) != 0) == ready); yes += ready; skip += may;
    }
    CHECK(yes > 1000 && skip > 2000);
