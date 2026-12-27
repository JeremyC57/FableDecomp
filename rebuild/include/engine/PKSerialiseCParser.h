#ifndef FABLE_ENGINE_PKSERIALISECPARSER_H
#define FABLE_ENGINE_PKSERIALISECPARSER_H
#ifdef FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
// Layout: native00c31970 initialises reader+0/writer+4;00c31990 reverses it.
// The .\PKSerialiseCParser.cpp assertion literal proves the class stem.
// Reader/writer fields, IDataStream and ValidateReader are descriptive: no
// libpk type records occur in the three supplied original PDB name sets.
// IDataStream and the struct key preserve the existing00c31970 caller model.
struct IDataStream;
struct PKSerialiseCParser {
 IDataStream* pReader;
#ifndef FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS
 IDataStream* pWriter;
#else   // Retail opt-in: the two constructors, and the writer by its class.
 class PKSerialiseCWriter* pWriter;
 PKSerialiseCParser(IDataStream* reader);         // 0x00C31970
 PKSerialiseCParser(PKSerialiseCWriter* writer);  // 0x00C31990
#endif
 IDataStream* ValidateReader();
#ifdef FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
 // Retail opt-in: the transfers that the records of a bank call. Each passes its value and the size in bytes to Transfer. Descriptive names; declarations only.
 bool IsReading();                                // 0x00C31960
 bool Transfer(void* data, unsigned long size);   // 0x00C31B30
 bool TransferSize(unsigned long* value);         // 0x00C31B50
 bool TransferLong(long* value);                  // 0x00C31B60
 bool TransferShort(unsigned short* value);       // 0x00C31B70
 bool TransferFloat(float* value);                // 0x00C31B80
 bool TransferString(class CString& text);        // 0x00C31B90
 unsigned char TransferVersion(unsigned long version);   // 0x00C31D40
#endif
};
#endif
#endif
