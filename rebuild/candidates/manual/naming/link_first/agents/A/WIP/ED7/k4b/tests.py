"""tests.py : tests of C_NAMES2_4. 0041c090 and 009ff8d0 keep theirs; 0041c260 calls the const name; 00b2d330 gets the names that the new object asks for; 00b2efb0 is new, on the object"""
import glob,os
W=os.environ['W'].rstrip('/')+'/rebuild/tests/'; rd=lambda a: open(glob.glob(W+'%s/%s/*_%s_test.cpp'%(a[:2],a[2:4],a))[0]).read()
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
def tests():
    X={a:rd(a) for a in('0041c090','009ff8d0')}
    X['0041c260']=one(rd('0041c260'),'?GetFrame@CGraphicInfoFrame@@QAE_NAAVCGraphicFrame@@KK@Z','?GetFrame@CGraphicInfoFrame@@QBE_NAAVCGraphicFrame@@KK@Z')
    X['00b2d330']=one(rd('00b2d330'),'#pragma comment(linker, "/alternatename:?Set@CGraphicBankStateBlock@@','#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Never")\n#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Never")\n#pragma comment(linker, "/alternatename:?Set@CGraphicBankStateBlock@@')
    # seen by the planted mistakes: the stack after the call, a text that is given back twice, the end of the layers, sizes just below a power of two
    for x,y in (('{ --g_texts; self->Chars = "gone"; }','{ CHECK(self->Chars >= g_chars[0] && self->Chars < g_chars[64]); --g_texts; self->Chars = "gone"; }'),
        ('g_wide += Any(2) * (g_wide / 4);','g_wide += Any(2) * (g_wide / 4); if (g_wide > 32 && Any(3) == 0) --g_wide; if (g_high > 32 && Any(3) == 0) --g_high;'),
        ('static Blend blends[RANDOM_LAYERS];','static Blend blends[RANDOM_LAYERS + 2];'),('g_cache.Now.Layers.last = g_cache.Now.Layers.end = blends + g_layer_count;','g_cache.Now.Layers.last = blends + g_layer_count; g_cache.Now.Layers.end = blends + RANDOM_LAYERS + 2;'),
        ('bool a = Row(&g_manager, 0, &g_cache, g_level, g_bump != 0);','char* stack = (char*)_alloca(16); bool a = Row(&g_manager, 0, &g_cache, g_level, g_bump != 0); CHECK(stack - (char*)_alloca(16) == 16);'),('#include <cstdarg>\n','#include <cstdarg>\n#include <malloc.h>\n')): X['00b2d330']=one(X['00b2d330'],x,y)
    t=rd('00b2eec0'); i=t.index('#include <cstdio>'); j=t.index('extern "C" void __fastcall Function(')
    X['00b2efb0']='''// Behaviour test of 0x00B2EFB0, std::__destroy_aux(CGraphicFrame* first, CGraphicFrame* last, const __false_type&), run on the row's own object.
// Expected from the code of Fable.exe: for each frame from first up to last, in that order, one reference goes. The last one runs Uninitialise when the bit IsInitialised is set, lets the texture go (count down; at
// zero its destroy function, then the block is freed) and frees the data. The pointer of each frame becomes 0, also when others hold the data; a frame without data stays. The frames around the range stay as they are.
'''+t[i:j]+'''extern "C" void __fastcall Function(FrameData** first, FrameData** last, const void* tag);
#pragma comment(linker, "/alternatename:@Function@12=??$__destroy_aux@PAVCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@0ABU__false_type@0@@Z")
static void Run(const char* what, int a, int b, int c, int from, int to, const char* log, unsigned long references, unsigned long count, unsigned long other)   // 0 and 1: the two data, 2: no data
{
    FrameData* data[3] = { &g_data[0], &g_data[1], 0 }; FrameData* was[5] = { &g_data[1], data[a], data[b], data[c], &g_data[1] }; FrameData* frames[5]; int i; memcpy(frames, was, sizeof was); g_log[0] = 0; char tag = 0x77;
    char* level = (char*)_alloca(16); Function(frames + 1 + from, frames + 1 + to, &tag); if (level - (char*)_alloca(16) != 16) Fail("the stack moved");
    Want(what, log, references, count); if (g_data[1].References != other || tag != 0x77) Fail(what); for (i = 0; i < 5; ++i) if (frames[i] != (i > from && i <= to ? 0 : was[i])) { printf("frame %d, ", i); Fail(what); }
}
static void Two(unsigned long first, unsigned char flags, bool block, unsigned long count, unsigned long second) { Make(0, first, flags, block, count); Make(1, second, 0x10, true, 1); }
int main()
{
    Two(1, 0x10, true, 1, 1); Run("no frame", 0, 1, 2, 1, 1, "", 1, 1, 1);
    Two(1, 0x10, true, 1, 1); Run("two and an empty one", 0, 1, 2, 0, 3, "u0 d0 B0 F0 u1 d1 B1 F1 ", 0, 0, 0);
    Two(1, 0x10, true, 1, 1); Run("the other order", 1, 2, 0, 0, 3, "u1 d1 B1 F1 u0 d0 B0 F0 ", 0, 0, 0);
    Two(3, 0x10, true, 1, 9); Run("one thing three times", 0, 0, 0, 0, 3, "u0 d0 B0 F0 ", 0, 0, 9);
    Two(4, 0x10, true, 1, 9); Run("one reference left", 0, 0, 0, 0, 3, "", 1, 1, 9);
    Two(5, 0x10, true, 1, 9); Run("only the middle one", 1, 0, 1, 1, 2, "", 4, 1, 9);
    Two(1, 0x10, true, 2, 9); Run("texture held by another", 2, 0, 1, 0, 2, "u0 F0 ", 0, 1, 9);
    Two(1, 0x10, false, 5, 9); Run("no texture", 0, 1, 1, 0, 1, "u0 F0 ", 0, 5, 9);
    Two(1, 0xEF, true, 1, 9); Run("every other flag, not initialised", 1, 1, 0, 2, 3, "d0 B0 F0 ", 0, 0, 9);
    Two(1, 0, false, 5, 9); Run("nothing to undo", 0, 2, 2, 0, 3, "F0 ", 0, 5, 9);
    printf(g_fails ? "00b2efb0_TEST FAIL\\n" : "00b2efb0_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''
    return X
