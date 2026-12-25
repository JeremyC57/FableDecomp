# mksth3.py: R5's larger edits (14 rows of C) applied to HEAD and tidied -> nv/sth3/<row>.cpp
import os,re,glob,subprocess
L=os.environ['L'];W=os.environ['W'];P=os.environ['S']+'/r2/R5/PROPOSAL_004ab170/patches/larger_edit'; D=L+'/nv/sth3'
idx={f[-12:-4]:f for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')}
for r in '00704a80 00d1f610 00d34470 00dc8030 00dc8890 00dde940 00e0d6a0 00e6f040 00e83a20 00ea76e0 00eae910 00eb75f0 00ed41d0 00ed45a0'.split():
    t=open(idx[r],newline='').read(); crlf='\r\n' in t; o=f'{D}/{r}.cpp'; open(o,'w',newline='').write(t.replace('\r\n','\n')); q=o+'.p'; open(q,'w',newline='').write(open(f'{P}/{r}.patch',newline='').read().replace('\r\n','\n'))
    x=subprocess.run(['patch','-s','-F0',o,q],capture_output=True,text=True); os.remove(q)
    for z in glob.glob(o+'.orig')+glob.glob(o+'.rej'): os.remove(z)
    if x.returncode: print(r,'PATCH',x.stdout[:200]); continue
    t=open(o,newline='').read()
    t=re.sub(r'(CCountedPointer<CScriptThing> PImp;) +// \+0x08',r'\1               // +0x04',t)
    t=t.replace('class CScriptThing : public CBaseClass { virtual ~CScriptThing();\n public:                 // vtable 0x01238C8C, 12 bytes','class CScriptThing : public CBaseClass { public:                 // vtable 0x01238C8C, 12 bytes\n    virtual ~CScriptThing();                       // 0x004AA840, expanded in the deleting destructor 0x004AB170')
    t=re.sub(r'\n    ~CScriptThing\(\);\n',r'\n    virtual ~CScriptThing();                            // 0x004AA840, expanded in the deleting destructor 0x004AB170\n',t)
    # a stand-in of the info block that nothing uses any more
    for n in ('SScriptThingInfo','CCPPointerInfo'):
        if len(re.findall(r'\b'+n+r'\b',t))<=2:
            m=re.search(r'(?:^//[^\n]*\n)*^(?:struct|class) '+n+r'\b[^;{]*\{.*?^\};\n',t,re.S|re.M)
            print(r,n,len(re.findall(r'\b'+n+r'\b',t)),repr(m[0])[:300] if m else None)
    print(r,'PImp_ left',re.findall(r'[^\n]*PImp_(?:Data|Info)[^\n]*',t)[:4]); open(o,'w',newline='').write(t.replace('\n','\r\n') if crlf else t)
for r in '00e0d6a0 00e6f040 00ed41d0 00ed45a0'.split():
    o=f'{D}/{r}.cpp'; t=open(o,newline='').read(); e='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); n=len(t); t=re.sub(r'^struct SScriptThingInfo \{.*?^\};\n(?:\n(?=\n|#|class))?','',t,flags=re.S|re.M); assert len(t)<n,r; open(o,'w',newline='').write(t.replace('\n',e))
for r in '00d34470 00ea76e0 00eae910'.split():
    o=f'{D}/{r}.cpp'; t=open(o,newline='').read(); e='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); n=len(t); t=re.sub(r'^struct CCountedPointer_CScriptThing \{.*?^\};\n','',t,flags=re.S|re.M); assert len(t)<n,r
    if r=='00eae910': t=t.replace('class CCPPointerInfo;\n','')
    open(o,'w',newline='').write(t.replace('\n',e))
