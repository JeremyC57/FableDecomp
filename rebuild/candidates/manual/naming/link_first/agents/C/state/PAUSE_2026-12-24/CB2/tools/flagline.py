"""flagline(path,cf): make a stale `// Flags:` line say what the catalog compiles with"""
import re
st=lambda x:' '.join(t for t in x.split() if t not in('/O2','/Oy','/W3','none','(none)'))
def fix(p,cf):
    b=open(p,'rb').read(); m=re.search(rb'^// Flags:[ \t]*([^\r\n]*?)[ \t]*(?=\r?$)',b,re.M)
    if m and st(m.group(1).decode())!=st(cf):
        b=b[:m.start(1)]+(cf or 'none').encode()+b[m.end(1):]; open(p,'wb').write(b); return m.group(1).decode()
