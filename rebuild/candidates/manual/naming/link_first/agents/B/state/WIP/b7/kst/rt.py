import re,glob,sys,subprocess,os
K='/opt/fable_lane/p9_b7/kst/'; H='/opt/fable_lane/p9_b7/hw/'
def src(a): return open(glob.glob(H+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='utf-8').read()
def blk(s):
    m=re.search(r'template <class _ForwardIterator>[^\n]*\n__declspec\(noinline\) void __fastcall __destroy_aux\(.*?\n\}\n',s,re.S); return m
for a,mode in (('00656837','speed'),('0053cd69','size'),('00818ca0','size')):
    s=src(a); m=blk(s); b=m[0]
    decl=re.sub(r'\n\{\n.*\n\}\n$',';\n',b,flags=re.S).replace('__declspec(noinline) ','')
    open(K+'r/%s_decl.cpp'%a,'w').write(s.replace(b,decl))
    P={'speed':'#pragma optimize("s", off)\n#pragma optimize("t", on)\n%s#pragma optimize("s", on)\n','size':'#pragma optimize("s", on)\n%s#pragma optimize("s", off)\n#pragma optimize("t", on)\n'}[mode]
    open(K+'r/%s_prag.cpp'%a,'w').write(s.replace(b,P%b))
    open(K+'r/%s_end.cpp'%a,'w').write(s.rstrip('\n')+'\n'+{'speed':'#pragma optimize("s", off)\n#pragma optimize("t", on)\n','size':'#pragma optimize("s", on)\n'}[mode])
