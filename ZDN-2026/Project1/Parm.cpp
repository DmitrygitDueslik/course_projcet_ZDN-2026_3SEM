#include "Header.h"

namespace Parm
{
	// начинается ли строка s с префикса p
	static bool starts ( const wchar_t* s, const wchar_t* p )
	{
		return wcsncmp ( s, p, wcslen ( p ) ) == 0;
	}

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

	enum ArgumentKind
	{
		ARG_IN, ARG_OUT, ARG_LOG, ARG_LEX, ARG_ID,
		ARG_TRACE, ARG_RPN, ARG_ALL, ARG_UNKNOWN
	};

	static ArgumentKind argumentKind ( const wchar_t* arg )
	{
		if ( arg[0] != L'-' ) return ARG_UNKNOWN;

		switch ( arg[1] ) {
			case L'i':
				if ( starts ( arg, PARM_IN ) ) return ARG_IN;
				if ( wcscmp ( arg, PARM_ID ) == 0 ) return ARG_ID;
				break;
			case L'l':
				if ( starts ( arg, PARM_LOG ) ) return ARG_LOG;
				if ( wcscmp ( arg, PARM_LEX ) == 0 ) return ARG_LEX;
				break;
			case L'o':
				if ( starts ( arg, PARM_OUT ) ) return ARG_OUT;
				break;
			case L't':
				if ( wcscmp ( arg, PARM_TRACE ) == 0 ) return ARG_TRACE;
				break;
			case L'r':
				if ( wcscmp ( arg, PARM_RPN ) == 0 ) return ARG_RPN;
				break;
			case L'a':
				if ( wcscmp ( arg, PARM_ALL ) == 0 ) return ARG_ALL;
				break;
		}
		return ARG_UNKNOWN;
	}

	static bool sameFile ( const wchar_t* a, const wchar_t* b )
	{
		namespace fs = std::filesystem;
		std::error_code ec;

		if ( fs::equivalent ( a, b, ec ) ) return true;

		auto first = fs::absolute ( a, ec ).lexically_normal ( );
		if ( ec ) throw ERROR_THROW ( 115 );

		auto second = fs::absolute ( b, ec ).lexically_normal ( );
		if ( ec ) throw ERROR_THROW ( 115 );

		return _wcsicmp ( first.c_str ( ), second.c_str ( ) ) == 0;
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
			switch ( argumentKind ( arg ) ) {
				case ARG_IN:    takeFile ( arg, PARM_IN, parm.in, gIn ); break;
				case ARG_OUT:   takeFile ( arg, PARM_OUT, parm.out, gOut ); break;
				case ARG_LOG:   takeFile ( arg, PARM_LOG, parm.log, gLog ); break;
				case ARG_LEX:   takeFlag ( parm.lex, gLex ); break;
				case ARG_ID:    takeFlag ( parm.id, gId ); break;
				case ARG_TRACE: takeFlag ( parm.trace, gTrace ); break;
				case ARG_RPN:   takeFlag ( parm.rpn, gRpn ); break;
				case ARG_ALL:
					if ( gAll ) throw ERROR_THROW ( 103 );
					gAll = true;
					parm.lex = parm.id = parm.trace = parm.rpn = true;
					break;
				default:
					throw ERROR_THROW ( 102 );
			}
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
		if ( sameFile ( parm.in, parm.out ) ||
			sameFile ( parm.in, parm.log ) ||
			sameFile ( parm.out, parm.log ) )
			throw ERROR_THROW ( 114 );

		return parm;
	}
}