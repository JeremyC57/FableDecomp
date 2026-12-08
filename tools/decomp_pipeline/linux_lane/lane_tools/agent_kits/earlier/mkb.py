# mkb.py <probe cpp> <out cpp>: annotate a category-B probe source (scope,son,dtor) with DEF50 comment lines
import sys,re
s=open(sys.argv[1]).read().split("\n")
out=[];done_def=False
for i,l in enumerate(s):
    if not done_def and re.match(r"#define FABLE_RETAIL_CACTIONPARAM\w+_INLINE_DTOR",l):
        out.append("// DEF50 (R48-3 category B): the CActionParam inline-dtor opt-ins, so this TU's pick-any ??_GCActionParam* copies expand the")
        out.append("// inline dtor as retail's 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD do. Row code unchanged.")
        done_def=True
    if l=='#pragma optimize("y", off)':
        out.append('// DEF50 (R48-3 category B): optimize("y", off) is scoped to this function (it was file-wide), so the TU\'s pick-any copies')
        out.append('// (the CActionParam ??_G, list<CActionParam*> insert / _M_create_node, ...) build frame-pointer-omitted as retail\'s.')
    if "_SON_TU" in l and l.startswith("#define"):
        l=l.split("//")[0].rstrip()+"   // DEF50: was ..._YOFF_TU (NF364); this TU now keeps y at the command line outside the row function"
    out.append(l)
open(sys.argv[2],"w").write("\n".join(out))
