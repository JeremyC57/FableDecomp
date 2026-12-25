import os,re,subprocess,textwrap
D=os.environ['L']+'/v12/u3/'; P=dict(l.split() for l in open(D+'thin2.txt'))
ls=lambda a:subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip()
SELF={'0041ab40':'the destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ','0052ccf0':'the destructor 0x0052CCF0 ??1CChangingStateComponent@NUISystem@@UAE@XZ','005408f0':'the destructor 0x005408F0 ??1CEditBox@NUISystem@@UAE@XZ','0054c3a0':'the constructor 0x0054C3A0 ??0CFrontEndList@NUISystem@@QAE@J@Z','00550230':'the destructor 0x00550230 ??1CMesh@NUISystem@@UAE@XZ','005541e0':'the destructor 0x005541E0 ??1CMorphingSprite@NUISystem@@UAE@XZ','0052d9e0':'the constructor 0x0052D9E0 ??0CObserver@NUISystem@@QAE@XZ'}
W=lambda s:(lambda w:['// '+w[0]]+['//   '+x for x in w[1:]])(textwrap.wrap(s,150,break_long_words=False,break_on_hyphens=False))
for a,p in P.items():
    f=ls(a); C=[l for l in open(D+'th/%s.cpp'%a,encoding='latin-1').read().split('\n') if l.startswith('//')]
    out=[]; skip=False
    for l in C:
        m=re.match(r'// ([A-Z][A-Za-z0-9 ]*?)(?: \([^)]*\))?:',l) or (l.strip()=='//') 
        if l.startswith(('// TU:','// Header:','// Headers:','// Was:')): skip=True; continue
        if skip and (l.strip()=='//' or not re.match(r'// [A-Z][a-z]+(\s\(two sources\))?:',l)): continue
        skip=False
        if l.strip()=='//': continue
        out.append(l)
    kind='function'
    t='\n'.join(out)
    t=t.replace("NF104 (q4924, 2026-11-19): moved off its gapscan `T::Set` / `T::Get` pad stand-in onto the shared engine/NUISystem_CSprite.h (the inline\n//   virtual, slot 142). ","")
    t=re.sub(r'NF104 \(q\d+, 2026-11-19\): moved off its gapscan `T::Set` / `T::Get` pad stand-in onto the shared engine/NUISystem_CSprite\.h \(the inline\n//   virtual, slot (\d+)\)\. Identity:',r'Identity (an inline virtual of engine/NUISystem_CSprite.h, slot \1):',t)
    t=t.replace('defined here makes the compiler emit','makes the compiler emit').replace('defined\n// here makes','makes')
    t+='\n'+'\n'.join(W('TU: VC7.1 writes the class\'s tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables. This function comes from the file of %s, which stores them; it is included below with no code of its own here (an Option S thin row).'%SELF[p]))
    open(D+'src/%s.cpp'%a,'w').write(t+'\n#include "../src/compiled/%s"\n'%ls(p)[len('rebuild/src/compiled/'):])
    q=D+'src/compiled/'+ls(p)[len('rebuild/src/compiled/'):]; os.makedirs(os.path.dirname(q),exist_ok=True)
    if not os.path.lexists(q): os.symlink(D+'src/%s.cpp'%p,q)
