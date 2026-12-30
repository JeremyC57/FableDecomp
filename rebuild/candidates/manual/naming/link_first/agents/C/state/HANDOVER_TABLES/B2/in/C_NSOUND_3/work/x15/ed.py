p='SCRATCH/lanes/CD2/n3/gent5.py'; t=open(p).read()
b="'00c09380':'SWEEP("; print(t.count(b)); assert t.count(b)==1
t=t.replace(b,"'00c09380':'Parts(); Dirty((Holder*)g_s)->~Holder(); CHECK(g_s[0] != g_own && g_s[1] != g_list);   // the tables of the bases stand in the object at the end\\n    for (int late = 1; late < 3; ++late) { int caught = 0; Parts(); g_log[0] = 0; g_burst = late; try { Dirty((Holder*)g_s)->~Holder(); } catch (int) { caught = 1; } CHECK(caught && Cnt(\\'I\\') == 1 && Cnt(\\'X\\') == 1 && g_s[1] != g_list); }   // a member that throws while it is destroyed: the others go all the same, none twice\\n    SWEEP(")
b="'00c1ac40':'g_pfn"; assert t.count(b)==1
t=t.replace(b,"'00c1ac40':'{ long own = g_f[0]; int caught = 0; g_fuse = 1; try { new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); } catch (int) { caught = 1; } CHECK(caught && g_f[0] != own); }   // the first member throws: the table of the base stands in the object again\\n    g_pfn")
b="'00c094a0':'s.files"; assert t.count(b)==1
t=t.replace(b,"'00c094a0':'s.files = 0; Run(&s); { long own = g_s[0], list = g_s[1]; int caught = 0; g_fuse = 1; try { Run(&s); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != own && g_s[1] != list); }   // the tree throws: the tables of the bases stand in the object again\\n    s.files")
a="# every call of the row's function starts on a stack"; assert t.count(a)==1
t=t.replace(a,"""sub('00c09380',('LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return 0; }','LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return (LHA::CAtmosSystem*)0x77; }'),('void CSoundSystem::StopMusic() { CHECK((void*)this == g_s);','static long g_own; void CSoundSystem::StopMusic() { CHECK((void*)this == g_s && GetAtmosSystem() == (LHA::CAtmosSystem*)0x77); g_own = g_s[0];'),
 ('PKCTRRedblackTree::~PKCTRRedblackTree() { CHECK((void*)this == g_s + 3); Step("X"); }','PKCTRRedblackTree::~PKCTRRedblackTree() { Gone(this); }'),('CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); }','static int g_burst; CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); if (g_burst == 1) { g_burst = 0; throw 4; } }'),
 ('class PKCTRRedblackTree {','static void Gone(void*); class PKCTRRedblackTree {'),('U::IsLess(const void*, const void*) const { return 0; }','U::IsLess(const void*, const void*) const { return 0x77; }'),
 ('struct Holder {','typedef int (__fastcall* LESS)(void*, int, const void*, const void*); static long g_list; static void Gone(void* tree) { CHECK(tree == g_s + 3 && ((LESS*)g_s[1])[1](g_s + 1, 0, 0, 0) == 0x77); g_list = g_s[1]; Step("X"); if (g_burst == 2) { g_burst = 0; throw 4; } }\\nstruct Holder {'))
sub('00c1ac40',('void* CMapNodeAllocator::Allocate() { return 0; }','void* CMapNodeAllocator::Allocate() { return (void*)0x77; }'),('CHECK(g_f[7] && g_f[7] != g_f[0]);','CHECK(((CMapNodeAllocator*)(g_f + 7))->Allocate() == (void*)0x77);'))
"""+a)
t=t.replace("\\b(Run|Seen|Step|Cnt|Status|Parts|Rec|Add|Hook|Faults)$","\\b(Run|Seen|Step|Cnt|Status|Parts|Rec|Add|Hook|Faults|Gone)$"); assert 'Faults|Gone' in t
open(p,'w').write(t)
