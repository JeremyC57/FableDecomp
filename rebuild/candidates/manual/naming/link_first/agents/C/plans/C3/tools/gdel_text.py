"""gdel_text.py: the text of a deleting-destructor row. thin(): the landed constructor row makes the class table, so its file is included (Option S);
make(): the row builds one object itself over the shared header."""
import re
def head(row,cls,g,table,size,why,was):
    q='::'.join(reversed(cls.rstrip('@').split('@')))
    return ("// %s::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: calls the base destructor, then operator delete when bit 0 of flags is set; returns this\n"
            "// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall `ret 4`; slot 0 of the class table 0x%s (RTTI).\n"
            "// Naming (kit <KIT>): %s; was %s.\n")%(q,g,row.upper(),size,table.upper(),why,was)
def thin(row,cls,g,table,size,why,was,ctor_src,ctor,defs=''):
    return head(row,cls,g,table,size,why,was)+defs+('// TU: VC7.1 emits it beside the class table, in a file whose code stores that table: the constructor row 0x%s, included below (Option S).\n'
            '#include "../src/compiled/%s"\n')%(ctor.upper(),ctor_src)
def make(row,cls,g,table,size,why,was,defs,incl,expr):
    return head(row,cls,g,table,size,why,was)+defs+incl+("\nnamespace {\n// Fidelity: scaffolding, not retail: building one makes VC7.1 emit the class table and with it the deleting destructor. Never called.\n"
            "void* MakeOne()\n{\n    return %s;\n}\n}\n")%expr
