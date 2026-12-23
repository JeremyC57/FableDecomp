import sys
d=open(sys.argv[1],'rb').read(); o=8; L=b''; out=sys.argv[2]; w=sys.argv[3:]
while o+60<=len(d):
    n=d[o:o+16].rstrip(); s=int(d[o+48:o+58]); b=d[o+60:o+60+s]; o+=60+s+(s&1)
    if n==b'//': L=b; continue
    if n[:1]==b'/' and n[1:].isdigit(): i=int(n[1:]); n=L[i:].split(b'\0')[0].split(b'/\n')[0]
    m=n.decode('latin1').replace('\\','/').split('/')
    m=[q for q in m if q][-1] if any(m) else ''
    if m[:-4] in w: open(out+'/'+m,'wb').write(b); print(m,s)
