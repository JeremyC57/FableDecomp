"""dtors.py [ROOT] : 7 tree-destructor pairs of E1_TYPED_1 (texts and table lines made by RTREE_1/edit.py's own code); writes part_dt.json"""
import os,re,sys,json
code=open(os.environ['KEEP']+'/RTREE_1/edit.py').read(); i=code.index("for a in ('004ae3b0'"); code=code[:i]
m=re.search(r"TREES='[^']*'",code); code=code.replace(m[0],"TREES='0047c6a0 004aa650 0056de50 005e1f30 006f4c20 00782fe0 00824830'")
code=code.replace("('??1?$map@','??1?$multimap@')","('??1?$map@','??1?$multimap@','??1?$set@')")
m=re.search(r"CALLED=\{.*\}\n",code); code=code.replace(m[0],"CALLED={'0056e4e0':'called by CTCBoastUI\\'s function 0x0056AD40','00783ff0':'called by CTCBoastingCrowdControl\\'s deleting destructor 0x00784180'}\n")
o="        txt=wrap(s1)"; assert code.count(o)==1
code=code.replace(o,"""        if a==hi and hi in NOCTOR: order='Order: of the two bodies over this callee this is the higher; VC7.1 writes a called function before its caller, and ~%s calls ~_Rb_tree (EXTRA_RULES 2026-12-23).'%sh
        if a==lo and hi in NOCTOR: order='Order: of the two bodies over this callee this is the lower, the other is %s; VC7.1 writes a called function before its caller, and the container\\'s destructor calls ~_Rb_tree (EXTRA_RULES 2026-12-23).'%up(hi)
        if not nm(e).startswith('?_M_erase@') and a==lo or not nm(e).startswith('?_M_erase@'): NAMED.append(e)
"""+o)
code=code.replace("rows=[]; T=","NOCTOR=('004ad1d0','00825f20'); NAMED=[]\nrows=[]; T=",1)
o="ty=re.search(r'(?m)^template (std::\\w+<.*)::~(\\w+)\\(\\);',body);"; assert code.count(o)==1,o
code=code.replace(o,"body=body.replace('DestroyOne(','DestroySetOfUInt64('); "+o[:-1]+" or re.search(r'container->(std::set<.*)::~(set)\\(\\);',body);")
exec(code)
K=os.environ['KEEP']+'/TYPED_1/'
D=[l.replace('directly follows the container constructor','is written after it, as its caller; container constructor') if any(x.upper() in l for x in NOCTOR) else l for l in D]
json.dump(dict(rows=rows,T=T[1:],D=D[1:],B=B[1:],M=M[1:]),open(K+'part_dt.json','w')); print(len(rows),'rows; _M_erase named in this kit:',sorted(set(NAMED))); print({a:r for a,r in ref.items() if r.strip()!='[]'})
