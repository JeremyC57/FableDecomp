#pragma optimize("s", on)
// Leaf: ?SetDynamicCast_005f8121@AutoTinyCountedHandle@@QAEXPAU1@@Z
// Name: SetDynamicCast_005f8121 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (SetDynamicCast) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::SetDynamicCast; later evidence replaces it.
//   The body is an instance of CDefPointer<T>::SetDynamicCast (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 005f81be agree_pdb CDefPointer<class CExpressionDef const>.
//   The class token AutoTinyCountedHandle is a pre-existing stand-in, kept because renaming it would move other symbols.
struct AutoTinyCountedObject
{
    void** vtable;
    long references;
};
struct AutoTinyCountedHandle
{
    AutoTinyCountedObject* object;
    void SetDynamicCast_005f8121(AutoTinyCountedHandle* source);
};
void AutoTinyCountedHandle::SetDynamicCast_005f8121(AutoTinyCountedHandle* source)
{
    AutoTinyCountedObject* current = object;
    if (current != source->object)
    {
        if (current != 0)
        {
            if (--current->references == 0)
                ((void (__fastcall*)(AutoTinyCountedObject*))current->vtable[1])(current);
            object = 0;
        }
        AutoTinyCountedObject* incoming = source->object;
        object = incoming;
        if (incoming != 0)
            ++incoming->references;
    }
}