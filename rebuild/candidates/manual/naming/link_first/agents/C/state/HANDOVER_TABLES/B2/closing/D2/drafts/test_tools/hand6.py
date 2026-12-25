"""hand6.py: behaviour tests of the ten renamed functions and of the destructors -> d6/tests/ROW.cpp (each links the row's own object)"""
import re,sys; sys.argv=['x']; exec(open('$S/lanes/CD2/d6/gen6.py').read().split("exec(open(D+'spec6.py')")[0].replace("os.path.exists(D+'more.tsv')",'False'))
HD='''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
%s
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %%d: %%s\\n", __LINE__, #c); } } while (0)
static unsigned char g_object[0x400], g_blob[0x400], g_thing[0x100]; static char g_log[2048];
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Only(int from, int to) { for (int i = 0; i < (int)sizeof g_object; ++i) if ((i < from || i >= to) && g_object[i] != 0xAB) return false; return true; }    // nothing else in the object changed
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    unsigned offset = (unsigned)((const char*)where - (const char*)g_object);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%%s%%x ", what, offset); else sprintf(g_log + strlen(g_log), "%%slocal ", what);
}
'''
def w(r,title,exp,body,cut):
    t=open(D+f'src/{r}.cpp').read(); pre=t[:t.rindex(cut)]; pre='\n'.join(l for l in pre.split('\n') if not l.startswith('//') and not re.match(r'\s*#\s*pragma optimize',l) and l.strip())
    n,p=body.split('@@MAIN\n')
    open(D+f'tests/{r}.cpp','w').write(f"// Behaviour test for 0x{r.upper()} {title}. It links the row's own object.\n// {exp}\n"+HD%pre+n+'int main()\n{\n    memset(g_object, 0xAB, sizeof g_object);\n'+p+f'''    if (g_fails) {{ printf("log %s\\n", g_log); return 1; }}
    printf("{pat(r)}\\n");
    return 0;
}}
''')
w('004d3f4d','CTCDNone::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)','The function does nothing: neither the object nor the argument changes.','''@@MAIN
    CTCDNone* none = (CTCDNone*)g_object; memset(g_blob, 0x5C, sizeof g_blob);
    none->CTCDNone::DrawPreparePrimitivesForRendering(*(const CEnginePrimitivePrepareInfo*)g_blob);
    CHECK(Only(0, 0)); for (int i = 0; i < (int)sizeof g_blob; ++i) if (g_blob[i] != 0x5C) { CHECK(!"argument changed"); break; }
''','void CTCDNone::')
for r,c,cut in(('0057a253','CTCInventoryExperience','void CTCInventoryExperience::'),('00619f30','CTCInventoryMap','void CTCInventoryMap::')):
    w(r,f'{c}::OnItemSelected(long, bool&)','The function writes false to its second argument, whatever the item is, and leaves the object alone.',f'''@@MAIN
    {c}* inventory = ({c}*)g_object; bool result[3] = {{ true, true, true }};
    inventory->{c}::OnItemSelected(5, result[1]);
    CHECK(result[0] && !result[1] && result[2] && Only(0, 0));
    inventory->{c}::OnItemSelected(-1, result[1]);
    CHECK(!result[1] && Only(0, 0));
''',cut)
w('007e88f0','CTCDCameraPoint::OnSerialise(CPersistContext&, bool)','From the code in Fable.exe: nothing is transferred when the mode at +0x18 of the context is 1 or 3; otherwise four values go through Transfer, each with a default of zero, and the point type is read into a long first.','''static bool g_values[3]; static long g_type;
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& initial)
{
    static int next; CHECK((void*)this == (void*)g_blob && !initial); strcat(g_log, name); Log("+", &value); value = g_values[next++ % 3];
}
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& initial) { CHECK(initial == 0); strcat(g_log, name); Log("+", &value); value = g_type; }
struct Maker : public CTCDCameraPoint { static void Run(CTCDCameraPoint* p) { p->CTCDCameraPoint::OnSerialise(*(CPersistContext*)g_blob, false); } };
@@MAIN
    CTCDCameraPoint* point = (CTCDCameraPoint*)g_object;
    static const long saving[2] = { 1, 3 }, loading[3] = { 0, 2, 4 };
    for (int i = 0; i < 2; ++i) { At<long>(g_blob, 0x18) = saving[i]; Maker::Run(point); CHECK(g_log[0] == 0 && Only(0, 0)); }
    for (int k = 0; k < 3; ++k) {
        g_log[0] = 0; g_values[0] = k != 0; g_values[1] = k == 0; g_values[2] = k == 1; g_type = k + 5; At<long>(g_blob, 0x18) = loading[k]; Maker::Run(point);
        CHECK(strcmp(g_log, "CutInto+c CutOutOf+d TestAngleBeforeActivation+e PointType+local ") == 0);
        CHECK(At<bool>(g_object, 0xc) == (k != 0) && At<bool>(g_object, 0xd) == (k == 0) && At<bool>(g_object, 0xe) == (k == 1) && At<long>(g_object, 0x10) == k + 5);
        CHECK(Only(0xc, 0x14) && g_object[0xf] == 0xAB);
    }
''','void CTCDCameraPoint::')
w('005d9bf0','CTCInventoryItem::OnSerialise(CPersistContext&, bool)','From the code in Fable.exe: a saving context (mode 1 or 3) gets the UID at +0x18 of the thing that owns the inventory at +0x10, or 0 without an inventory; any other mode reads into +0x18 of the item. The default is 0.','''static unsigned __int64 g_seen, g_give;
template<> void CPersistContext::Transfer<unsigned __int64>(const char* name, unsigned __int64& value, const unsigned __int64& initial)
{
    CHECK((void*)this == (void*)g_blob && initial == 0); strcat(g_log, name); Log("+", &value); g_seen = value; value = g_give;
}
@@MAIN
    CTCInventoryItem* item = (CTCInventoryItem*)g_object; static unsigned char inventory[0x20]; static const long modes[5] = { 0, 1, 2, 3, 4 };
    At<void*>(inventory, 4) = g_thing; At<unsigned __int64>(g_thing, 0x18) = 0x123456789ABCDEF0; g_give = 0x1122334455667788;
    for (int i = 0; i < 5; ++i) for (int with = 0; with < 2; ++with) {
        memset(g_object, 0xAB, sizeof g_object); At<void*>(g_object, 0x10) = with ? inventory : 0; At<unsigned __int64>(g_object, 0x18) = 0x55; g_log[0] = 0; At<long>(g_blob, 0x18) = modes[i];
        item->CTCInventoryItem::OnSerialise(*(CPersistContext*)g_blob, true);
        if (modes[i] == 1 || modes[i] == 3) CHECK(strcmp(g_log, "InventoryUID+local ") == 0 && g_seen == (with ? 0x123456789ABCDEF0 : 0) && At<unsigned __int64>(g_object, 0x18) == 0x55);
        else CHECK(strcmp(g_log, "InventoryUID+18 ") == 0 && g_seen == 0x55 && At<unsigned __int64>(g_object, 0x18) == 0x1122334455667788);
        CHECK(Only(0x10, 0x20));
    }
''','void CTCInventoryItem::')
w('005d9380','CTCInventoryItem::OnCreate()','From the code in Fable.exe: the definition at +0x70 of the thing is asked for its sub-definition, with the address +0xc of the item; a counted copy of the definition is held for the call and given back, and slot 1 of the definition runs only when that was the last reference.','''struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; } g_def;
static bool g_last;
template<> bool CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>* out) const
{
    CHECK((void*)this == (void*)&g_def && g_def.references == 2); Log("sub", out); *(void**)out = g_blob; if (g_last) g_def.references = 1; return true;
}
@@MAIN
    CTCInventoryItem* item = (CTCInventoryItem*)g_object; At<void*>(g_object, 4) = g_thing; At<void*>(g_thing, 0x70) = &g_def; g_def.references = 1;
    item->CTCInventoryItem::OnCreate();
    CHECK(strcmp(g_log, "subc ") == 0 && g_def.references == 1 && At<void*>(g_object, 0xc) == g_blob && Only(4, 0x10) && g_object[8] == 0xAB);
    g_log[0] = 0; g_last = true; item->CTCInventoryItem::OnCreate();
    CHECK(strcmp(g_log, "subc deleted ") == 0 && g_def.references == 0);
''','void CTCInventoryItem::')
w('00578797','CTCInventoryExperience::OnSerialise(CPersistContext&, bool)','From the code in Fable.exe: the flag at +0x1a0 and the vector at +0x248 are transferred, in this order, under the names OpenedExperienceSpending and TutorialsPlayed.','''template<> void CPersistContext::Transfer<bool>(const char* name, bool& value) { CHECK((void*)this == (void*)g_blob); strcat(g_log, name); Log("+", &value); }
template<> void CPersistContext::TransferVector<CCharString>(const char* name, std::vector<CCharString, std::allocator<CCharString> >& value) { CHECK((void*)this == (void*)g_blob); strcat(g_log, name); Log("+", &value); }
@@MAIN
    CTCInventoryExperience* experience = (CTCInventoryExperience*)g_object;
    experience->CTCInventoryExperience::OnSerialise(*(CPersistContext*)g_blob, false);
    experience->CTCInventoryExperience::OnSerialise(*(CPersistContext*)g_blob, true);
    CHECK(strcmp(g_log, "OpenedExperienceSpending+1a0 TutorialsPlayed+248 OpenedExperienceSpending+1a0 TutorialsPlayed+248 ") == 0 && Only(0, 0));
''','void CTCInventoryExperience::')
w('0061a220','CTCInventoryQuests::GetScreenName() const','From the code in Fable.exe: the text number at +0x1ec of the definition at +0x68 goes to GetInventoryText of the same object, whose string is returned; a counted copy of the definition is held for the call and given back, and slot 1 runs only for the last reference.','''struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; unsigned char body[0x400]; } g_def;
static bool g_last;
CWideString::CWideString(const CWideString& other) { At<void*>(this, 0) = At<void*>((void*)&other, 0); }
CWideString::~CWideString() { }
CWideString NInventory::CTCInventoryBase::GetInventoryText(long text) const
{
    CHECK((void*)this == (void*)g_object && g_def.references == 2); sprintf(g_log + strlen(g_log), "text%ld ", text); if (g_last) g_def.references = 1;
    static void* words = g_blob; return *(CWideString*)&words;
}
@@MAIN
    CTCInventoryQuests* quests = (CTCInventoryQuests*)g_object; At<void*>(g_object, 0x68) = &g_def; g_def.references = 1; At<long>(&g_def, 0x1ec) = 4711;
    { CWideString name = quests->CTCInventoryQuests::GetScreenName(); CHECK(At<void*>(&name, 0) == g_blob); }
    CHECK(strcmp(g_log, "text4711 ") == 0 && g_def.references == 1 && Only(0x68, 0x6c));
    g_log[0] = 0; g_last = true; quests->CTCInventoryQuests::GetScreenName(); CHECK(strcmp(g_log, "text4711 deleted ") == 0);
''','CWideString CTCInventoryQuests::')
MAPS='''typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
static Entry g_entries[2]; static bool g_member;
static void SetComponent(ETCInterfaceType type, void* component)         // the thing has this one component, or none
{
    unsigned long* bits = &At<unsigned long>(g_thing, 0x20); memset(bits, 0, 36); if (component) bits[type >> 5] = 1UL << (type & 31);
    g_entries[0].first = type; g_entries[0].second = (CTCBase*)component; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 1; At<void*>(g_thing, 0x4c) = g_entries + 1;
}
'''
w('0075d8f0','CTCCameraPointShapeActivationBase::IsLeafCriteriaMet()','From the code in Fable.exe: false when the global switch is off or the thing has no shape manager; otherwise the byte at +0x1c of that component. Nothing is written.','bool g_cameraPointsEnabled;\n'+MAPS+'''@@MAIN
    CTCCameraPointShapeActivationBase* point = (CTCCameraPointShapeActivationBase*)g_object; At<void*>(g_object, 4) = g_thing; static unsigned char manager[0x40];
    for (int i = 0; i < 8; ++i) {
        g_cameraPointsEnabled = (i & 1) != 0; memset(manager, 0xFF, sizeof manager); manager[0x1c] = (i & 2) != 0; SetComponent(TCI_SHAPE_MANAGER, i & 4 ? manager : 0);
        CHECK(point->CTCCameraPointShapeActivationBase::IsLeafCriteriaMet() == (i == 7));
    }
    CHECK(Only(4, 8));
''','bool CTCCameraPointShapeActivationBase::')
w('0075d9a0','CTCCameraPointBuilding::Validate(CCharString&) const','From the code in Fable.exe: the tests in their order and the text that each writes; the position of the point is asked of its thing, and the building is the owner in the owned-entity component of that thing.',MAPS+'''static const char* g_text; static CBaseObject* g_owner; static bool g_inside; static C3DVector g_position; static unsigned char g_building[0x100], g_owned[0x20];
const CCharString& CCharString::operator=(const char* text) { CHECK((void*)this == (void*)g_blob); g_text = text; return *this; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { CHECK((void*)this == (void*)(g_owned + 0xd)); return g_owner; }
const C3DVector& CThing::GetPos() const { CHECK((void*)this == (void*)g_thing); return g_position; }
bool CThingBuilding::IsPointInside(const C3DVector& point) const { CHECK((void*)this == (void*)g_building && &point == &g_position); return g_inside; }
@@MAIN
    CTCCameraPointBuilding* point = (CTCCameraPointBuilding*)g_object; At<void*>(g_object, 4) = g_thing;
    for (int i = 0; i < 256; ++i) {
        bool owned = i & 1, exit = (i & 2) != 0, start = (i & 4) != 0, owner = (i & 8) != 0, dead = (i & 16) != 0, building = (i & 32) != 0; g_inside = (i & 64) != 0;
        SetComponent(TCI_OWNED_ENTITY, owned ? g_owned : 0); g_owner = owner ? (CBaseObject*)g_building : 0; g_building[0x91] = dead; At<unsigned long>(g_building, 0x6c) = building ? 0x40 : 0xBF;
        At<bool>(g_object, 0x40) = (i & 128) != 0; At<bool>(g_object, 0x41) = exit; At<bool>(g_object, 0x42) = start; g_text = "";
        const char* expected = !owned ? "CAMERA_POINT_BUILDING is not attached to a building!" : start && exit ? "CAMERA_POINT_BUILDING is both start and end point!"
            : !owner || dead || !building ? "CAMERA_POINT_BUILDING is attached to something other than a building!" : exit && g_inside ? "point is inside building but flagged as an exit point!"
            : start && !g_inside ? "point is not inside building but is flagged as a start point!" : "";
        CHECK(point->CTCCameraPointBuilding::Validate(*(CCharString*)g_blob) == (*expected == 0) && strcmp(g_text, expected) == 0);
    }
    CHECK(Only(4, 0x43));
''','bool CTCCameraPointBuilding::')
