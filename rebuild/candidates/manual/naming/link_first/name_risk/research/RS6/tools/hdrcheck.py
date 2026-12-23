"""hdrcheck.py: writes every changed header again and checks: without the new macros the text is the old one, and no assert changes its number"""
from edit import *
def chk():
    bad=[]
    for h in sorted({v[0] for v in hblocks().values()}):
        n=hdr_text(h); o=open(W+'/rebuild/include/'+h,encoding='utf-8',errors='surrogateescape',newline='').read()
        s=re.sub(r'#ifdef \w+_DECL\d*\r?\n(?:public|protected|private):\r?\n    [^\n]*\n#endif\r?\n','',n)
        ln=lambda t:{(re.sub(r'\s+','',m.group(2)),int(m.group(1)[:-1]) if m.group(1) else None) for m in re.finditer(r'FABLE_STATIC_ASSERT(?:_AT)?\((\d+,)?([^\n]*)',t)}
        num=lambda t:[(re.sub(r'\s+','',l.split('(',1)[1]),k+1) for k,l in enumerate(t.split('\n')) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]
        eff=lambda t:sorted([(re.sub(r'\s+','',re.sub(r'^\d+,\s*','',l.split('(',1)[1])),int(re.match(r'\s*FABLE_STATIC_ASSERT_AT\((\d+)',l).group(1)) if '_AT(' in l else k+1) for k,l in enumerate(t.split('\n')) if re.match(r'\s*FABLE_STATIC_ASSERT(_AT)?\(',l)])
        un=lambda t:re.sub(r'\s+','',re.sub(r'FABLE_STATIC_ASSERT_AT\(\d+, ','FABLE_STATIC_ASSERT(',t))
        if un(s)!=un(o) or eff(n)!=eff(o): bad.append((h,un(s)==un(o),eff(n)==eff(o)))
        open(HINC+'/'+h,'w',encoding='utf-8',errors='surrogateescape',newline='').write(n)
    return len({v[0] for v in hblocks().values()}),bad
if __name__=='__main__': print(chk())
