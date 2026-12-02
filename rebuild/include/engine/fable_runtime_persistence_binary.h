#ifndef FABLE_ENGINE_FABLE_RUNTIME_PERSISTENCE_BINARY_H
#define FABLE_ENGINE_FABLE_RUNTIME_PERSISTENCE_BINARY_H

#ifdef FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template<> inline void CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream& is, long& val)
{
    long tval = is.ReadSLONG();
    val = tval;
}

template<> inline void CPersistTraits<unsigned long>::TransferBinaryIn(CMemoryDataInputStream& is, unsigned long& val)
{
    long tval = is.ReadSLONG();
    val = tval;
}
#endif

#if defined(FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30) || defined(FABLE_RETAIL_ENTITY_SAVE_BINARY_U64_READER)
inline void CPersistTraits<unsigned __int64>::TransferBinaryIn(
    CMemoryDataInputStream& stream, unsigned __int64& value)
{
    value = stream.ReadType<unsigned __int64>();
}
#endif

#ifdef FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

template<> inline void CPersistContext::Transfer<long>(long& value)
{
    CheckCRC("");
    CPersistTraits<long> traits = CPersistTraits<long>();
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}

template<> inline void CPersistContext::Transfer<unsigned long>(unsigned long& value)
{
    CheckCRC("");
    CPersistTraits<unsigned long> traits = CPersistTraits<unsigned long>();
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}

template<> inline void CPersistContext::Transfer<unsigned __int64>(unsigned __int64& value)
{
    CheckCRC("");
    CPersistTraits<unsigned __int64> traits = CPersistTraits<unsigned __int64>();
    switch (Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream, value); break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream, value); break;
    }
}


#endif
#endif
