# msvcguard.py KIT|STAGE_REBUILD_DIR : new control pragmas (more than HEAD's file has) that stand outside an _MSC_VER block. Prints one line per file, last line a sum.
import sys,os,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; a=sys.argv[1]
st=a if os.path.isdir(a) else S+'codex_review/kits/'+a+'/stage/rebuild'
P=re.compile(r'^\s*#\s*pragma\s+(optimize|inline_depth|auto_inline|inline_recursion)\b')
def bare(t):
    c=collections.Counter(); st=[]
    for l in t.splitlines():
        s=l.strip()
        if re.match(r'#\s*if',s): st.append('_MSC_VER' in s and not re.match(r'#\s*ifndef',s))
        elif re.match(r'#\s*el',s) and st: st[-1]=('_MSC_VER' in s) if 'elif' in s else (not st[-1] and False)
        elif re.match(r'#\s*endif',s) and st: st.pop()
        elif P.match(l) and not any(st): c[P.match(l)[1]]+=1
    return c
n=f=0
for p,_,fs in os.walk(st):
    for x in fs:
        if not x.endswith(('.cpp','.h')) or x.endswith('_test.cpp'): continue
        q=os.path.join(p,x); h=S+'wt_coord/rebuild/'+os.path.relpath(q,st); f+=1
        new=bare(open(q,errors='replace').read())-(bare(open(h,errors='replace').read()) if os.path.exists(h) else collections.Counter())
        if new: n+=1; print('UNGUARDED',os.path.relpath(q,st),dict(new))
print('MSVCGUARD',a,'files',f,'with new unguarded pragmas',n); sys.exit(n>0)
