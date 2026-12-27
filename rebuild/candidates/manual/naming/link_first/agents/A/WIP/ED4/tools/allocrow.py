"""allocrow.py : a TC factory row takes its PDB name: static CTCBase* __fastcall [NS::]CLS::Alloc(CThing&) (the body moves into the rightly named member); alloc(text, cls, ns, ctorref)"""
import re
def alloc(t,cls,ns='',ref=True):
    full=(ns+'::' if ns else '')+cls
    sym='?Alloc@%s@%sSIPAVCTCBase@@AAVCThing@@@Z'%(cls,(ns+'@' if ns else '')+'@')
    m=re.search(r'^(class|struct)\s+%s\b[^;{]*\{(.*?)^\};'%re.escape(cls),t,re.S|re.M)
    assert m,cls
    size=re.search(r'unsigned char\s+_body\[[^\]]*\];[^\n]*',m[2])
    if size: size=size[0]
    else:
        n=re.search(r'operator new\(\s*(0x[0-9A-Fa-f]+|\d+)\s*\)',t)[1]; size='unsigned char _body[%s];'%n
    ct=re.search(r'%s\(([^()]*)\);\s*(//[^\n]*)?'%re.escape(cls),m[2]); note=(ct[2] if ct and ct[2] else '') 
    body='class %s { public:\n    static CTCBase* __fastcall Alloc(CThing& thing);\n    %s\n    %s(CThing%s owner);%s\n};'%(cls,size,cls,'&' if ref else '*','                   '+note if note else '')
    if ns: body='namespace %s {\n%s\n}'%(ns,body)
    f=re.search(r'^[^\n/]*%s_Alloc\s*\([^)]*\)\s*\{.*?^\}'%re.escape(cls),t,re.S|re.M)
    assert f,cls+' function'
    fn='// Naming: %s is the name of this factory in the PDBs (Ego_r and FableWin); the registry at 0x004EE23F calls it by that name.\nCTCBase* __fastcall %s::Alloc(CThing& thing)\n{\n    return (CTCBase*)new %s%s(%s);\n}'%(sym,full,full if ns else cls,'','thing' if ref else '&thing')
    t=t[:f.start()]+fn+t[f.end():]
    t=t[:m.start()]+body+t[m.end():]
    if not re.search(r'^class CTCBase;',t,re.M):
        t=re.sub(r'^class CThing;[^\n]*\n','class CThing;\nclass CTCBase;\n',t,1,re.M) if re.search(r'^class CThing;',t,re.M) else t.replace('namespace %s {\nclass %s'%(ns,cls) if ns else 'class %s {'%cls,'class CThing;\nclass CTCBase;\n'+('namespace %s {\nclass %s'%(ns,cls) if ns else 'class %s {'%cls),1)
    t=re.sub(r'^// Leaf:[^\n]*\n','',t,1,re.M)
    return '// Leaf: %s\n'%sym+t,sym
