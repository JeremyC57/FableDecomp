p='w/V4/retest.py'; s=open(p).read()
i=s.index("        one('static Play a, b;"); j=s.index("        one('g_wrong = g_shown",i)
s=s[:i]+"""        x='int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return ((Play*)vi->Setup)->Half; }'
        one(x,'''// the last call before the object takes its blocks from the stack: it fills the stack below with an address that cannot be read, so a pointer that the object forgets to set is noticed
static unsigned char* g_junk; static int __fastcall Dirty(int half) { unsigned char junk[4096]; std::memset(junk, 0xcd, sizeof junk); g_junk = junk; return half; }
static int (__fastcall* g_dirty)(int) = Dirty;
int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return g_dirty(((Play*)vi->Setup)->Half); }''')
"""+s[j:]; s=s.replace('g_resets = 0; g_dirty();','g_resets = 0;'); open(p,'w').write(s)
