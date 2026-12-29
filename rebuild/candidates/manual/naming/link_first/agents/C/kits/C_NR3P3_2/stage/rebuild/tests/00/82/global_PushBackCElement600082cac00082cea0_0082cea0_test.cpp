// Behaviour test for 0x0082CEA0 std::vector<CMinimapData>::push_back(const CMinimapData&), linked with the row object. The copy constructors of the parts of
// CMinimapData (0x3c bytes: the size, the theme list +8, the surface +0x14, the texture +0x24, a count +0x2c and the colours +0x30) and the growing insert
// _M_insert_overflow 0x0082CD80 are stubs that record what they get.
#include <stdio.h>
#include <string.h>

class CRGBColour;
class CMinimapData { public: enum MinimapTheme { MinimapTheme_None }; unsigned char Bytes[0x3c]; private: CMinimapData(const CMinimapData&); };
class CSurface { public: CSurface(const CSurface& other); private: long Words[4]; };
class CTexture { public: CTexture(const CTexture& other); void Uninitialise(); private: long Words[2]; };
namespace std {
struct __false_type { };
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    vector(const vector& other);
    void push_back(const T& value);                                 // the row for CMinimapData
protected:
    void _M_insert_overflow(T* at, const T& value, const __false_type&, unsigned int count, bool at_end);
private:
    void* Words[3];
};
}
typedef std::vector<CMinimapData> CList;

static unsigned char g_room[4 * 0x3c + 8], g_value[0x3c];
static int g_order = 0, g_wrong = 0, g_grow = 0; static unsigned char* g_at = 0; static const void* g_list = 0;
static void Part(int order, void* to, const void* from, int offset) { if (++g_order != order || to != g_at + offset || from != g_value + offset) ++g_wrong; }
CSurface::CSurface(const CSurface& other) { Part(2, this, &other, 0x14); }
CTexture::CTexture(const CTexture& other) { Part(3, this, &other, 0x24); }
void CTexture::Uninitialise() { ++g_wrong; }
namespace std {
template <> vector<CMinimapData::MinimapTheme>::vector(const vector<CMinimapData::MinimapTheme>& other) { Part(1, this, &other, 8); }
template <> vector<CRGBColour>::vector(const vector<CRGBColour>& other) { Part(4, this, &other, 0x30); }
template <> void vector<CMinimapData>::_M_insert_overflow(CMinimapData* at, const CMinimapData& value, const __false_type&, unsigned int count, bool at_end)
{
    ++g_grow; if (this != g_list || (unsigned char*)at != g_at || (const void*)&value != g_value || count != 1 || !at_end) ++g_wrong;
}
}

int main()
{
    int bad = 0, i;
    unsigned char* list[3] = { g_room, g_room + 0x3c, g_room + 3 * 0x3c };
    memset(g_room, 0xCC, sizeof g_room); for (i = 0; i < 0x3c; ++i) g_value[i] = (unsigned char)(i + 1);
    g_list = list;
    for (int n = 1; n < 3; ++n) {                                   // room for two more
        g_order = 0; g_at = g_room + n * 0x3c;
        ((CList*)list)->push_back(*(const CMinimapData*)g_value);
        if (g_order != 4 || g_grow != 0) bad |= 1;
        if (list[0] != g_room || list[1] != g_room + (n + 1) * 0x3c || list[2] != g_room + 3 * 0x3c) bad |= 2;
        for (i = 0; i < 0x3c; ++i) if (g_at[i] != (i < 8 || (i >= 0x2c && i < 0x30) ? g_value[i] : 0xCC)) bad |= 4;      // the plain members
    }
    g_order = 0; g_at = g_room + 3 * 0x3c;                          // full: the insert that grows, once, and nothing here
    ((CList*)list)->push_back(*(const CMinimapData*)g_value);
    if (g_order != 0 || g_grow != 1 || list[1] != g_room + 3 * 0x3c) bad |= 8;
    for (i = 3 * 0x3c; i < (int)sizeof g_room; ++i) if (g_room[i] != 0xCC) bad |= 16;
    if (g_wrong) bad |= 32;
    if (bad) { printf("0082cea0_TEST FAIL %d\n", bad); return 1; }
    printf("0082cea0_TEST PASS\n");
    return 0;
}
