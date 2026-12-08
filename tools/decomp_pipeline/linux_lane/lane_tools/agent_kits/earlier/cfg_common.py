import os
S=os.environ["S"]; W=S+"/w23/wt_DEF32"
DB="FABLE_RETAIL_DEF_CLASS_BASE"; CS="FABLE_RETAIL_CCHARSTRING"; DT="FABLE_RETAIL_CDEFSTRINGTABLE"; FS="fable_string.h"
_names={}
for _f,_k in (("egor_pdb_names.tsv","Ego_r.pdb"),("fablewin_pdb_names.tsv","FableWin.pdb")):
    for _l in open(f"{W}/ghidra_out/{_f}",errors="replace"):
        _q=_l.rstrip("\n").split("\t")
        if len(_q)>1 and _q[1].startswith("??0"): _names.setdefault(_q[1],set()).add(_k)
def PDB(cq,priv=False):
    sym="??0"+"@".join(reversed(cq.split("::")))+"@@"+("AAE" if priv else "QAE")+"@XZ"
    s=_names.get(sym,set())
    return "Ego_r.pdb + FableWin.pdb" if len(s)==2 else (f"{next(iter(s))} name set only: one PDB" if s else "no PDB name-set entry")
