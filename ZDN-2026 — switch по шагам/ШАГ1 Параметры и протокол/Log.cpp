#include "stdafx.h"

namespace Log
{
	LOG getlog ( wchar_t* logfile )
	{
		LOG log;

		// Конвертируем wchar_t* в char*
		char filename[1024];
		size_t converted = 0;
		wcstombs_s ( &converted, filename, 1024, logfile, _TRUNCATE );

		log.stream.open ( filename, std::ios::out | std::ios::trunc );
		if ( !log.stream.is_open ( ) ) {
			throw ERROR_THROW ( 112 );
		}
		log.isOpen = true;
		return log;
	}

	void WriteLine ( LOG& log, const char* str, ... )
	{
		if ( log.isOpen ) {
			va_list args;
			va_start ( args, str );
			const char* part = str;
			while ( part != nullptr && part[0] != '\0' ) {
				log.stream << part;
				part = va_arg ( args, const char* );
			}
			va_end ( args );
			log.stream << std::endl;
		}
	}

	void WriteLine ( LOG& log, const wchar_t* str, ... )
	{
		if ( log.isOpen ) {
			va_list args;
			va_start ( args, str );
			char buffer[1024];
			const wchar_t* part = str;
			while ( part != nullptr && part[0] != L'\0' ) {
				size_t converted = 0;
				wcstombs_s ( &converted, buffer, 1024, part, _TRUNCATE );
				log.stream << buffer;
				part = va_arg ( args, const wchar_t* );
			}
			va_end ( args );
			log.stream << std::endl;
		}
	}

	void WriteLog ( LOG& log )
	{
		if ( log.isOpen ) {
			time_t now = time ( 0 );
			struct tm tstruct;
			localtime_s ( &tstruct, &now );
			char buf[80];
			strftime ( buf, sizeof ( buf ), "Протокол от %Y-%m-%d %X", &tstruct );
			log.stream << buf << std::endl;
		}
	}

	void WriteParm ( LOG& log, Parm::PARM& parm )
	{
		if ( !log.isOpen )return;
		char in[PARM_MAX_SIZE], out[PARM_MAX_SIZE], lg[PARM_MAX_SIZE];
		size_t conv = 0;
		wcstombs_s ( &conv, in, PARM_MAX_SIZE, parm.in, _TRUNCATE );
		wcstombs_s ( &conv, out, PARM_MAX_SIZE, parm.out, _TRUNCATE );
		wcstombs_s ( &conv, lg, PARM_MAX_SIZE, parm.log, _TRUNCATE );
		log.stream << "---- Параметры ----" << std::endl;
		log.stream << "-in:    " << in << std::endl;
		log.stream << "-out:   " << out << std::endl;
		log.stream << "-log:   " << lg << std::endl;
		log.stream << "-lex:   " << (parm.lex ? "да" : "нет") << std::endl;
		log.stream << "-id:    " << (parm.id ? "да" : "нет") << std::endl;
		log.stream << "-trace: " << (parm.trace ? "да" : "нет") << std::endl;
		log.stream << "-rpn:   " << (parm.rpn ? "да" : "нет") << std::endl;
	}

	void WriteIn ( LOG& log, In::IN& in )
	{
		if ( log.isOpen ) {
			log.stream << "Входные данные:" << std::endl;
			log.stream << "  Размер: " << in.size << std::endl;
			log.stream << "  Строк: " << in.lines << std::endl;
			log.stream << "  Пропущено: " << in.ignor << std::endl;
		}
	}

	void WriteError ( LOG& log, Error::ERROR& err )
	{
		if ( log.isOpen ) {
			log.stream << "Ошибка " << err.id << ": " << err.message;
			if ( err.inext.line >= 0 ) {
				log.stream << " (строка " << err.inext.line
					<< ", позиция " << err.inext.col << ")";
			}
			log.stream << std::endl;
		}
		else {
			std::cout << "Ошибка " << err.id << ": " << err.message << std::endl;
			if ( err.inext.line >= 0 ) {
				std::cout << "Строка: " << err.inext.line
					<< ", Позиция: " << err.inext.col << std::endl;
			}
		}
	}

	void Close ( LOG& log )
	{
		if ( log.isOpen ) {
			log.stream.close ( );
			log.isOpen = false;
		}
	}
	void WriteLT ( LOG& log, LT::LexTable& lt )
	{
		if ( !log.isOpen ) return;

		log.stream << "Таблица лексем:" << std::endl;

		int i = 0;
		while ( i < lt.size ) {
			int currentLine = lt.table[i].sn;

			if ( currentLine < 10 ) log.stream << "0";
			log.stream << currentLine << " ";

			while ( i < lt.size && lt.table[i].sn == currentLine ) {
				log.stream << lt.table[i].lexema[0];
				i++;
			}

			log.stream << std::endl;
		}
	}

	void WriteIT ( LOG& log, IT::IdTable& it )
	{
		if ( !log.isOpen ) return;
		static const char* types[] = { "-", "digit", "letter", "logic", "text" };
		static const char* kinds[] = { "-", "переменная", "функция", "параметр", "литерал",
									   "массив", "процедура", "не объявлен" };
		log.stream << "---- Таблица идентификаторов ----" << std::endl;
		log.stream << std::left
			<< std::setw ( 5 ) << "№" << std::setw ( 10 ) << "Имя" << std::setw ( 10 ) << "Область"
			<< std::setw ( 13 ) << "Вид" << std::setw ( 8 ) << "Тип" << std::setw ( 8 ) << "Лексема"
			<< "Значение" << std::endl;
		for ( int i = 0; i < it.size; i++ ) {
			IT::Entry& e = it.table[i];
			log.stream << std::setw ( 5 ) << i
				<< std::setw ( 10 ) << (e.idtype == IT::L ? "-" : e.id)
				<< std::setw ( 10 ) << (e.scope[0] ? e.scope : "-")
				<< std::setw ( 13 ) << kinds[e.idtype]
				<< std::setw ( 8 ) << types[e.iddatatype]
				<< std::setw ( 8 ) << e.idxfirstLE;
			switch ( e.idtype ) {
			case IT::L:
			    switch ( e.iddatatype ) {
			    case IT::DIGIT:
			        log.stream << e.value.vint;
			        break;
			    case IT::LOGIC:
			        log.stream << (e.value.vint ? "true" : "false");
			        break;
			    case IT::LETTER:
			        log.stream << "'" << e.value.vstr.str << "'";
			        break;
			    default:
			        log.stream << "\"" << e.value.vstr.str << "\"";
			        break;
			    }
			    break;
			case IT::A:
			    log.stream << "размер " << e.arrsize;
			    break;
			case IT::F:
			case IT::R:
			    log.stream << "параметров " << e.nparams;
			    if ( e.lib ) log.stream << ", библиотека";
			    break;
			default:
			    break;
			}
			log.stream << std::endl;
		}
		log.stream << std::right << "Всего строк: " << it.size << std::endl;
	}
}