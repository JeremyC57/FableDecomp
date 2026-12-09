// 00a2f740 behaviour test: C3DMeshStats::InitialiseFromFileData (the row's statement order on host stand-ins).
// Chunks are plain structs; CCRC::Calc is the engine's reflected table CRC (seed 0, no inversion, early return on 0 bytes);
// CVectorMap Insert = push_back, Update / CPreAllocVectorMap::Sort = sort by key; PackNames = ushort dummy offset, the
// non-empty helper names, "", the non-empty dummy names, "". Expected CRCs were computed independently of this file.
// C++03; VC7.1 /Od.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)

static unsigned long g_tab[256];
static void MakeTable()
{
    for (unsigned long i = 0; i < 256; ++i) {
        unsigned long c = i;
        for (int k = 0; k < 8; ++k) c = (c & 1) ? (c >> 1) ^ 0xEDB88320ul : (c >> 1);
        g_tab[i] = c;
    }
}
static unsigned long Calc(unsigned long seed, const void* data, unsigned long n)
{
    const unsigned char* p = static_cast<const unsigned char*>(data);
    unsigned long crc = seed;
    if (n == 0) return crc;
    for (unsigned long i = 0; i < n; ++i) crc = (crc >> 8) ^ g_tab[p[i] ^ (crc & 0xff)];
    return crc;
}
static unsigned long GetCRC(const std::string& s) { return Calc(0, s.c_str(), (unsigned long)s.size()); }
static std::string Lower(const std::string& s)
{
    std::string r(s);
    for (size_t i = 0; i < r.size(); ++i) if (r[i] >= 'A' && r[i] <= 'Z') r[i] = (char)(r[i] - 'A' + 'a');
    return r;
}

struct Vec { float X, Y, Z; };
static Vec V(float x, float y, float z) { Vec v; v.X = x; v.Y = y; v.Z = z; return v; }
struct HelperPointChunk { std::string Name; Vec Position; long Bone; };
struct DummyChunk { std::string Name; Vec Origin; long Bone; bool UseLocalOrigin; };
struct VolumeChunk { std::string Name; int Planes; };
struct MeshFile {
    bool HasHelpers;
    std::vector<HelperPointChunk> Points;
    std::vector<DummyChunk> Dummies;
    std::vector<VolumeChunk> Volumes;
    bool HasSphere; Vec SphereCenter; float SphereRadius;
    bool HasBox; Vec BoxCenter, BoxDiagonal;
};
struct HelperPoint { Vec Position; long Bone; };
struct DummyObject { Vec Origin; long Bone; };
struct Generator { DummyObject Dummy; bool LocalOrigin; std::string ObjectName; unsigned long Flags; };
struct MeshVolume { int Planes; int Pool; };
template<class T> struct KeyLess {
    bool operator()(const std::pair<unsigned long, T>& a, const std::pair<unsigned long, T>& b) const { return a.first < b.first; }
};

struct Stats {
    std::string Name; bool AnimatedFlag; int MemoryPool;
    std::vector<std::pair<unsigned long, HelperPoint> > HelperPoints;
    std::vector<std::pair<unsigned long, DummyObject> > DummyObjects;
    std::vector<std::pair<unsigned long, MeshVolume> > MeshVolumes;
    std::vector<Generator> MeshGenerators;
    std::vector<char> PackedNames; unsigned short PackedNamesSize;
    Vec SphereCenter; float SphereRadius;
    Vec BoxMin, BoxMax;

    static void PackNames(std::vector<char>& out, const std::set<std::string>& hp, const std::set<std::string>& dn)
    {
        if (hp.empty() && dn.empty()) return;
        std::vector<char> s(2, 0);
        for (std::set<std::string>::const_iterator i = hp.begin(); i != hp.end(); ++i)
            if (!i->empty()) s.insert(s.end(), i->c_str(), i->c_str() + i->size() + 1);
        s.push_back(0);
        unsigned long offset = (unsigned long)s.size();
        for (std::set<std::string>::const_iterator j = dn.begin(); j != dn.end(); ++j)
            if (!j->empty()) s.insert(s.end(), j->c_str(), j->c_str() + j->size() + 1);
        s.push_back(0);
        s[0] = (char)(offset & 0xff); s[1] = (char)(offset >> 8);
        out = s;
    }

    bool InitialiseFromFileData(const std::string& name, const MeshFile& file, bool animated, int pool)
    {
        Name = name; AnimatedFlag = animated; MemoryPool = pool;
        std::vector<std::pair<unsigned long, HelperPoint> > helper_points;
        std::vector<std::pair<unsigned long, DummyObject> > dummy_objects;
        std::set<std::string> helper_point_names, dummy_object_names;
        if (file.HasHelpers) {
            for (size_t i = 0; i < file.Points.size(); ++i) {
                HelperPoint hp; hp.Position = file.Points[i].Position; hp.Bone = file.Points[i].Bone;
                helper_points.push_back(std::make_pair(GetCRC(file.Points[i].Name), hp));
                helper_point_names.insert(file.Points[i].Name);
            }
            for (size_t d = 0; d < file.Dummies.size(); ++d) {
                DummyObject dummy; dummy.Origin = file.Dummies[d].Origin; dummy.Bone = file.Dummies[d].Bone;
                const std::string& dn = file.Dummies[d].Name;
                if (Lower(dn).compare(0, 11, "createmesh ") == 0) {
                    Generator g; g.Dummy = dummy; g.LocalOrigin = file.Dummies[d].UseLocalOrigin; g.ObjectName = dn.substr(11); g.Flags = 0;
                    MeshGenerators.push_back(g);
                } else {
                    dummy_objects.push_back(std::make_pair(GetCRC(dn), dummy));
                    dummy_object_names.insert(dn);
                }
            }
            for (size_t v = 0; v < file.Volumes.size(); ++v) {
                MeshVolume mv; mv.Planes = file.Volumes[v].Planes; mv.Pool = pool;
                MeshVolumes.push_back(std::make_pair(GetCRC(file.Volumes[v].Name), mv));
            }
            std::sort(MeshVolumes.begin(), MeshVolumes.end(), KeyLess<MeshVolume>());
        }
        std::vector<char> packed;
        PackNames(packed, helper_point_names, dummy_object_names);
        PackedNamesSize = (unsigned short)packed.size();
        HelperPoints = helper_points; std::sort(HelperPoints.begin(), HelperPoints.end(), KeyLess<HelperPoint>());
        DummyObjects = dummy_objects; std::sort(DummyObjects.begin(), DummyObjects.end(), KeyLess<DummyObject>());
        PackedNames = packed;
        if (file.HasSphere) { SphereCenter = file.SphereCenter; SphereRadius = file.SphereRadius; }
        if (file.HasBox) {
            BoxMin = V(file.BoxCenter.X - file.BoxDiagonal.X, file.BoxCenter.Y - file.BoxDiagonal.Y, file.BoxCenter.Z - file.BoxDiagonal.Z);
            BoxMax = V(file.BoxCenter.X + file.BoxDiagonal.X, file.BoxCenter.Y + file.BoxDiagonal.Y, file.BoxCenter.Z + file.BoxDiagonal.Z);
        }
        return true;
    }
};

int main()
{
    MakeTable();
    CHECK(g_tab[1] == 0x77073096ul && g_tab[3] == 0x990951BAul);   // retail table 0x0129A168
    CHECK(GetCRC("hp_head") == 0x8F8F7ED9ul && GetCRC("hp_hand") == 0x0F1ECACAul && GetCRC("hp_foot") == 0xE1F3B1D6ul);
    CHECK(GetCRC("dummy_a") == 0xD04E2B2Cul && GetCRC("dummy_b") == 0x49477A96ul);
    CHECK(GetCRC("vol_a") == 0x538CD02Bul && GetCRC("vol_z") == 0xD9E919C7ul && GetCRC("") == 0);

    MeshFile f;
    f.HasHelpers = true;
    HelperPointChunk p1 = { "hp_head", V(0, 0, 2), 7 }, p2 = { "hp_hand", V(1, 0, 1), 3 }, p3 = { "hp_foot", V(0, 1, 0), 1 };
    f.Points.push_back(p1); f.Points.push_back(p2); f.Points.push_back(p3);
    DummyChunk d1 = { "dummy_b", V(5, 0, 0), 2, false }, d2 = { "createmesh Sword", V(6, 0, 0), 4, true },
               d3 = { "dummy_a", V(7, 0, 0), 5, false }, d4 = { "CreateMesh Shield", V(8, 0, 0), 6, false };
    f.Dummies.push_back(d1); f.Dummies.push_back(d2); f.Dummies.push_back(d3); f.Dummies.push_back(d4);
    VolumeChunk v1 = { "vol_z", 4 }, v2 = { "vol_a", 6 };
    f.Volumes.push_back(v1); f.Volumes.push_back(v2);
    f.HasSphere = true; f.SphereCenter = V(1, 2, 3); f.SphereRadius = 4.5f;
    f.HasBox = true; f.BoxCenter = V(10, 20, 30); f.BoxDiagonal = V(1, 2, 3);

    Stats s; s.SphereRadius = -1; s.BoxMin = V(0, 0, 0); s.BoxMax = V(0, 0, 0);
    CHECK(s.InitialiseFromFileData("hero_mesh", f, true, 42));
    CHECK(s.Name == "hero_mesh" && s.AnimatedFlag && s.MemoryPool == 42);
    // helper points keyed by name CRC, sorted: hand < head < foot
    CHECK(s.HelperPoints.size() == 3);
    if (s.HelperPoints.size() == 3) {
        CHECK(s.HelperPoints[0].first == 0x0F1ECACAul && s.HelperPoints[0].second.Bone == 3);
        CHECK(s.HelperPoints[1].first == 0x8F8F7ED9ul && s.HelperPoints[1].second.Bone == 7 && s.HelperPoints[1].second.Position.Z == 2);
        CHECK(s.HelperPoints[2].first == 0xE1F3B1D6ul && s.HelperPoints[2].second.Bone == 1);
    }
    // "createmesh " (any case) dummies become generators named after the rest of the name; the others are dummy objects
    CHECK(s.MeshGenerators.size() == 2);
    if (s.MeshGenerators.size() == 2) {
        CHECK(s.MeshGenerators[0].ObjectName == "Sword" && s.MeshGenerators[0].LocalOrigin && s.MeshGenerators[0].Dummy.Bone == 4);
        CHECK(s.MeshGenerators[1].ObjectName == "Shield" && !s.MeshGenerators[1].LocalOrigin && s.MeshGenerators[1].Flags == 0);
    }
    CHECK(s.DummyObjects.size() == 2);
    if (s.DummyObjects.size() == 2) {
        CHECK(s.DummyObjects[0].first == 0x49477A96ul && s.DummyObjects[0].second.Bone == 2);
        CHECK(s.DummyObjects[1].first == 0xD04E2B2Cul && s.DummyObjects[1].second.Origin.X == 7);
    }
    CHECK(s.MeshVolumes.size() == 2);
    if (s.MeshVolumes.size() == 2)
        CHECK(s.MeshVolumes[0].first == 0x538CD02Bul && s.MeshVolumes[0].second.Planes == 6 && s.MeshVolumes[1].second.Pool == 42);
    // packed names: ushort offset of the dummy names, helper names (set order), "", dummy names, ""
    static const char expect[] = "\x1b\x00hp_foot\0hp_hand\0hp_head\0\0dummy_a\0dummy_b\0";
    CHECK(s.PackedNamesSize == 44 && s.PackedNames.size() == 44);
    if (s.PackedNames.size() == 44) CHECK(memcmp(&s.PackedNames[0], expect, 44) == 0);
    CHECK(s.SphereCenter.Y == 2 && s.SphereRadius == 4.5f);
    CHECK(s.BoxMin.X == 9 && s.BoxMin.Y == 18 && s.BoxMin.Z == 27 && s.BoxMax.X == 11 && s.BoxMax.Y == 22 && s.BoxMax.Z == 33);

    // no helpers, no bounds chunks: nothing collected, no packed names, bounds untouched
    MeshFile e; e.HasHelpers = false; e.HasSphere = false; e.HasBox = false;
    e.Points.push_back(p1);   // ignored without the helpers chunk
    Stats t; t.SphereRadius = -1; t.BoxMin = V(-5, -5, -5); t.BoxMax = V(5, 5, 5);
    CHECK(t.InitialiseFromFileData("empty", e, false, 0));
    CHECK(t.HelperPoints.empty() && t.DummyObjects.empty() && t.MeshVolumes.empty() && t.MeshGenerators.empty());
    CHECK(t.PackedNamesSize == 0 && t.PackedNames.empty() && !t.AnimatedFlag);
    CHECK(t.SphereRadius == -1 && t.BoxMin.X == -5 && t.BoxMax.Z == 5);

    if (!g_fail) printf("00a2f740_TEST PASS\n");
    return g_fail;
}