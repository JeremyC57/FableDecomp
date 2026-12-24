"""st1.py ROW... : text cure through engine/CScriptThing.h: two opt-ins at the end of the header, the rows' own bodies of GetPThing / IsAlive go. Drafts in $L/viewst/draft"""
import os,sys,re,subprocess
sys.path.insert(0,os.environ['KEEP']); R=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C
L=os.environ['L']; V=L+'/viewst/'; H='rebuild/include/engine/CScriptThing.h'
h=subprocess.run(['git','show','HEAD:'+H],cwd=os.environ['W'],capture_output=True,text=True).stdout; k='#endif // FABLE_ENGINE_CSCRIPTTHING_H'; assert h.count(k)==1 and 'INLINE_GETPTHING' not in h
h=h.replace(k,'''// Per-TU opt-ins (off by default), one switch per member: the text of the landed home, for a TU that expands the member or keeps its
// pick-any copy. Without them the member is declared only.
#ifdef FABLE_RETAIL_CSCRIPTTHING_INLINE_GETPTHING
// Home 0x004AAA60, ?GetPThing@CScriptThing@@UBEPAVCThing@@XZ (Ego_r.pdb, FableWin.pdb).
inline CThing* CScriptThing::GetPThing() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return 0;
    return imp->GetPThing();
}
#endif
#ifdef FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
// Home 0x004AB130, ?IsAlive@CScriptThing@@UBE_NXZ (Ego_r.pdb, FableWin.pdb). The blocks above spell the test with IsNull() and
// operator->, which leaves copies of these two in a TU that has no other use for them; the bytes of IsAlive are the same.
inline bool CScriptThing::IsAlive() const { const CScriptThing* imp = PImp.Data; return imp != 0 && imp->IsAlive(); }
#endif
'''+k); open(V+H,'w').write(h)
M={'GETPTHING':r'CThing\s*\*\s*CScriptThing::GetPThing\s*\(\s*\)\s*const\s*','ISALIVE':r'bool\s+CScriptThing::IsAlive\s*\(\s*\)\s*const\s*'}
for a in R:
    s=C.text(C.ent[a]); use=[]
    for m,rx in M.items():
        q=re.findall(r'(?m)^[ \t]*(?:FABLE_FORCEINLINE|inline)\s+'+rx+r'\{[^{}]*\}[ \t]*(?://.*)?\n?',s)
        if len(q)!=1: continue
        t=s.replace(q[0],'',1)
        s=t; use.append((m,q[0].strip()))
    inc=re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]+"engine/CScriptThing\.h".*\n',s)
    if not use or not inc: print(a,'BY HAND',len(use),bool(inc)); continue
    d=''.join('#define FABLE_RETAIL_CSCRIPTTHING_INLINE_%s   // 0x%s\n'%(m,{'GETPTHING':'004AAA60','ISALIVE':'004AB130'}[m]) for m,_ in use)
    s=s[:inc.start()]+d+s[inc.start():]; open(V+'draft/%s.cpp'%a,'w',errors='surrogateescape').write(s); print(a,'ok',' '.join(m for m,_ in use),'| forced' if any(q.startswith('FABLE_F') for _,q in use) else '')
