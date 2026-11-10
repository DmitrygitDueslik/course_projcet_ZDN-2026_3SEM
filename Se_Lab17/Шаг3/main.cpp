#include "stdafx.h"

int wmain ( int argc, wchar_t* argv[] )
{
	setlocale ( LC_ALL, "Russian" );
	system ( "chcp 1251 > nul" );

	Log::LOG log;
	log.isOpen = false;
	Parm::PARM parm;
	parm.in[0] = L'\0';
	parm.out[0] = L'\0';
	parm.log[0] = L'\0';

	try {
		// 1. Обработка параметров
		parm = Parm::getparm ( argc, argv );

		// 2. Создание протокола
		log = Log::getlog ( parm.log );
		Log::WriteLog ( log );
		Log::WriteParm ( log, parm );

		// 3. Ввод исходного кода
		In::IN in = In::getin ( parm.in );
		Log::WriteIn ( log, in );

		// 4. Лексический анализ
		LT::LexTable lt = LT::Create ( LT_MAXSIZE );
		IT::IdTable it = IT::Create ( TI_MAXSIZE );

		Lexer::Scan ( in, lt, it );

		if ( parm.lex )Log::WriteLT ( log, lt );
		if ( parm.id )Log::WriteIT ( log, it );

		std::cout << "Лексический анализ выполнен без ошибок" << std::endl;
		std::cout << "Лексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;

		LT::Delete ( lt );
		IT::Delete ( it );

		delete[] in.text;

		Log::Close ( log );
	}
	catch ( Error::ERROR e ) {
		Log::WriteError ( log, e );
		if ( log.isOpen ) {
			std::cout << "Ошибка " << e.id << ": " << e.message;
			if ( e.inext.line >= 0 )
				std::cout << " (строка " << e.inext.line << ", позиция " << e.inext.col << ")";
			std::cout << std::endl;
		}
		Log::Close ( log );
	}

	system ( "pause" );

	return 0;
}