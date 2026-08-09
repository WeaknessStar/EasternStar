#ifdef FUNCTION_EXPORT
#define ESAPI __declspec(dllexport)
#else
#define ESAPI __declspec(dllimport)
#endif

/* 后期必须实现 */
typedef char _es_int8;
typedef short _es_int16;
typedef int _es_int32;
typedef long long _es_int64;
typedef __int128 _es_int128;
typedef void _es_void;
typedef unsigned char UByte;
typedef unsigned short UShort;
typedef unsigned int UInt;
typedef unsigned long long ULong;
typedef unsigned __int128 UInt128;


typedef _es_void Void;
typedef _es_int8 Byte;
typedef _es_int16 Short;
typedef _es_int32 Int;
typedef _es_int64 Long;
typedef _es_int128 Int128;

typedef _es_int8 Bool;
typedef _es_int8 Char;
typedef _es_int16 WChar;

typedef _es_void* VoidPtr;
