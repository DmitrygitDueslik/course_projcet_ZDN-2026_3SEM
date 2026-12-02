#include "stdafx.h"

namespace In
{
	IN getin ( wchar_t* infile )
	{
		IN in;
		in.size = 0;
		in.lines = 0;
		in.ignor = 0;

		int codeTable[] = IN_CODE_TABLE;
		for ( int i = 0; i < 256; i++ ) {
			in.code[i] = codeTable[i];
		}

		std::ifstream file ( infile, std::ios::binary );
		if ( !file.is_open ( ) ) {
			throw ERROR_THROW ( 110 );
		}

		in.text = new unsigned char[IN_MAX_LEN_TEXT];
		memset ( in.text, 0, IN_MAX_LEN_TEXT );

		int line = 1, col = 1;
		bool lastWasEndl = false;
		bool sawAnyChar = false;
		char ch;

		while ( file.get ( ch ) ) {
			unsigned char uch = (unsigned char)ch;
			int code = in.code[uch];
			sawAnyChar = true;

			int disp = code;
			switch ( code ) {
			case IN::F:
			    delete[] in.text;
			    throw ERROR_THROW_IN ( 111, line, col );
			case IN::I:
			    in.ignor++;
			    break;
			case IN::T:
			    disp = uch;
			    [[fallthrough]];
			default:
			    if ( in.size >= IN_MAX_LEN_TEXT - 1 ) {
			        delete[] in.text;
			        throw ERROR_THROW ( 1 );
			    }
			    in.text[in.size++] = (unsigned char)disp;
			    break;
			}

			if ( uch == IN_CODE_ENDL ) {
				in.lines++;
				line++;
				col = 1;
				lastWasEndl = true;
			}
			else {
				if ( code != IN::I )col++;
				lastWasEndl = false;
			}
		}
		if ( sawAnyChar && !lastWasEndl ) {
			in.lines++;
		}

		in.text[in.size] = '\0';
		file.close ( );
		return in;
	}
}