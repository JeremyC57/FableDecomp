"""clean.py: tidies an edited row: comments go back to their declaration, comments whose declaration went away go, doubled access labels go. The code (text without comments and white space) stays the same, else the text is returned as it was"""
import re
def core(s):
    s=re.sub(r'//[^\n]*','',s); s=re.sub(r'\b(?:private|public|protected):\s*(?=(?:private|public|protected):|\})','',s); return re.sub(r'\s+','',s)
def clean(new,old):
    nl='\r\n' if '\r\n' in new else '\n'; t=new.replace('\r\n','\n'); o=old.replace('\r\n','\n'); had=set(o.split('\n'))
    L=t.split('\n'); out=[]; k=0
    while k<len(L):
        l=L[k]; n=L[k+1] if k+1<len(L) else ''
        m=re.match(r'^(.*?;)((?:class|struct|enum|namespace|template)\b[^\n]*;?\s*\}*)$',l)
        if m and re.match(r'^\s*//',n) and n not in had:
            for h in had:
                if h.startswith(m.group(1)) and h[len(m.group(1)):].strip()==n.strip(): out.append(h); out.append(m.group(2)); break
            else: out.append(m.group(1)+'   '+n.strip()); out.append(m.group(2))
            k+=2; continue
        if re.match(r'^\s+//',l) and l not in had and not re.match(r'^\s*//',L[k-1] if k else ''): k+=1; continue      # the declaration went away
        if not l.strip() and l not in had and l!='' : k+=1; continue
        if len(l)-len(l.lstrip(' '))==1 and l not in had: l=l[1:]
        l=re.sub(r'\b(?:private|public|protected):\s*(?=(?:private|public|protected):|\})','',l) if l not in had else l
        out.append(l.rstrip() if l not in had else l); k+=1
    r='\n'.join(out)
    if t.endswith('\n') and not r.endswith('\n'): r+='\n'
    return (r if core(r)==core(t) else t).replace('\n',nl)
