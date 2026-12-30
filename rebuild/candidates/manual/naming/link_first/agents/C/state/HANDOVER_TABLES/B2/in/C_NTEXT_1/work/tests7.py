T['004ac0f0']=(('std::vector<CIntelligentPointer<CThing> >::erase(first, last) -- the tail moves down, what is behind it is destroyed','Six pointers of 8 bytes, every range; the place of the first one is returned. The __copy of the same object runs with it.'),16,'''
extern "C" void* __fastcall Function(void* self, void*, void* first, void* last);
struct Pointer { void** table; long item; }; static Pointer g_element[7]; static Pointer* g_vector[4]; static void* g_table[1]; static int g_destroyed, g_at, g_set;
static void* __fastcall Delete(Pointer* self, void*, unsigned int flags) { CHECK(flags == 0 && self == g_element + g_at + g_destroyed); ++g_destroyed; return self; }
extern "C" long __fastcall GetItem(const Pointer* self) { return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, long item) { CHECK(!g_destroyed); self->item = item; ++g_set; }
ALT ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z = SetItem/12
int main()
{
    g_table[0] = (void*)Delete; for (int from = 0; from <= 6; ++from) for (int to = from; to <= 6; ++to) {
        int i; for (i = 0; i < 7; ++i) { g_element[i].table = g_table; g_element[i].item = 100 + i; } g_vector[0] = g_element; g_vector[1] = g_element + 6; g_vector[2] = g_element + 7; g_vector[3] = (Pointer*)0x5A5A5A5A; g_destroyed = g_set = 0; g_at = 6 - (to - from);
        CHECK(Function(g_vector, 0, g_element + from, g_element + to) == g_element + from); CHECK(g_vector[0] == g_element && g_vector[1] == g_element + g_at && g_vector[2] == g_element + 7 && g_vector[3] == (Pointer*)0x5A5A5A5A);
        CHECK(g_destroyed == to - from && g_set == 6 - to); for (i = 0; i < 7; ++i) CHECK(g_element[i].table == g_table && g_element[i].item == 100 + (i < from || i >= g_at ? i : i + to - from));
    }
}
''')
T['0065f744']=(('CThingSearchTools::GetPBestThing(filter, compare, thing) const -- the nearest creature with a mind that is in the scans and has the component','Every state byte, type flags with one bit missing, the answers of the filter, distances in every order, the empty list. The comparison and the scan test of the same object run with it.'),20,'''
extern "C" bool __fastcall Function(const void* self, void*, const void* filter, const float* compare, void** thing);
struct Node { Node *next, *prev; unsigned char* thing; }; static unsigned char g_thing[4][0xA0]; static float g_pos[4][3]; static long g_tools, g_filter; static Node* g_list; static int g_pass;
extern "C" void* __fastcall Classes(const void* self) { CHECK(self == &g_tools); return &g_list; }
extern "C" bool __fastcall HasTC(const void* self, void*, const unsigned char* thing) { const int i = (thing - g_thing[0]) / 0xA0; char text[8]; CHECK(self == &g_filter); sprintf(text, "%d", i); Log(text); return (g_pass >> i & 1) != 0; }
extern "C" const float* __fastcall Position(const unsigned char* thing) { return g_pos[(thing - g_thing[0]) / 0xA0]; }
ALT ?PeekClassList@CThingSearchTools@@ = Classes/4
ALT ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z = HasTC/12
ALT ?GetPos@CThing@@QBEABVC3DVector@@XZ = Position/4
int main()
{
    static const float compare[3] = { 10.0f, -20.0f, 5.0f }; static const unsigned long flags[8] = { 0x1F, 0xFFFFFFFF, 0x1E, 0x1D, 0x1B, 0x17, 0x0F, 0xFFFFFF00 }; Node head, node[4]; int i; g_list = &head;
    for (int round = 0; round < 256 * 5; ++round) {
        const int count = round < 256 ? 4 : round % 5; Node* last = &head; for (i = 0; i < count; ++i) { node[i].thing = g_thing[i]; last->next = &node[i]; node[i].prev = last; last = &node[i]; } last->next = &head; head.prev = last;
        char want[80]; int best = -1; want[0] = 0; g_pass = round < 256 ? 15 : round >> 3 & 15;
        for (i = 0; i < 4; ++i) {
            const int state = round < 256 ? (round + i * 85) & 255 : 0x8C | (i & 1) << 4; const unsigned long type = round < 512 ? 0x1F : flags[(round >> 4) + i & 7]; const int far = (round * 7 + i * (round / 5 + 3)) % 4;
            memset(g_thing[i], round & 1 ? 0xFF : 0, 0xA0); g_thing[i][0x91] = (unsigned char)state; At<unsigned long>(g_thing[i], 0x6C) = type; for (int k = 0; k < 3; ++k) g_pos[i][k] = compare[k]; g_pos[i][(round / 3 + i) % 3] += (round >> i & 1 ? -1.0f : 1.0f) * (1 + far);
            if (i >= count || (state & 0x2D) != 0x0C || (type & 0x1F) != 0x1F) continue; sprintf(want + strlen(want), "%d ", i); if (!(g_pass >> i & 1)) continue;
            if (best < 0) best = i; else { float a = 0, b = 0; for (int k = 0; k < 3; ++k) { a += (g_pos[i][k] - compare[k]) * (g_pos[i][k] - compare[k]); b += (g_pos[best][k] - compare[k]) * (g_pos[best][k] - compare[k]); } if (a <= b) best = i; }
        }
        void* result[2] = { &head, &head }; CHECK(Function(&g_tools, 0, &g_filter, compare, result) == (best >= 0)); EXPECT(want); CHECK(result[0] == (best < 0 ? 0 : g_thing[best]) && result[1] == &head);
    }
}
''')
