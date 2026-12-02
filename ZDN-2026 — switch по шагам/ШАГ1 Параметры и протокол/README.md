# ШАГ1 Параметры и протокол

Записка, разделы 2.2 и 2.3. В Parm.cpp меняется выбор аргумента, в Log.cpp — вывод значений ТИ.

## Файлы шага

[Error.h](Error.h) · [Error.cpp](Error.cpp) · [Parm.h](Parm.h) · [Parm.cpp](Parm.cpp) · [Log.h](Log.h) · [Log.cpp](Log.cpp) · [stdafx.h](stdafx.h) · [stdafx.cpp](stdafx.cpp) · [main.cpp](main.cpp) · [Project1.vcxproj](Project1.vcxproj) · [Project1.vcxproj.filters](Project1.vcxproj.filters) · [ZDN-2026.slnx](ZDN-2026.slnx)

## Как устроен код

### Как аргумент получает свой код

argumentKind получает широкую строку arg. Для параметров с путём проверяется начало строки, включая двоеточие, а для флагов проверяется вся строка. Например, -in:file.txt соответствует ARG_IN, а -idXYZ не соответствует ARG_ID.

```cpp
enum ArgumentKind {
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
```

### Parm.cpp — выбор параметра

Как в Lexer.cpp, сначала получаем значение для case. Для имени файла проверяем префикс вместе с двоеточием, для флага проверяем полное имя. Две команды, начинающиеся на одну букву, остаются разными. Обозначения ARG_* — значения обычного enum в Parm.cpp.

```cpp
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
```

В argumentKind первый символ после дефиса задаёт группу. Для i проверяются -in: и -id, для l — -log: и -lex. Для o, t, r, a остаётся по одному допустимому имени. Проверки длины аргумента, повторов и формирования пути остаются на тех же этапах.

### Log.cpp — значение в строке таблицы идентификаторов

```cpp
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
```

Остальные столбцы таблицы и окончание строки остаются за пределами switch.

## Как проверить шаг

Сравнить протокол до и после на -all, -in: с пустым путём, повторном -in: и неизвестном флаге. В строках ТИ проверить число, логический литерал, символ, строку, массив и библиотечную функцию.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта.

### Error.h

```cpp
#pragma once

#define ERROR_THROW(id) Error::geterror(id)
#define ERROR_THROW_IN(id, l, c) Error::geterrorin(id, l, c)
#define ERROR_ENTRY(id, m) {id, m, {-1, -1}}
#define ERROR_MAXSIZE_MESSAGE 200
#define ERROR_ENTRY_NODEF(id) ERROR_ENTRY(-id, "Неопределенная ошибка")

#define ERROR_ENTRY_NODEF10(id) \
    ERROR_ENTRY_NODEF(id+0), ERROR_ENTRY_NODEF(id+1), ERROR_ENTRY_NODEF(id+2), \
    ERROR_ENTRY_NODEF(id+3), ERROR_ENTRY_NODEF(id+4), ERROR_ENTRY_NODEF(id+5), \
    ERROR_ENTRY_NODEF(id+6), ERROR_ENTRY_NODEF(id+7), ERROR_ENTRY_NODEF(id+8), \
    ERROR_ENTRY_NODEF(id+9)

#define ERROR_ENTRY_NODEF100(id) \
    ERROR_ENTRY_NODEF10(id+0), ERROR_ENTRY_NODEF10(id+10), ERROR_ENTRY_NODEF10(id+20), \
    ERROR_ENTRY_NODEF10(id+30), ERROR_ENTRY_NODEF10(id+40), ERROR_ENTRY_NODEF10(id+50), \
    ERROR_ENTRY_NODEF10(id+60), ERROR_ENTRY_NODEF10(id+70), ERROR_ENTRY_NODEF10(id+80), \
    ERROR_ENTRY_NODEF10(id+90)

#define ERROR_MAX_ENTRY 1000

namespace Error
{
    struct ERROR
    {
        int id;
        char message[ERROR_MAXSIZE_MESSAGE];
        struct in
        {
            short line;
            short col;
        } inext;
    };

    ERROR geterror(int id);
    ERROR geterrorin(int id, int line = -1, int col = -1);
}
```

### Error.cpp

```cpp
#include "stdafx.h"

namespace Error
{
	ERROR errors[ERROR_MAX_ENTRY] =
	{
		// 0–99 системные
		ERROR_ENTRY ( 0, "Недопустимый код ошибки" ),
		ERROR_ENTRY ( 1, "Системный сбой" ),
		ERROR_ENTRY_NODEF ( 2 ), ERROR_ENTRY_NODEF ( 3 ), ERROR_ENTRY_NODEF ( 4 ), ERROR_ENTRY_NODEF ( 5 ),
		ERROR_ENTRY_NODEF ( 6 ), ERROR_ENTRY_NODEF ( 7 ), ERROR_ENTRY_NODEF ( 8 ), ERROR_ENTRY_NODEF ( 9 ),
		ERROR_ENTRY_NODEF10 ( 10 ), ERROR_ENTRY_NODEF10 ( 20 ), ERROR_ENTRY_NODEF10 ( 30 ),
		ERROR_ENTRY_NODEF10 ( 40 ), ERROR_ENTRY_NODEF10 ( 50 ), ERROR_ENTRY_NODEF10 ( 60 ),
		ERROR_ENTRY_NODEF10 ( 70 ), ERROR_ENTRY_NODEF10 ( 80 ), ERROR_ENTRY_NODEF10 ( 90 ),

		// 100–109 параметры
		ERROR_ENTRY ( 100, "Параметр -in должен быть задан" ),
		ERROR_ENTRY ( 101, "Превышена длина параметра" ),
		ERROR_ENTRY ( 102, "Неизвестный параметр" ),
		ERROR_ENTRY ( 103, "Параметр задан повторно" ),
		ERROR_ENTRY ( 104, "Не указано имя файла в параметре" ),
		ERROR_ENTRY_NODEF ( 105 ), ERROR_ENTRY_NODEF ( 106 ), ERROR_ENTRY_NODEF ( 107 ),
		ERROR_ENTRY_NODEF ( 108 ), ERROR_ENTRY_NODEF ( 109 ),

		// 110–119 файлы
		ERROR_ENTRY ( 110, "Ошибка открытия файла -in" ),
		ERROR_ENTRY ( 111, "Недопустимый символ в исходном файле" ),
		ERROR_ENTRY ( 112, "Ошибка создания файла -log" ),
		ERROR_ENTRY ( 113, "Ошибка создания файла -out" ),
		ERROR_ENTRY_NODEF ( 114 ), ERROR_ENTRY_NODEF ( 115 ), ERROR_ENTRY_NODEF ( 116 ),
		ERROR_ENTRY_NODEF ( 117 ), ERROR_ENTRY_NODEF ( 118 ), ERROR_ENTRY_NODEF ( 119 ),

		// 120–199 лексические
		ERROR_ENTRY ( 120, "Переполнение таблицы лексем" ),
		ERROR_ENTRY ( 121, "Переполнение таблицы идентификаторов" ),
		ERROR_ENTRY ( 122, "Нераспознанная цепочка" ),
		ERROR_ENTRY ( 123, "Идентификатор длиннее 8 символов" ),
		ERROR_ENTRY ( 124, "Не закрыт символьный литерал" ),
		ERROR_ENTRY ( 125, "Не закрыт строковый литерал" ),
		ERROR_ENTRY ( 126, "Символьный литерал не из одного символа" ),
		ERROR_ENTRY ( 127, "Строковый литерал длиннее 255 символов" ),
		ERROR_ENTRY ( 128, "Целый литерал больше 2147483647" ),
		ERROR_ENTRY ( 129, "Целый литерал с ведущим нулем" ),
		ERROR_ENTRY_NODEF10 ( 130 ), ERROR_ENTRY_NODEF10 ( 140 ), ERROR_ENTRY_NODEF10 ( 150 ),
		ERROR_ENTRY_NODEF10 ( 160 ), ERROR_ENTRY_NODEF10 ( 170 ), ERROR_ENTRY_NODEF10 ( 180 ),
		ERROR_ENTRY_NODEF10 ( 190 ),

		ERROR_ENTRY_NODEF100 ( 200 ),

		// 300–399 семантические
		ERROR_ENTRY ( 300, "Отсутствует точка входа <origin>" ),
		ERROR_ENTRY ( 301, "Несколько точек входа <origin>" ),
		ERROR_ENTRY ( 302, "Повторное объявление идентификатора" ),
		ERROR_ENTRY ( 303, "Повторное определение подпрограммы" ),
		ERROR_ENTRY ( 304, "Необъявленный идентификатор" ),
		ERROR_ENTRY ( 305, "Вызов неопределенной подпрограммы" ),
		ERROR_ENTRY ( 306, "Несоответствие типов в присваивании" ),
		ERROR_ENTRY ( 307, "Арифметическая операция не над digit" ),
		ERROR_ENTRY ( 308, "Сравнение порядка не над digit" ),
		ERROR_ENTRY ( 309, "Логическая операция не над logic" ),
		ERROR_ENTRY ( 310, "Разные типы операндов equal, noteq" ),
		ERROR_ENTRY ( 311, "Условие не типа logic" ),
		ERROR_ENTRY ( 312, "Тип <give> не совпадает с типом функции" ),
		ERROR_ENTRY ( 313, "Нет <give> в функции" ),
		ERROR_ENTRY ( 314, "Неверное количество аргументов" ),
		ERROR_ENTRY ( 315, "Неверный тип аргумента" ),
		ERROR_ENTRY ( 316, "Больше 5 параметров" ),
		ERROR_ENTRY ( 317, "Деление на ноль" ),
		ERROR_ENTRY ( 318, "Размер массива вне 1–1000" ),
		ERROR_ENTRY ( 319, "Недопустимый тип элементов массива" ),
		ERROR_ENTRY ( 320, "Индексация не массива" ),
		ERROR_ENTRY ( 321, "Индекс не типа digit" ),
		ERROR_ENTRY ( 322, "Индекс вне границ массива" ),
		ERROR_ENTRY ( 323, "Массив используется целиком" ),
		ERROR_ENTRY ( 324, "Недопустимый операнд <ask>" ),
		ERROR_ENTRY ( 325, "<give> вне функции" ),
		ERROR_ENTRY ( 326, "Процедура в выражении" ),
		ERROR_ENTRY ( 327, "<run> применен к функции" ),
		ERROR_ENTRY ( 328, "Счетчик цикла loop не типа digit" ),
		ERROR_ENTRY ( 329, "Границы цикла loop не типа digit" ),
		ERROR_ENTRY ( 330, "Изменение счетчика в теле цикла loop" ),
		ERROR_ENTRY ( 331, "Выражение choose не типа digit или letter" ),
		ERROR_ENTRY ( 332, "Значение when не литерал того же типа" ),
		ERROR_ENTRY ( 333, "Повторяющееся значение when" ),
		ERROR_ENTRY ( 334, "Операции сравнения неассоциативны" ), ERROR_ENTRY_NODEF ( 335 ), ERROR_ENTRY_NODEF ( 336 ),
		ERROR_ENTRY_NODEF ( 337 ), ERROR_ENTRY_NODEF ( 338 ), ERROR_ENTRY_NODEF ( 339 ),
		ERROR_ENTRY_NODEF10 ( 340 ), ERROR_ENTRY_NODEF10 ( 350 ), ERROR_ENTRY_NODEF10 ( 360 ),
		ERROR_ENTRY_NODEF10 ( 370 ), ERROR_ENTRY_NODEF10 ( 380 ), ERROR_ENTRY_NODEF10 ( 390 ),

		ERROR_ENTRY_NODEF100 ( 400 ), ERROR_ENTRY_NODEF100 ( 500 ),

		// 600–699 синтаксические
		ERROR_ENTRY ( 600, "Неверная структура программы" ),
		ERROR_ENTRY ( 601, "Ошибка в заголовке функции" ),
		ERROR_ENTRY ( 602, "Ошибка в заголовке процедуры" ),
		ERROR_ENTRY ( 603, "Ошибка в списке параметров" ),
		ERROR_ENTRY ( 604, "Ошибка в объявлении" ),
		ERROR_ENTRY ( 605, "Ошибка в присваивании" ),
		ERROR_ENTRY ( 606, "Ошибка в выражении" ),
		ERROR_ENTRY ( 607, "Ошибка в вызове подпрограммы" ),
		ERROR_ENTRY ( 608, "Ошибка в цикле <spin>" ),
		ERROR_ENTRY ( 609, "Ошибка в условии <check>" ),
		ERROR_ENTRY ( 610, "Ошибка в инструкции ввода или вывода" ),
		ERROR_ENTRY ( 611, "Ошибка в инструкции <give>" ),
		ERROR_ENTRY ( 612, "Ожидается закрывающая инструкция" ),
		ERROR_ENTRY ( 613, "Ожидается символ >" ),
		ERROR_ENTRY ( 614, "Ошибка в цикле loop" ),
		ERROR_ENTRY ( 615, "Ошибка в операторе выбора choose" ),
		ERROR_ENTRY_NODEF ( 616 ), ERROR_ENTRY_NODEF ( 617 ), ERROR_ENTRY_NODEF ( 618 ),
		ERROR_ENTRY_NODEF ( 619 ),
		ERROR_ENTRY_NODEF10 ( 620 ), ERROR_ENTRY_NODEF10 ( 630 ), ERROR_ENTRY_NODEF10 ( 640 ),
		ERROR_ENTRY_NODEF10 ( 650 ), ERROR_ENTRY_NODEF10 ( 660 ), ERROR_ENTRY_NODEF10 ( 670 ),
		ERROR_ENTRY_NODEF10 ( 680 ), ERROR_ENTRY_NODEF10 ( 690 ),

		ERROR_ENTRY ( 700, "Ошибка преобразования выражения в польскую запись" ),
		ERROR_ENTRY_NODEF10 ( 701 ), ERROR_ENTRY_NODEF10 ( 711 ), ERROR_ENTRY_NODEF10 ( 721 ), ERROR_ENTRY_NODEF10 ( 731 ), ERROR_ENTRY_NODEF10 ( 741 ), ERROR_ENTRY_NODEF10 ( 751 ), ERROR_ENTRY_NODEF10 ( 761 ), ERROR_ENTRY_NODEF10 ( 771 ), ERROR_ENTRY_NODEF10 ( 781 ),
		ERROR_ENTRY_NODEF ( 791 ), ERROR_ENTRY_NODEF ( 792 ), ERROR_ENTRY_NODEF ( 793 ), ERROR_ENTRY_NODEF ( 794 ), ERROR_ENTRY_NODEF ( 795 ), ERROR_ENTRY_NODEF ( 796 ), ERROR_ENTRY_NODEF ( 797 ), ERROR_ENTRY_NODEF ( 798 ), ERROR_ENTRY_NODEF ( 799 ),
		ERROR_ENTRY_NODEF100 ( 800 ), ERROR_ENTRY_NODEF100 ( 900 )
	};

	ERROR geterror ( int id )
	{
		ERROR err;
		if ( id > 0 && id < ERROR_MAX_ENTRY ) {
			err = errors[id];
		}
		else {
			err = errors[0];
		}
		return err;
	}

	ERROR geterrorin ( int id, int line, int col )
	{
		ERROR err = geterror ( id );
		err.inext.line = (short)line;
		err.inext.col = (short)col;
		return err;
	}
}
```

### Parm.h

```cpp
#pragma once

#define PARM_IN		L"-in:"
#define PARM_OUT	L"-out:"
#define PARM_LOG	L"-log:"
#define PARM_LEX	L"-lex"
#define PARM_ID		L"-id"
#define PARM_TRACE	L"-trace"
#define PARM_RPN	L"-rpn"
#define PARM_ALL	L"-all"
#define PARM_MAX_SIZE 300
#define PARM_OUT_DEFAULT_EXT L".asm"
#define PARM_LOG_DEFAULT_EXT L".log"

namespace Parm
{
	struct PARM
	{
		wchar_t in[PARM_MAX_SIZE];
		wchar_t out[PARM_MAX_SIZE];
		wchar_t log[PARM_MAX_SIZE];
		bool lex;
		bool id;
		bool trace;
		bool rpn;
	};

	PARM getparm ( int argc, wchar_t* argv[] );
}
```

### Parm.cpp

```cpp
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

	enum ArgumentKind {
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
		return parm;
	}
}
```

### Log.h

```cpp
#pragma once
#include "stdafx.h"



namespace Log
{
    struct LOG
    {
        std::ofstream stream;
        bool isOpen=false;
    };

    LOG getlog(wchar_t* logfile);
    void WriteLine(LOG& log, const char* str, ...);
    void WriteLine(LOG& log, const wchar_t* str, ...);
    void WriteLT(LOG& log, LT::LexTable& lt);
    void WriteIT(LOG& log, IT::IdTable& it);
    void WriteLog(LOG& log);
    void WriteParm(LOG& log, Parm::PARM& parm);
    void WriteIn(LOG& log, In::IN& in);
    void WriteError(LOG& log, Error::ERROR& err);
    void Close(LOG& log);
}
```

### Log.cpp

```cpp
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
```

### stdafx.h

```cpp
#pragma once

#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <ctime>
#include <cstdarg>
#include <cwchar>
#include <stdlib.h>
#include <locale>
#include <cstddef>

#include "Error.h"
#include "Parm.h"
#include "LT.h"
#include "IT.h"
#include "In.h"
#include "Log.h"
#include "Lexer.h"
#include "FST.h"
#include "GRB.h"
#include "Lex.h"
#include "Mfst.h"
#include "Semantic.h"
#include "PolishNotation.h"
```

### stdafx.cpp

```cpp
#include "stdafx.h"
```

### main.cpp

```cpp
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

		if ( parm.lex )Log::WriteLT ( log, lt );
		if ( parm.id )Log::WriteIT ( log, it );

		std::cout << "Лексический анализ выполнен без ошибок" << std::endl;
		std::cout << "Лексем: " << lt.size << ", идентификаторов: " << it.size << std::endl;

		// 5. Синтаксический анализ
		LEX::LEX lex;
		lex.lextable = lt;
		lex.idtable = it;

		if ( parm.trace ) {
			MFST::trace = &log.stream;                 // трассировка – в протокол
			MFST_TRACE_START
		}
		MFST::Mfst mfst ( lex, GRB::getGreibach ( ) );
		bool syntaxOk = mfst.start ( );

		if ( syntaxOk ) {
			Log::WriteLine ( log, "Синтаксический анализ выполнен без ошибок", "" );

			// 6. Семантический анализ (при ошибке бросает исключение, его ловит catch ниже)
			Semantic::Analyze ( lt, it );
			Log::WriteLine ( log, "Семантический анализ выполнен без ошибок", "" );
			std::cout << "Семантический анализ выполнен без ошибок" << std::endl;

			// 7. Преобразование выражений в польскую запись (после семантики: таблица лексем изменяется)
			if ( parm.rpn ) {
				Log::WriteLine ( log, "Выражения и польская запись:", "" );
				Polish::out = &log.stream;
			}
			int exprCount = PolishAll ( lt, it );
			std::cout << "Выражений преобразовано в польскую запись: " << exprCount << std::endl;
		}
		else {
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
```

### Project1.vcxproj

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|Win32">
      <Configuration>Debug</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|Win32">
      <Configuration>Release</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|x64">
      <Configuration>Release</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
  </ItemGroup>
  <PropertyGroup Label="Globals">
    <VCProjectVersion>18.0</VCProjectVersion>
    <Keyword>Win32Proj</Keyword>
    <ProjectGuid>{9d568f95-e980-46be-8854-0147bcea198e}</ProjectGuid>
    <RootNamespace>Project1</RootNamespace>
    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
    <ProjectName>ZDN-2026</ProjectName>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  <ImportGroup Label="ExtensionSettings">
  </ImportGroup>
  <ImportGroup Label="Shared">
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <PropertyGroup Label="UserMacros" />
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
    <ClCompile>
      <AdditionalOptions>/execution-charset:.1251 %(AdditionalOptions)</AdditionalOptions>
      <WarningLevel>Level3</WarningLevel>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>WIN32;_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
    <ClCompile>
      <AdditionalOptions>/execution-charset:.1251 %(AdditionalOptions)</AdditionalOptions>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>WIN32;NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <ClCompile>
      <AdditionalOptions>/execution-charset:.1251 %(AdditionalOptions)</AdditionalOptions>
      <WarningLevel>Level3</WarningLevel>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <ClCompile>
      <AdditionalOptions>/execution-charset:.1251 %(AdditionalOptions)</AdditionalOptions>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemGroup>
    <ClCompile Include="Error.cpp" />
    <ClCompile Include="FST.cpp" />
    <ClCompile Include="Semantic.cpp" />
    <ClCompile Include="ZDNLib.cpp" />
    <ClCompile Include="GRB.cpp" />
    <ClCompile Include="In.cpp" />
    <ClCompile Include="IT.cpp" />
    <ClCompile Include="Lexer.cpp" />
    <ClCompile Include="Log.cpp" />
    <ClCompile Include="LT.cpp" />
    <ClCompile Include="Mfst.cpp" />
    <ClCompile Include="Parm.cpp" />
    <ClCompile Include="main.cpp" />
    <ClCompile Include="PolishNotation.cpp" />
    <ClCompile Include="stdafx.cpp" />
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="Error.h" />
    <ClInclude Include="FST.h" />
    <ClInclude Include="ZDNLib.h" />
    <ClInclude Include="Graphs.h" />
    <ClInclude Include="GRB.h" />
    <ClInclude Include="In.h" />
    <ClInclude Include="IT.h" />
    <ClInclude Include="Lex.h" />
    <ClInclude Include="Lexer.h" />
    <ClInclude Include="Log.h" />
    <ClInclude Include="LT.h" />
    <ClInclude Include="Mfst.h" />
    <ClInclude Include="Parm.h" />
    <ClInclude Include="PolishNotation.h" />
    <ClInclude Include="Semantic.h" />
    <ClInclude Include="stdafx.h" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets">
  </ImportGroup>
</Project>
```

### Project1.vcxproj.filters

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup>
    <Filter Include="Исходные файлы">
      <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>
      <Extensions>cpp;c;cc;cxx;c++;cppm;ixx;def;odl;idl;hpj;bat;asm;asmx</Extensions>
    </Filter>
    <Filter Include="Файлы заголовков">
      <UniqueIdentifier>{93995380-89BD-4b04-88EB-625FBE52EBFB}</UniqueIdentifier>
      <Extensions>h;hh;hpp;hxx;h++;hm;inl;inc;ipp;xsd</Extensions>
    </Filter>
    <Filter Include="Файлы ресурсов">
      <UniqueIdentifier>{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}</UniqueIdentifier>
      <Extensions>rc;ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe;resx;tiff;tif;png;wav;mfcribbon-ms</Extensions>
    </Filter>
  </ItemGroup>
  <ItemGroup>
    <ClCompile Include="Error.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Parm.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="In.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Log.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="main.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="IT.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="LT.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Lexer.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="stdafx.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="FST.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="GRB.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Mfst.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="PolishNotation.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="ZDNLib.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Semantic.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="Error.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Parm.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="In.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Log.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="LT.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="IT.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="stdafx.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Lexer.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="FST.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Graphs.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Mfst.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Lex.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="GRB.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="PolishNotation.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Semantic.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="ZDNLib.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
  </ItemGroup>
</Project>
```

### ZDN-2026.slnx

```xml
<Solution>
  <Configurations>
    <Platform Name="x64" />
    <Platform Name="x86" />
  </Configurations>
  <Project Path="Project1/Project1.vcxproj" Id="9d568f95-e980-46be-8854-0147bcea198e" />
</Solution>
```
