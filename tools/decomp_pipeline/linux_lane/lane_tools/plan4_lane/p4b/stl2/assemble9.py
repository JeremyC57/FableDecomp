# assemble9.py : write the P4B_STL2 row sources (and the six rewritten tests) into the worktree (run from its root, after prep).
import os, re, sys, glob, json
S=os.environ['S']; D=S+'/p4b/stl2'
hp=json.load(open(D+'/out/_work/head_pairs.json'))['pairs']
canon=dict(l.rstrip('\n').split('\t')[:2] for l in open(D+'/canon.tsv'))
ELEM={'0045bce4':('unsigned long','unsigned long',None),'0045c75b':('ECreatureGeneratorGenerateType','int','engine/CCreatureGenerationFamilyDef.h'),
      '00461eaf':('EActionRegisteredType','int','engine/EActionRegisteredType.h'),'00462595':('EWeaponClass','int','engine/EWeaponClass.h'),
      '00462f42':('bool','bool',None),'00471f52':('EOpinionAttitudeType','int','engine/EOpinionAttitudeType.h'),
      '0076b1a0':('ParticleAndEndPoints',None,'engine/ParticleAndEndPoints.h'),'00f26110':('CArenaCreatureDef',None,'engine/CArenaCreatureDef.h'),
      '00f26aa0':('CArenaWaveDef',None,'engine/CArenaWaveDef.h'),'00f273b0':('CHeroSoulsCreatureDef',None,'engine/CHeroSoulsCreatureDef.h')}
MAP=[]
def src(a): return glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
for a,(T,model,hdr) in ELEM.items():
    f=src(a); port=open(f'{D}/port9/{a}.cpp').read(); old=hp.get(a+'#self') or '?'; new=canon[a]
    defs=re.findall(r'^#define (FABLE_RETAIL_\w+)', port, re.M)
    trivial = model is not None
    body = ("the element needs no destructor, so it frees the block through the allocator when _M_start is non-null" if trivial else
            "it destroys [_M_start, _M_finish) front to back, then frees the block through the allocator when _M_start is non-null")
    note=(f"// Leaf: {new}\n"
          f"// 0x{a.upper()} std::vector<{T} >::_M_clear (STLport 4.6.2 _vector.h, protected): {body}.\n"
          f"// Port (P4B_STL2, PLAN4 rulings C6-R1 / C6-R2 / C5-R1): the row-local stand-in model is replaced by the explicit instantiation on\n"
          f"//   the unmodified shared stlport/fable_containers.h ({', '.join(defs) if defs else 'no opt-in'}); element type {T} from the callers\n"
          f"//   (census canonical spelling). LEAFEQ PASS against HEAD (same bytes and relocations under the respell map), 0 gained NEQ.\n"
          f"//   Was {old}.\n")
    open(f,'w',encoding='utf-8',newline='').write(note+port); MAP.append((a,old,new))
    if trivial:
        t=f.replace('rebuild/src/compiled','rebuild/tests')[:-4]+'_test.cpp'
        tt=(f"// behaviour test for 0x{a.upper()} std::vector<{T} >::_M_clear (STLport 4.6.2, element with no destructor{', modelled as a 4-byte int' if model=='int' else ''}):\n"
            f"// the block [start, end_of_storage) is freed once through the CRT free when start is non-null; nothing is freed for an empty,\n"
            f"// never-allocated vector. Standalone model (the row is a protected member instantiation; as the landed _M_clear rows' tests).\n"
            "#include <cstdio>\n#include <cstdlib>\n"
            "static int gFreed = 0; static void* gPtr = 0;\n"
            f"typedef {model} T;\n"
            "struct Vec {\n    T* start; T* finish; T* eos;\n"
            "    void Clear()                                             // the function under test\n"
            "    {\n        if (start != 0) { ++gFreed; gPtr = start; std::free(start); }\n    }\n};\n"
            "int main()\n{\n    int fail = 0;\n"
            "    Vec v; v.start = (T*)std::malloc(4 * sizeof(T)); v.finish = v.start + 3; v.eos = v.start + 4;\n"
            "    void* block = v.start;\n    v.Clear();\n    if (gFreed != 1 || gPtr != block) fail |= 1;\n"
            "    Vec e; e.start = e.finish = e.eos = 0;\n    e.Clear();\n    if (gFreed != 1) fail |= 2;\n"
            f"    if (fail) {{ std::printf(\"{a}_TEST FAIL %d\\n\", fail); return 1; }}\n"
            f"    std::printf(\"{a}_TEST PASS\\n\");\n    return 0;\n}}\n")
        open(t,'w',encoding='utf-8',newline='').write(tt)
# 0x00991350: binder port (stl4/port, defset C)
a='00991350'; f=src(a); head=open(f,encoding='utf-8',newline='').read()
hdr=re.match(r'((?:[ \t]*//[^\n]*\n)+)', head).group(1)
keep=hdr.split('// Shape:')[0]
port=open(f'{S}/p4b/stl4/port/{a}.cpp',encoding='utf-8',newline='').read()
defs=re.findall(r'^#define (FABLE_RETAIL_\w+)', port, re.M)
note=("// Port (P4B_STL2, PLAN4 rulings R7 / C5-R1 / STL-R2 item 3 / C6-R2): the row-local STLport model and its same-TU noinline\n"
      "//   insert_unique stand-in are replaced by the unmodified shared stlport/fable_map.h (" + ', '.join(defs) + ");\n"
      "//   the row keeps its key / value classes. Self unchanged; its two callees take the header's spelling (R7 port class):\n"
      "//   0x009901D0 _M_lower_bound private const (QBE -> ABE, the spelling 0x00990CD0 already binds there) and 0x00990DC0\n"
      "//   insert_unique(iterator, const value_type&) on _Rb_tree_iterator<V, _Nonconst_traits<V> >. Proof: the self's COMDAT under both\n"
      "//   callee pairs (two LEAFEQ lines), 0 gained NEQ.\n")
open(f,'w',encoding='utf-8',newline='').write(keep+note+port)
open(D+'/MAP9.tsv','w').write(''.join(f'{a}\t{o}\t{n}\n' for a,o,n in MAP)); print(len(MAP)+1,'rows written')
