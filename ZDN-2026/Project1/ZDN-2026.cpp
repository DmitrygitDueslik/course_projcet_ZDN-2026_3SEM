#include "Header.h"

static void writeTables ( Log::LOG& log, const Parm::PARM& parm, LT::LexTable& lt, IT::IdTable& it )
{
	if ( parm.lex ) Log::WriteLT ( log, lt );
	if ( parm.id ) Log::WriteIT ( log, it );
}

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

	int result = 0;                                    // код возврата: 0 – успех, 1 – ошибка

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

		std::cout << "Лексический анализ выполнен без ошибок" << std::endl;

		// 5. Синтаксический анализ
		LEX::LEX lex;
		lex.lextable = lt;
		lex.idtable = it;

		if ( parm.trace ) {
			MFST::trace = &log.stream;
			MFST_TRACE_START
		}
		MFST::Mfst mfst ( lex, GRB::getGreibach ( ) );
		bool syntaxOk = mfst.start ( );

		if ( syntaxOk ) {
			Log::WriteLine ( log, "Синтаксический анализ выполнен без ошибок", "" );

			// 6. Семантический анализ (при ошибке бросает исключение, его ловит catch ниже)
			try {
				Semantic::Analyze ( lt, it );
			}
			catch ( const Error::ERROR& ) {
				writeTables ( log, parm, lt, it );
				throw;
			}
			writeTables ( log, parm, lt, it );
			std::cout << "Лексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;
			Log::WriteLine ( log, "Семантический анализ выполнен без ошибок", "" );
			std::cout << "Семантический анализ выполнен без ошибок" << std::endl;

			//// 7. Преобразование выражений в польскую запись (после семантики: таблица лексем изменяется)
			if ( parm.rpn ) {
				Log::WriteLine ( log, "Выражения и польская запись:", "" );
				Polish::out = &log.stream;
			}
			int exprCount = PolishAll ( lt, it );
			if ( parm.lex ) {
				Log::WriteLine ( log, "После преобразования в ПОЛИЗ", "" );
				Log::WriteLT ( log, lt );
			}
			std::cout << "Выражений преобразовано в польскую запись: " << exprCount << std::endl;
			const Generator::Result generated = Generator::Generate ( lt, it, parm.out );
			switch ( generated ) {
				case Generator::Result::Success:
					break;
				case Generator::Result::CannotWrite: {
					Error::ERROR err = Error::geterror ( 113 );
					Log::WriteError ( log, err );
					std::cerr << "Ошибка " << err.id << ": " << err.message << std::endl;
					result = 1;
					break;
				}
				default: {
					const char* message = "Генератор MASM не поддерживает эту программу";
					Log::WriteLine ( log, message, "" );
					std::cerr << message << std::endl;
					result = 1;
					break;
				}
			}
		}
		else {
			writeTables ( log, parm, lt, it );
			Log::WriteLine ( log, "Синтаксический анализ: обнаружены ошибки", "" );
			result = 1;
			char diag[MFST_DIAGN_MAXSIZE];
			for ( short k = 0; k < MFST_DIAGN_NUMBER; k++ ) {
				mfst.getDiagnosis ( k, diag );
				if ( diag[0] != 0x00 )
					Log::WriteLine ( log, diag, "" );
			}
		}

		LT::Delete ( lt );
		IT::Delete ( it );

		delete[] in.text;

		Log::Close ( log );
	}
	catch ( Error::ERROR e ) {
		result = 1;
		Log::WriteError ( log, e );
		if ( log.isOpen ) {
			std::cout << "Ошибка " << e.id << ": " << e.message;
			if ( e.inext.line >= 0 )
				std::cout << " (строка " << e.inext.line << ", позиция " << e.inext.col << ")";
			std::cout << std::endl;
		}
		Log::Close ( log );
	}

	if ( argc == 1 ) system ( "pause" );                // пауза только при запуске без параметров

	return result;
}