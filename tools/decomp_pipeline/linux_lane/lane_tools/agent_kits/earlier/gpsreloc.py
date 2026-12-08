# gpsreloc.py <lvw dir> <oracle.tsv> <payload.json> <hextarget>: per row, the relocation symbols its leaf emits where retail holds <target>
import sys,os,re,subprocess,struct,json
lvw,orf,pay,tg=sys.argv[1:5]; tg=int(tg,16)
orc={l.split("\t")[0].lower():bytes.fromhex(l.rstrip("\n").split("\t")[3]) for l in list(open(orf))[1:]}
leaves={e["address"]:e["leaf"] for e in json.load(open(pay))["result"]["authored"]}
objs={}
for dp,dn,fn in os.walk(lvw):
    for f in fn:
        if f.endswith(".obj"): objs.setdefault(f[:-4].lower(),os.path.join(dp,f))
for a,leaf in sorted(leaves.items()):
    o=objs.get(a)
    if not o: print(a,"NOOBJ"); continue
    d=subprocess.run(["objdump","-dr","--no-show-raw-insn",o],capture_output=True,text=True).stdout
    m=re.search(r"<"+re.escape(leaf)+r"[^>]*>:\n(.*?)(?:\n\n|\Z)",d,re.S)
    syms=set()
    if m:
        for r in re.finditer(r"^\s+([0-9a-f]+): (dir32|DISP32)\s+(\S+)",m.group(1),re.M):
            off=int(r.group(1),16); b=orc[a]
            if off+4<=len(b) and struct.unpack("<I",b[off:off+4])[0]==tg: syms.add(r.group(3))
    else:
        # data-section definer (e.g. static init): scan all relocs
        for r in re.finditer(r"(dir32|DISP32)\s+(\S+)",d):
            if "GPreviousSelected" in r.group(2) or r.group(2).startswith("?g_"): syms.add(r.group(2))
        syms.add("(leaf block not found)")
    print(a,";".join(sorted(syms)) or "-")
