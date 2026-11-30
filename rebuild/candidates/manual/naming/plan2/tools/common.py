import json,re,os,csv,collections,sys
R="/home/user/FableDecomp"; W="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentPLAN2"
N=R+"/rebuild/candidates/manual/naming"; P=R+"/rebuild/candidates/manual/pending"
sys.path.insert(0,P+"/2026-11-29_nf498_handback/tools")
OPENST=("standin","split_fixable","split_unknown","split_pdb_multi","rtti_conflict","rtti_identified")
def rec(): return json.load(open(W+"/rec.json"))
def tsv(p):
    with open(p,newline='',encoding='utf-8',errors='replace') as f: return list(csv.DictReader(f,delimiter='\t',quoting=csv.QUOTE_NONE))
def scope(sym):
    """class scope list (innermost first) of an MSVC-mangled name; [] for globals / C names"""
    if not sym or not sym.startswith('?'): return []
    s=sym[1:]
    if s.startswith('?_7') or s.startswith('?_8') or s.startswith('?_R'): s=s[3:] if not s.startswith('?_R') else s[4:]
    elif s.startswith('?_'): s=s[3:]
    elif s.startswith('?$'):  # function template: skip template name+args is hard; mark
        m=re.match(r'\?\$[A-Za-z_0-9]+@',s); return ['<ftpl>']
    elif s.startswith('?'): s=s[2:]
    else:
        i=s.find('@');
        if i<0: return []
        s=s[i+1:]
    out=[]
    while s and not s.startswith('@'):
        if s.startswith('?$'):
            m=re.match(r'\?\$([A-Za-z_0-9]+)@',s); out.append('?$'+(m.group(1) if m else '')); break
        if s.startswith('?'): out.append('<anon>'); break
        i=s.find('@')
        if i<0: break
        if s[0].isdigit(): out.append('<backref>'); s=s[1:]; continue
        out.append(s[:i]); s=s[i+1:]
    return out
def basename(sym):
    if not sym.startswith('?'): return sym
    s=sym[1:]
    if s.startswith('?'):
        return s[:3] if s[1]=='_' else s[:2]
    return s.split('@')[0]
