"""g1vt.py : for every entry of group G1 the retail path by-passing our sources: a using row stores a vtable; its slot 0 is the 30-byte scalar deleting destructor whose call goes to 00F35B40.
Prints the entries with no such path. --wrong expects 00F35B30 instead (deliberate mistake: every entry must fail)."""
from common import *
sys.path.insert(0,ME+'/tools')
T=0xf35b30 if '--wrong' in sys.argv else 0xf35b40
D=inp();kit=set();ok=0;bad=[]
import csv,glob
G={a for f in glob.glob(ME+'/kits/G1/G1_??.tsv') for r in csv.DictReader(open(f),delimiter='\t') for a in r['owner_rows'].split(',')}
def path(a):
    b=rd(int(a,16),600)
    for m in re.finditer(rb'\xc7[\x00-\x07\x40-\x47\x44](?:.{0,2}?)(....)',b,re.S):
        v=struct.unpack('<I',m.group(1))[0]
        if not 0x1220000<=v<0x1370000 or v in(0x12c3224,0x1238c8c):continue
        s=struct.unpack('<I',rd(v,4))[0]
        if not 0x401000<=s<0x1220000:continue
        c=rd(s,8)
        if c[:4]==b'\x56\x8b\xf1\xe8' and s+8+struct.unpack('<i',c[4:8])[0]==T:return v,s
for i,d in enumerate(D):
    if d['addr']!='00f35b40' or i in(371,744,745):continue
    p=[x for x in map(path,d['rows'].split()) if x]
    if p:ok+=1
    else:bad.append((i,d['used'][:60],d['rows'][:40]))
print('entries',ok+len(bad),'with a retail vtable path',ok,'without',len(bad),bad[:8])
