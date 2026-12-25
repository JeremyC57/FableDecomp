"""hdrtidy.py OLDDIR FILE...: tidies the lines that vtopt.py added to a changed header (no blank at a line's end, no empty line behind its #endif, a comment goes back to its declaration)."""
import sys,os,difflib,re
O=sys.argv[1].rstrip('/')+'/'
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
for p in sys.argv[2:]:
    if not os.path.exists(O+os.path.basename(p)): continue
    t=rd(p); crlf='\r\n' in t; n=t.replace('\r\n','\n').split('\n'); o=rd(O+os.path.basename(p)).replace('\r\n','\n').split('\n'); new=set()
    for tag,a,b,c,d in difflib.SequenceMatcher(None,o,n,autojunk=False).get_opcodes():
        if tag!='equal': new|=set(range(c,d))
    out=[]                                         # (line, is new)
    for i,l in enumerate(n):
        if i in new:
            l=l.rstrip()
            if l=='' and out and out[-1][0].startswith('#endif') and out[-1][1]: continue
            m=re.match(r'\s{6,}(//.*)$',l)
            if m and len(out)>1 and out[-1][0].startswith('#endif') and out[-1][1] and out[-2][0].rstrip().endswith(';'):
                q=out[-2][0]; out[-2]=((q+' '*max(1,72-len(q))+m[1]),True); continue
        out.append((l,i in new))
    r='\n'.join(l for l,_ in out); sq=lambda x:x.split()
    assert sorted(sq(r))==sorted(sq('\n'.join(n))),p
    if r!='\n'.join(n): open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(r.replace('\n','\r\n') if crlf else r); print('tidied',os.path.basename(p))
