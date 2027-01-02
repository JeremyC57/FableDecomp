p='w/V4/retest.py'; s=open(p).read()
i=s.index("// the last call before the object takes"); j=s.index("''')",i)
s=s[:i]+"""// This is the last call before the object takes its blocks from the stack, and the runtime's stack function leaves ecx in the first word of a block. ecx is 0
// here, so a pointer that the object forgets to set in its first block is 0 and the next write through it stops the test.
static int __fastcall Result(int, int half) { return half; }
static int (__fastcall* g_result)(int ecx, int half) = Result;
int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return g_result(0, ((Play*)vi->Setup)->Half); }"""+s[j:]; open(p,'w').write(s)
