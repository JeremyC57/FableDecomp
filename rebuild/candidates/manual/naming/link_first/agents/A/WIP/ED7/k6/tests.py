"""tests.py : the new test of 0x004CBBB0, after the one of 0x004CBB80"""
import glob,os
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
def tests():
    t=open(glob.glob(os.environ['W'].rstrip('/')+'/rebuild/tests/00/4c/*_004cbb80_test.cpp')[0]).read(); i=t.index('#include <cstdio>'); t='''// Behaviour test of 0x004CBBB0, the copy constructor of pair<CIntelligentPointer<CThing>, CTCBase*>, run on the row's own object.
// Expected from the code of Fable.exe: the base constructor of the first member, then the vtable of CIntelligentPointer<CThing>, then the item of the source goes into it; also a null item.
// Then the second member. The source stays. The pair is returned.
'''+t[i:]
    for a,b in (('static Pair g_new[3]; static Pointer g_source; static void* g_second;','static Pair g_new[3], g_from;'),('Log(p == &g_source ?','Log(p == &g_from.First ?'),('p->Data = item; g_second = &g_item; }','p->Data = item; g_from.Second = &g_item; }'),
        ('Function(Pair* self, int, Pointer* source, void** second);','Function(Pair* self, int, Pair* source);'),('@Function@16=??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABQAVCTCBase@@@Z','@Function@12=??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABU01@@Z'),
        ('g_source.Table = &g_item; g_source.Data = &g_log; g_second = 0; g_give = run ? 0 : &g_source;','g_from.First.Table = &g_item; g_from.First.Data = &g_log; g_from.Second = 0; g_give = run ? 0 : &g_from;'),('Function(&g_new[1], 0, &g_source, &g_second);','Function(&g_new[1], 0, &g_from);'),
        ('g_second != &g_item || g_source.Table != &g_item || g_source.Data != &g_log','g_from.Second != &g_item || g_from.First.Table != &g_item || g_from.First.Data != &g_log')): t=one(t,a,b)
    return {'004cbbb0':t.replace('004cbb80_TEST','004cbbb0_TEST')}
