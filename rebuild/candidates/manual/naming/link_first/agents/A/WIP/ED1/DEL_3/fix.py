import re
SIZE={'00457a83','0090059c','009018b8','00903177'}
def fix(p,t):
    if p in SIZE and 'optimize("s", on)' not in t:
        i=re.search(r'(?m)^(?!//)(?=\S)',t).start(); t=t[:i]+'#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`\n'+t[i:]
    return t
