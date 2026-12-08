# objcheck.py: for every graded row object: undefined/external symbols, section names, and the preprocessed ctor-declaration count
import os,re,subprocess,glob,json
S=os.environ["S"]; A=S+"/w23/agentDEF32"; W=S+"/w23/wt_DEF32"
priv={"CAIScratchpadDef"}
bad=0
import sys
for b in sys.argv[1:]:
    for x in json.load(open(f"{A}/batches/{b}/payload.json"))["result"]["authored"]:
        a=x["address"]; q=re.match(r"\?Alloc@([\w@]+?)@@",x["leaf"]).group(1); c=q.split("@")[0]
        o=f"{A}/lvw_{b}/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        t=subprocess.run(["objdump","-t",o],capture_output=True,text=True).stdout
        syms=sorted(set(re.findall(r"\(nx \d+\) .*? (\S+)$",t,re.M)))
        und=sorted(set(m.group(1) for m in re.finditer(r"\(sec  0\)\(fl 0x00\)\(ty  *20\)\(scl   2\) \(nx 0\) 0x0+ (\S+)",t)))
        h=subprocess.run(["objdump","-h",o],capture_output=True,text=True).stdout
        secs=sorted(set(re.findall(r"^\s+\d+ (\S+)",h,re.M)))
        want_ctor=f"??0{q}@@{'AAE' if c in priv else 'QAE'}@XZ"
        ext=[s for s in syms if s.startswith("?")]
        ok_syms=set(ext)=={"??2@YAPAXI@Z",want_ctor,x["leaf"]}
        ok_secs=set(secs)<= {".drectve",".debug$S",".text",".debug$F"}
        import glob as G; src=G.glob(f"{A}/batches/{b}/src/*_Alloc_{a}.cpp")[0]
        pp=subprocess.run(["clang++","-E","-P","-m32","-target","i686-pc-windows-msvc","-fms-extensions","-fms-compatibility","-fms-compatibility-version=13.10","-w","-I",A+"/HEADERS","-I",W+"/rebuild/include","-isystem",S+"/wine/vc71rtm/include",src],capture_output=True,text=True).stdout
        n=len(re.findall(r"(?<![~:\w.])"+c+r"\s*\(\s*\)\s*;",pp))
        flag="OK" if ok_syms and ok_secs and n==1 else "CHECK"
        if flag!="OK": bad+=1
        print(flag,b,a,c,"ctor_decls=%d"%n,"secs="+",".join(secs),"syms="+" ".join(ext))
print("bad",bad)
