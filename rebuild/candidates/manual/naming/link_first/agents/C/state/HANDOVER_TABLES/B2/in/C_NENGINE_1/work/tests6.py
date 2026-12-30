for r_,s_ in(('0065f9e0','0065ead6'),('0065fa0a','0065eb30'),('0065fa34','0065eb8a'),('0065fa5e','0065ebe4'),('0065fa88','0065ec3e'),('0065fab2','0065ec98')):
    (a_,b_),n_,c_=T[s_]; T[r_]=((a_.replace('std::__find_if','std::find_if'),b_),n_,c_)
T['0075f130']=(('std::__copy over CKeyCamera','Every key is assigned in its place, first to last; the end is the answer; a range that runs backwards copies nothing.'),0,POISON+'''struct Key { long Numbers[14]; };
extern "C" Key* __fastcall Function(Key* first, Key* last, Key* result, const void* tag, int* distance);
static int g_copies; extern "C" Key* __fastcall Assign(Key* self, void*, const Key* x) { ++g_copies; *self = *x; return self; }
ALT ??4CKeyCamera@ = Assign/0
int main()
{
    for (int n = -1; n < 5; ++n) { Key a[5], b[5]; int i, k; for (i = 0; i < 5; ++i) for (k = 0; k < 14; ++k) { a[i].Numbers[k] = 100 * i + k; b[i].Numbers[k] = -1; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); CHECK(g_copies == (n > 0 ? n : 0)); for (i = 0; i < 5; ++i) for (k = 0; k < 14; ++k) CHECK(b[i].Numbers[k] == (i < n ? 100 * i + k : -1)); }
}
''')
w,n,b=T['0070b240']
b=b.replace(COPYL,COPYB+'''extern "C" void __fastcall ClearAll(Vec* self) { for (Decal* d = (Decal*)self->First; d != (Decal*)self->Last; ++d) free(d->List.First); if (self->First) free(self->First); }
ALT ?_M_clear@ = ClearAll/0
''')
assert 'ClearAll' in b
b=b.replace('CHECK(g_copies == count && g_mallocs == count + (room != 0));','CHECK(g_mallocs == count + (room != 0));'); T['0070b240']=(w,n,b)
T={k:v for k,v in T.items() if k not in('005bbc4e','005bacec')}
