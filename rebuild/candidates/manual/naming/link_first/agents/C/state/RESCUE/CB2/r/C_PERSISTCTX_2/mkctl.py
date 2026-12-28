# mkctl.py : ctl.txt, one error per line; the text before `@@` finds the function, so that a line that stands in two loaders is changed in the right one
import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PERSISTCTX_2/'; U=open(R+'e/009badd0.cpp',encoding='latin-1').read()
F={}
b=[(m.start(),m[1]) for m in re.finditer(r'(?m)^(?:void )?CPersistContext::(\w+)\(',U)]+[(len(U),'')]
for (i,n),(j,_) in zip(b,b[1:]): F[n]=U[i:j]
N={'009badd0':'Init','009ba9d0':'Init','009bb0d0':'CleanOutLine','009bb110':'TransferVectorLoadText','009bba40':'TransferObjectLoadText','009bbcc0':'TransferSubComponentLoadText','009bc120':'TransferVectorOfSubComponentsLoadText'}
C=r'''009badd0|1|Init(parser, error_handler, use_defaults, pdef_manager|Init(parser, error_handler, true, pdef_manager
009badd0|1|psymbols, pstring_to_clear);\n}|psymbols, 0);\n}
009ba9d0|1|Mode = MODE_LOAD_TEXT|Mode = MODE_SAVE_TEXT
009ba9d0|1|PSymbolMap = psymbols;|
009ba9d0|1|SingleTransfer = false;|SingleTransfer = false; Binary = false;
009ba9d0|1|    Finished = false;\n|
009bb0d0|1|c1 < end|c1 <= end
009bb0d0|1|c1 = start|c1 = start + 1
009bb0d0|1|if (str[c1] != '\\n')|if (str[c1] != ' ')
009bb0d0|1|if (PStringToClean) {|{
009bb110|1|- name_length|- name_length + 1
009bb110|1|!Finished && |
009bb110|1|vec.Resize(index + 1);|vec.Resize(index + 2);
009bb110|1|vec.TransferIn(*this, parser, index);\n                    if (SingleTransfer)|vec.TransferIn(*this, parser, index);\n                    if (!SingleTransfer)
009bb110|1|vec.Resize(0);\n|
009bb110|1|if (array_index == vec.Size())|if (array_index >= vec.Size())
009bb110|1|if (array_index < vec.Size()) {|if (array_index <= vec.Size() + 1) {
009bb110|1|== "clear"|== "Clear"
009bb110|1|"Out of bounds vector access"|"Out of bounds vector access."
009bb110|1|"Unknown command " + t|t
009bb110|1|CStringParser parser(*PParser);|CStringParser\& parser = *PParser;
009bba40|1|comp.TransferIn(*this, parser);|comp.TransferIn(*this, *PParser);
009bba40|1|            Finished = true;|            return;
009bba40|1|== ";"|== ","
009bba40|1|- name_length;|;
009bba40|1|"Unable to find terminating semicolon."|"Unable to find terminating bracket."
009bbcc0|1|found_something = true;|
009bbcc0|1|parser.SetStringPos(sub_text_start);|
009bbcc0|1|!comp.AreDefaultValsApplied(), PDefinitionManager|true, PDefinitionManager
009bbcc0|1|context.SetAsSingleTransfer();|
009bbcc0|1|\&sub_string);|PStringToClean);
009bbcc0|1|        context.CheckUnknownSymbols();\n|
009bbcc0|1|            break;|            continue;
009bbcc0|1|crap_context(crap_parser, parser.GetErrorCallback(), true|crap_context(crap_parser, parser.GetErrorCallback(), false
009bbcc0|1|crap_parser, parser.GetErrorCallback()|crap_parser, ErrorCallback
009bbcc0|1|text_end = parser.GetStringPos();|text_end = parser.GetStringPos() - 1;
009bbcc0|1|!found_something \&\& |
009bc120|1|comp.Resize(array_size);|comp.Resize(array_size + 1);
009bc120|1|if (array_index == comp.Size())|if (false)
009bc120|1| \&\& parser.ReadAsSymbol() == "."|
009bc120|1|!comp.AreDefaultValsApplied(array_index)|comp.AreDefaultValsApplied(array_index)
009bc120|1|comp.Transfer(context, array_index);|comp.Transfer(context, 0);
009bc120|1|                    if (SingleTransfer)\n                        Finished = true;\n|
009bc120|1|comp.SetDefaultValsApplied(array_index, true);|
009bc120|1|parser.GetFilename()|CCharString("")
009bc120|1|t == "resize"|t == "Resize"'''.replace('\\&','&').split('\n')
o=[]; e=lambda s:s.replace('\\','\\\\').replace('|','\\|').replace('\n','\\n')
for l in C:
    a,_,x,y=l.split('|'); x=x.replace('\\\\','\1').replace('\\n','\n').replace('\1','\\'); y=y.replace('\\\\','\1').replace('\\n','\n').replace('\1','\\')
    n='CPersistContext' if a=='009badd0' else N[a]; f=F[n]
    if f.count(x)<1: print('NONE',a,repr(x)); continue
    g=f.replace(x,y,1)
    # smallest text round the place that stands once in the whole unit
    i=U.index(f)+f.index(x); p,q=i,i+len(x)
    while U.count(U[p:q])!=1: p-=1
    o.append('%s | %s | %s'%(a,e(U[p:q]),e(U[p:i]+y+U[i+len(x):q])))
open(R+'ctl.txt','w').write('\n'.join(o)+'\n'); print(len(o))
