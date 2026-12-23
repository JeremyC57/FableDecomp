"""claims.py: the newest claim of every address, also from comma lists; claims.newest(path) -> {address: (account, status, line, note)}"""
import re
def newest(p):
    c={}
    for i,l in enumerate(open(p,errors='replace'),1):
        w=l.rstrip('\n').split('\t')
        if len(w)<5: continue
        for a in re.findall(r'(?:0x)?\b([0-9a-fA-F]{8})\b',w[2].replace('0x','')): c[a.lower()]=(w[1],w[4],i,w[5] if len(w)>5 else '')
    return c
