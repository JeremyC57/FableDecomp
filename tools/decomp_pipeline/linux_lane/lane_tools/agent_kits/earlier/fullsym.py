# fullsym.py <lvw dir> <payload.json>: address<TAB>full graded symbol (V.obj_text with the payload leaf)
import sys,json,glob,io,contextlib
sys.path.insert(0,"tools/decomp_pipeline"); a0=sys.argv; sys.argv=["x"]
import verify_and_land as V
d=json.load(open(a0[2]))
for e in d["result"]["authored"]:
    o=glob.glob(f"{a0[1]}/**/{e['address']}.obj",recursive=True)
    with contextlib.redirect_stderr(io.StringIO()): s=V.obj_text(o[0],e["leaf"])[2] if o else "NOOBJ"
    print(f"{e['address']}\t{s}")
