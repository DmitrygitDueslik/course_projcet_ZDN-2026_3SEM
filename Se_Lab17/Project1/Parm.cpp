#include "stdafx.h"

namespace Parm
{
	// начинается ли строка s с префикса p
	static bool starts ( const wchar_t* s, const wchar_t* p )
	{
		return wcsncmp ( s, p, wcslen ( p ) ) == 0;
	}
	// разобрать параметр вида -key:имя_файла

	static void takeFile ( const wchar_t* arg, const wchar_t* key, wchar_t* dest, bool& given )
	{
		if ( given )throw ERROR_THROW ( 103 );
		const wchar_t* value = arg + wcslen ( key );
		if ( wcslen ( value ) == 0 )throw ERROR_THROW ( 104 );
		wcscpy_s ( dest, PARM_MAX_SIZE, value );
		given = true;
	}

	// разобрать флаг вида -lex
	static void takeFlag ( bool& flag, bool& given )
	{
		if ( given ) throw ERROR_THROW ( 103 );
		flag = true;
		given = true;
	}

	PARM getparm ( int argc, wchar_t* argv[] )
	{
		PARM parm;
		parm.in[0] = parm.out[0] = parm.log[0] = L'\0';
		parm.lex = parm.id = parm.trace = parm.rpn = false;

		bool gIn = false, gOut = false, gLog = false;
		bool gLex = false, gId = false, gTrace = false, gRpn = false, gAll = false;

		for ( int i = 1; i < argc; i++ ) {
			const wchar_t* arg = argv[i];
			if ( wcslen ( arg ) >= PARM_MAX_SIZE )throw ERROR_THROW ( 101 );
			if ( starts ( arg, PARM_IN ) ) takeFile ( arg, PARM_IN, parm.in, gIn );
			else if ( starts ( arg, PARM_OUT ) ) takeFile ( arg, PARM_OUT, parm.out, gOut );
			else if ( starts ( arg, PARM_LOG ) ) takeFile ( arg, PARM_LOG, parm.log, gLog );
			else if ( wcscmp ( arg, PARM_LEX ) == 0 ) takeFlag ( parm.lex, gLex );
			else if ( wcscmp ( arg, PARM_ID ) == 0 ) takeFlag ( parm.id, gId );
			else if ( wcscmp ( arg, PARM_TRACE ) == 0 ) takeFlag ( parm.trace, gTrace );
			else if ( wcscmp ( arg, PARM_RPN ) == 0 ) takeFlag ( parm.rpn, gRpn );
			else if ( wcscmp ( arg, PARM_ALL ) == 0 ) {
				if ( gAll ) throw ERROR_THROW ( 103 );
				gAll = true;
				parm.lex = parm.id = parm.trace = parm.rpn = true;
			}
			else throw ERROR_THROW ( 102 );
		}
		if ( !gIn )throw ERROR_THROW ( 100 );

		size_t len = wcslen ( parm.in );
		if ( len + wcslen ( PARM_OUT_DEFAULT_EXT ) >= PARM_MAX_SIZE ||
			len + wcslen ( PARM_LOG_DEFAULT_EXT ) >= PARM_MAX_SIZE )
			throw ERROR_THROW ( 101 );

		if ( !gOut ) {
			wcscpy_s ( parm.out, parm.in );
			wcscat_s ( parm.out, PARM_OUT_DEFAULT_EXT );
		}
		if ( !gLog ) {
			wcscpy_s ( parm.log, parm.in );
			wcscat_s ( parm.log, PARM_LOG_DEFAULT_EXT );
		}
		return parm;
	}
}