#include "ZDNLib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
namespace
{
	void WriteAll ( const char* text )
	{
		DWORD length = 0; if ( text ) while ( text[length] ) length++;
		if ( !length )return;
		HANDLE output = GetStdHandle ( STD_OUTPUT_HANDLE );
		DWORD mode = 0, written = 0;
		if ( output != INVALID_HANDLE_VALUE && GetConsoleMode ( output, &mode ) )
			WriteConsoleA ( output, text, length, &written, 0 );
		else
			WriteFile ( output, text, length, &written, 0 );
	}

	bool ReadLine ( char* buffer, int capacity )
	{
	}
}