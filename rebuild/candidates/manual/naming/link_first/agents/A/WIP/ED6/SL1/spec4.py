CT='??0CBaseIntelligentPointer@@QAE@XZ'; DT='??1CBaseIntelligentPointer@@UAE@XZ'; SP='?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z'; GP='?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ'
PF='''// A pointer is two words: the class table and the item. The base class's functions record their calls; its constructor leaves the base's table (0x11111111 here).
extern "C" void __fastcall base_ctor(unsigned int* self) { self[0] = 0x11111111u; self[1] = 0; note('b', self); }        // 0x00A01B10
extern "C" void __fastcall base_dtor(unsigned int* self) { note('d', self, self[1]); }        // 0x00A01C10
'''
PS='extern "C" void __fastcall set_item(unsigned int* self, int, unsigned int item) { note(\'s\', self, item, self[0]); self[1] = item; }        // 0x00A01B90\n'
PG='extern "C" unsigned int __fastcall get_item(unsigned int* self) { note(\'g\', self); return self[1]; }        // 0x00A01B50\n'
PD='''    // slot 0, the deleting destructor: the base destructor, then the free on bit 0 alone
    for (unsigned int flags = 0; flags < 8; ++flags) {
        unsigned int p[4] = { (unsigned int)pointer_table, 0x1234, 0x55, 0x66 }; gN = 0;
        void* r = ((void* (__fastcall*)(void*, int, unsigned int))pointer_table[0])(p, 7, flags);
        ok &= r == p && gN == 1 + (int)(flags & 1) && is(0, 'd', p, 0x1234) && p[2] == 0x55 && p[3] == 0x66;
        if (flags & 1) ok &= is(1, 'f', p);
    }
'''
def ptr(a,kind):
    def f():
        D,U=table0(O+'/on/%s.obj'%a); t=[n for n in D if n.startswith('??_7?$CInt')][0]; own=[n for n in D if (n.startswith('??0?$CInt') or n.startswith('??$?0')) ]; own=[n for n in own if {'none':n.endswith('QAE@XZ'),'item':'ABV0@' not in n and not n.endswith('QAE@XZ'),'copy':'ABV0@' in n,'conv':n.startswith('??$?0')}[kind]][0]
        cls=t[10:].split('@@')[0].replace('$$CBV','const ').lstrip('V'); al={CT:'@base_ctor@4',DT:'@base_dtor@4'}; fn=PF
        if kind!='none': al[SP]='@set_item@12'; fn+=PS
        if kind in('copy','conv'): al[GP]='@get_item@4'; fn+=PG
        if kind=='none':
            fn+='extern "C" void* __fastcall target(unsigned int* self);\n'; b='''    for (int i = 0; i < 3; ++i) {
        unsigned int p[4] = { 0x77, 0x77 + i, 0x55, 0x66 }; gN = 0;
        ok &= target(p) == p && gN == 1 && is(0, 'b', p) && p[0] == (unsigned int)pointer_table && p[1] == 0 && p[2] == 0x55 && p[3] == 0x66;
    }
'''; dc='@target@4'; what='()'
        elif kind=='item':
            fn+='extern "C" void* __fastcall target(unsigned int* self, int, unsigned int item);\n'; b='''    // the item is set after the class table is in place, a null item too
    static const unsigned int kItem[] = { 0, 1, 0x00401000, 0xFFFFFFFFu };
    for (int i = 0; i < 4; ++i) {
        unsigned int p[4] = { 0x77, 0x77, 0x55, 0x66 }; gN = 0;
        ok &= target(p, 9, kItem[i]) == p && gN == 2 && is(0, 'b', p) && is(1, 's', p, kItem[i], (unsigned int)pointer_table);
        ok &= p[0] == (unsigned int)pointer_table && p[1] == kItem[i] && p[2] == 0x55 && p[3] == 0x66;
    }
'''; dc='@target@12'; what='(T* item)'
        else:
            fn+='extern "C" void* __fastcall target(unsigned int* self, int, unsigned int* other);\n'; b='''    // the item of the other pointer is read, then set; the other pointer stays as it is
    static const unsigned int kItem[] = { 0, 1, 0x00401000, 0xFFFFFFFFu };
    for (int i = 0; i < 4; ++i) {
        unsigned int p[4] = { 0x77, 0x77, 0x55, 0x66 }, q[2] = { 0x99, kItem[i] }; gN = 0;
        ok &= target(p, 9, q) == p && gN == 3 && is(0, 'b', p) && is(1, 'g', q) && is(2, 's', p, kItem[i], (unsigned int)pointer_table);
        ok &= p[0] == (unsigned int)pointer_table && p[1] == kItem[i] && p[2] == 0x55 && p[3] == 0x66 && q[0] == 0x99 && q[1] == kItem[i];
    }
'''; dc='@target@12'; what='(const CIntelligentPointer& other)' if kind=='copy' else '(CIntelligentPointer<CThingCreatureBase>& other)'
        gen(a,'CIntelligentPointer<%s>::CIntelligentPointer%s'%(cls,what),(own,dc),al,fn,b+PD,{t:'pointer_table'})
    return f
for l in open('w/SL1/kinds4').read().split('\n'):
    if l: SPEC[l.split()[0]]=ptr(*l.split())
SURF={'??_7CSurface@@6B@':'surface_table'}; SU='?Uninitialise@CSurface@@QAEXXZ'
SUF='extern "C" void* surface_table[];\nextern "C" void __fastcall surface_end(unsigned int* self) { note(\'s\', self, self[0] == (unsigned int)surface_table); }        // CSurface::Uninitialise 0x009F2E20, with the class table of CSurface in place\n'
SDD='''    // slot 0 of CSurface's table: ends the surface, then the free on bit 0 alone
    for (unsigned int flags = 0; flags < 8; ++flags) {
        unsigned int s[4] = { 0, 1, 2, 3 }; gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))surface_table[0])(s, 7, flags);
        ok &= r == s && gN == 1 + (int)(flags & 1) && is(0, 's', s, 1); if (flags & 1) ok &= is(1, 'f', s);
    }
'''
def s0066ccf0():
    gen('0066ccf0','CRegionMinimap::~CRegionMinimap()',('??1CRegionMinimap@@QAE@XZ','@target@4'),{SU:'@surface_end@4','?Uninitialise@CTexture@@QAEXXZ':'@texture_end@4'},SUF+'''extern "C" void __fastcall texture_end(void* self) { note('t', self); }        // CTexture::Uninitialise 0x009F9F70
extern "C" void __cdecl free(void* p) { note('m', p); }
extern "C" void __fastcall target(void* self);
''','''    // the theme colours (+0x58) and the cells (+0x48) are freed when there are any, then the texture (+0x34) and the surface (+0x24) end
    for (int i = 0; i < 4; ++i) {
        unsigned int m[32], cells = 0, colours = 0; for (int w = 0; w < 32; ++w) m[w] = 0x100 + w;
        m[0x48 / 4] = i & 1 ? (unsigned int)&cells : 0; m[0x58 / 4] = i & 2 ? (unsigned int)&colours : 0; gN = 0; target(m); int k = 0;
        if (i & 2) ok &= is(k++, 'm', &colours);
        if (i & 1) ok &= is(k++, 'm', &cells);
        ok &= is(k++, 't', m + 0x34 / 4) && is(k++, 's', m + 0x24 / 4, 1) && gN == k;
        for (int w = 0; w < 32; ++w) if (w != 0x24 / 4 && w != 0x48 / 4 && w != 0x58 / 4) ok &= m[w] == (unsigned int)(0x100 + w);
    }
'''+SDD,SURF)
SPEC['0066ccf0']=s0066ccf0
RT={**SURF,'??_7CRenderTarget@@6B@':'render_table'}
def s009fbd00():
    gen('009fbd00',"CRenderTarget::`scalar deleting destructor'(unsigned int flags)",('??_GCRenderTarget@@UAEPAXI@Z','@target@12'),{SU:'@surface_end@4','??1CBaseClass@@UAE@XZ':'@base_dtor@4'},SUF+'''extern "C" void __fastcall base_dtor(void* self) { note('b', self); }        // ~CBaseClass 0x0099A2E0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
''','''    // the depth surface (+0x14), the colour surface (+4), the base class, then the free on bit 0 alone
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    for (int i = 0; i < 8; ++i) {
        unsigned int o[12]; for (int w = 0; w < 12; ++w) o[w] = 0x200 + w;
        gN = 0; void* r = target(o, 5, kFlags[i]);
        ok &= r == o && gN == 3 + (int)(kFlags[i] & 1) && is(0, 's', o + 5, 1) && is(1, 's', o + 1, 1) && is(2, 'b', o); if (kFlags[i] & 1) ok &= is(3, 'f', o);
        for (int w = 0; w < 12; ++w) if (w != 1 && w != 5) ok &= o[w] == (unsigned int)(0x200 + w);
    }
'''+SDD,RT)
SPEC['009fbd00']=s009fbd00
def s00a10dc0():
    gen('00a10dc0','CRenderTarget::CRenderTarget(CSurface& target, CSurface& zbuffer)',('??0CRenderTarget@@QAE@AAVCSurface@@0@Z','@target@16'),{SU:'@surface_end@4','??1CBaseClass@@UAE@XZ':'@base_dtor@4','??0CBaseClass@@QAE@XZ':'@base_ctor@4','??4CSurface@@QAEAAV0@ABV0@@Z':'@assign@12'},SUF+'''extern "C" void* render_table[];
extern "C" void __fastcall base_dtor(void* self) { note('b', self); }        // ~CBaseClass 0x0099A2E0
extern "C" void __fastcall base_ctor(unsigned int* self) { self[0] = 0x11111111u; note('c', self); }        // CBaseClass() 0x0099A2D0
extern "C" void* __fastcall assign(unsigned int* self, int, void* other) { note('=', self, (unsigned int)other, self[0] == (unsigned int)surface_table, self[1] | self[2]); return self; }        // CSurface::operator= 0x009F2E70
extern "C" void* __fastcall target(void* self, int, void* surface, void* zbuffer);
''','''    unsigned int a[4] = { 1, 2, 3, 4 }, b[4] = { 5, 6, 7, 8 }, o[12]; for (int w = 0; w < 12; ++w) o[w] = 0x300 + w;
    // the base class, the two surfaces empty (their PAllocatedMemory is not written), then the two assignments in the order target, zbuffer
    ok &= target(o, 5, a, b) == o && gN == 3 && is(0, 'c', o) && is(1, '=', o + 1, (unsigned int)a, 1, 0) && is(2, '=', o + 5, (unsigned int)b, 1, 0);
    ok &= o[0] == (unsigned int)render_table && o[1] == (unsigned int)surface_table && o[5] == (unsigned int)surface_table && !(o[2] | o[3] | o[6] | o[7]);
    ok &= o[4] == 0x304 && o[8] == 0x308 && o[9] == 0x309 && o[10] == 0x30A && a[0] == 1 && a[3] == 4 && b[0] == 5 && b[3] == 8;
    // slot 0 of the class table: the depth surface, the colour surface, the base class, then the free on bit 0 alone
    for (unsigned int flags = 0; flags < 8; ++flags) {
        gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))render_table[0])(o, 7, flags);
        ok &= r == o && gN == 3 + (int)(flags & 1) && is(0, 's', o + 5, 1) && is(1, 's', o + 1, 1) && is(2, 'b', o); if (flags & 1) ok &= is(3, 'f', o);
    }
'''+SDD,RT)
SPEC['00a10dc0']=s00a10dc0
def s00a98860():
    gen('00a98860','CTemporaryBuffer::CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch)',('??0CTemporaryBuffer@@QAE@KPAVCHandleBasedMemoryPool@@PAVCScratchBuffer@@@Z','@target@20'),{'??0CBaseClassNonCopyable@@IAE@XZ':'@base_ctor@4','??1CTemporaryBuffer@@UAE@XZ':'@own_dtor@4','?Allocate@CHandleBasedMemoryPool@@QAE_NPAJKK@Z':'@pool_allocate@20','?Lock@CHandleBasedMemoryPool@@QAEXJ@Z':'@pool_lock@12','?GetPointerFromHandle@CHandleBasedMemoryPool@@QAEPAXJ@Z':'@pool_pointer@12','?Lock@CScratchBuffer@@QAE_NPAPAX@Z':'@scratch_lock@12'},'''static unsigned char gHeap[64], gPool[64], gScratch[64]; static bool gPoolOk; static void* gBuffer;
extern "C" void __fastcall base_ctor(unsigned int* self) { self[0] = 0x11111111u; note('b', self); }        // CBaseClassNonCopyable() 0x0099A2F0
extern "C" void __fastcall own_dtor(void* self) { note('d', self); }        // ~CTemporaryBuffer 0x00A98910
extern "C" bool __fastcall pool_allocate(void* self, int, long* handle, unsigned int size, unsigned int flags) { note('a', self, size, flags, (char*)handle - (char*)gBuffer); *handle = 0x4711; return gPoolOk; }        // 0x00A03180
extern "C" void __fastcall pool_lock(void* self, int, unsigned int handle) { note('l', self, handle); }        // 0x00A026F0
extern "C" void* __fastcall pool_pointer(void* self, int, unsigned int handle) { note('p', self, handle); return gPool; }        // 0x00A026B0
extern "C" bool __fastcall scratch_lock(void* self, int, void** out) { note('k', self, (char*)out - (char*)gBuffer, (unsigned int)*out); *out = gScratch; return true; }        // 0x009F4980
void* operator new[](unsigned int size) { note('n', 0, size); return gHeap; }
extern "C" void* __fastcall target(unsigned int* self, int, unsigned int size, void* pool, void* scratch);
''','''    // the scratch buffer when it is big enough and free, else the pool when it has the room, else the heap
    static const struct { unsigned int size; int scratch, locked, pool, poolOk; char from; } kCase[] = {
        { 16, 1, 0, 1, 1, 'k' }, { 32, 1, 0, 1, 1, 'k' }, { 33, 1, 0, 1, 1, 'p' }, { 16, 1, 1, 1, 1, 'p' }, { 16, 0, 0, 1, 1, 'p' }, { 16, 1, 1, 1, 0, 'n' }, { 33, 1, 0, 0, 1, 'n' }, { 16, 0, 0, 0, 1, 'n' },
        { 0, 1, 0, 0, 0, 'k' }, { 0xFFFFFFFFu, 1, 0, 0, 0, 'n' }, { 0xFFFFFFFFu, 1, 0, 1, 1, 'p' } };
    for (int i = 0; i < 11; ++i) {
        unsigned int o[8], pool = 0; for (int w = 0; w < 8; ++w) o[w] = 0x400 + w;
        struct { unsigned char pad[8]; unsigned char* buffer; unsigned char locked, x[3]; long bytes; } s; std::memset(&s, 0, sizeof s); s.locked = (unsigned char)kCase[i].locked; s.bytes = 32;
        void* ps = kCase[i].scratch ? &s : 0; void* pp = kCase[i].pool ? &pool : 0; gPoolOk = kCase[i].poolOk != 0; gBuffer = o; gN = 0;
        ok &= target(o, 3, kCase[i].size, pp, ps) == o && o[0] == (unsigned int)buffer_table && is(0, 'b', o) && o[2] == (unsigned int)pp && o[4] == (unsigned int)ps && o[6] == 0x406 && o[7] == 0x407;
        int k = 1; if (kCase[i].from != 'k' && pp) ok &= is(k++, 'a', pp, kCase[i].size, 0, 0xC);
        if (kCase[i].from == 'k') ok &= is(k++, 'k', ps, 4, 0) && o[1] == (unsigned int)gScratch && o[5] == 1 && o[3] == 0x403;
        if (kCase[i].from == 'p') ok &= is(k++, 'l', pp, 0x4711) && is(k++, 'p', pp, 0x4711) && o[1] == (unsigned int)gPool && o[5] == 0 && o[3] == 0x4711;
        if (kCase[i].from == 'n') ok &= is(k++, 'n', 0, kCase[i].size) && o[1] == (unsigned int)gHeap && o[5] == 2 && o[3] == (pp ? 0x4711u : 0x403u);
        ok &= gN == k;
    }
    for (unsigned int flags = 0; flags < 8; ++flags) {            // slot 0: the destructor of the class, then the free on bit 0 alone
        unsigned int o[8]; gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))buffer_table[0])(o, 7, flags);
        ok &= r == o && gN == 1 + (int)(flags & 1) && is(0, 'd', o); if (flags & 1) ok &= is(1, 'f', o);
    }
''',{'??_7CTemporaryBuffer@@6B@':'buffer_table'})
SPEC['00a98860']=s00a98860
def s00412c10():
    gen('00412c10','CPersistContext_TransferableVector<CActionInputControl>::Resize(long new_size)',('?Resize@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXJ@Z','@target@12'),{'?resize@?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@QAEXIABVCActionInputControl@@@Z':'@resize@16'},'''extern "C" void __fastcall resize(void* self, int, unsigned int n, const unsigned int* value)        // vector<CActionInputControl>::resize(n, value) 0x004129F0
{
    unsigned int all = 0; for (int w = 0; w < 7; ++w) all |= value[w];
    note('r', self, n, all);
}
extern "C" void __fastcall target(void* self, int, long size);
''','''    static const long kSize[] = { 0, 1, 7, 1000, -1, 0x7FFFFFFF };
    for (int i = 0; i < 6; ++i) {        // the vector at +4 is resized with one zeroed control of 0x1C bytes
        unsigned int vector[3] = { 1, 2, 3 }, o[3] = { 0x11, (unsigned int)vector, 0x33 }; gN = 0; target(o, 5, kSize[i]);
        ok &= gN == 1 && is(0, 'r', vector, (unsigned int)kSize[i], 0) && o[0] == 0x11 && o[1] == (unsigned int)vector && o[2] == 0x33 && vector[0] == 1 && vector[1] == 2 && vector[2] == 3;
    }
''',delete=False)
SPEC['00412c10']=s00412c10
exec(open('w/SL1/spec4b.py').read())
exec(open('w/SL1/spec4c.py').read())
exec(open('w/SL1/spec4d.py').read())
