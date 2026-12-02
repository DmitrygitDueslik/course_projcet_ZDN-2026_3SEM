# ШАГ4 Синтаксис

Записка, раздел 4. Здесь остаётся развилка по результату перехода магазинного автомата.

## Файлы шага

[Lex.h](Lex.h) · [GRB.h](GRB.h) · [GRB.cpp](GRB.cpp) · [Mfst.h](Mfst.h) · [Mfst.cpp](Mfst.cpp)

## Как устроен код

Mfst::start уже использует switch (rc_step). В Mfst::step условия отвечают на разные вопросы: пуста ли структура, является ли верхушка нетерминалом и совпадает ли она с текущей лексемой. Сохранение этих условий ближе к шаблону лабораторной 18. Действующий switch можно показать в README фрагментом Mfst::start.

```cpp
		switch ( rc_step ) {
			case LENTA_END:      MFST_TRACE4 ( "------>LENTA_END" )
				std::cout << "-------------------------------------------------------------------------------------" << std::endl;
				std::cout << std::setw ( 4 ) << std::left << 0 << ": всего строк " << lines << ", синтаксический анализ выполнен без ошибок" << std::endl;
				rc = true;
				break;
			case NS_NORULE:      MFST_TRACE4 ( "------>NS_NORULE" )
				std::cout << "-------------------------------------------------------------------------------------" << std::endl;
				std::cout << getDiagnosis ( 0, buf ) << std::endl;
				std::cout << getDiagnosis ( 1, buf ) << std::endl;
				std::cout << getDiagnosis ( 2, buf ) << std::endl;
				break;
			case NS_NORULECHAIN: MFST_TRACE4 ( "------>NS_NORULECHAIN" ) break;
			case NS_ERROR:       MFST_TRACE4 ( "------>NS_ERROR" ) break;
			case SURPRISE:       MFST_TRACE4 ( "------>SURPRISE" ) break;
			default: break;
		};
		return rc;
	};

	// ---------------- вспомогательные функции для печати ----------------

	char* Mfst::getCSt ( char* buf )                       // содержимое стека, вершина - первая
	{
		MFSTSTSTACK tmp = st;
		short k = 0;
		while ( !tmp.empty ( ) ) {
			buf[k++] = GRB::Rule::Chain::alphabet_to_char ( tmp.top ( ) );
			tmp.pop ( );
		}
```

## Как проверить шаг

При общей проверке сравнить успешный разбор и диагностику файла с пропущенным >. Для трассировки использовать -trace.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта. В этом шаге показан текущий синтаксический анализатор.

### Lex.h

```cpp
#pragma once
#include "LT.h"
#include "IT.h"

namespace LEX
{
	struct LEX                      // результат работы лексического анализатора
	{
		LT::LexTable lextable;      // таблица лексем
		IT::IdTable  idtable;       // таблица идентификаторов
	};
};
```

### GRB.h

```cpp
#pragma once
#include "Error.h"
typedef short GRBALPHABET;      // символы алфавита грамматики: терминалы > 0, нетерминалы < 0

namespace GRB
{
	struct Rule                 // правило в грамматике Грейбах
	{
		GRBALPHABET nn;         // нетерминал (левый символ правила) < 0
		int iderror;            // идентификатор диагностического сообщения
		short size;             // количество цепочек - правых частей правила

		struct Chain            // цепочка (правая часть правила)
		{
			short size;             // длина цепочки
			GRBALPHABET* nt;        // цепочка терминалов (>0) и нетерминалов (<0)
			Chain ( ) { size = 0; nt = 0; };
			Chain (
				short psize,        // количество символов в цепочке
				GRBALPHABET s, ...  // символы (терминал или нетерминал)
			);
			char* getCChain ( char* b );   // получить правую сторону правила
			static GRBALPHABET T ( char t ) { return GRBALPHABET ( t ); };     // терминал
			static GRBALPHABET N ( char n ) { return -GRBALPHABET ( n ); };    // нетерминал
			static bool isT ( GRBALPHABET s ) { return s > 0; };            // терминал?
			static bool isN ( GRBALPHABET s ) { return !isT ( s ); };          // нетерминал?
			static char alphabet_to_char ( GRBALPHABET s ) { return isT ( s ) ? char ( s ) : char ( -s ); };  // GRBALPHABET->char
		}*chains;              // массив цепочек - правых частей правила

		Rule ( ) { nn = 0x00; iderror = 0; size = 0; chains = 0; }
		Rule (
			GRBALPHABET pnn,        // нетерминал (< 0)
			int iderror,            // идентификатор диагностического сообщения (Error)
			short psize,            // количество цепочек - правых частей правила
			Chain c, ...            // множество цепочек - правых частей правила
		);
		char* getCRule (             // получить правило в виде N->цепочка (для распечатки)
			char* b,                // буфер
			short nchain            // номер цепочки (правой части) в правиле
		);
		short getNextChain (         // получить следующую за j подходящую цепочку, вернуть ее номер или -1
			GRBALPHABET t,          // первый символ цепочки
			Rule::Chain& pchain,    // возвращаемая цепочка
			short j                 // номер цепочки
		);
	};

	struct Greibach             // грамматика Грейбах
	{
		short size;             // количество правил
		GRBALPHABET startN;     // стартовый символ
		GRBALPHABET stbottomT;  // дно стека
		Rule* rules;            // множество правил
		Greibach ( ) { size = 0; startN = 0; stbottomT = 0; rules = 0; };
		Greibach (
			GRBALPHABET pstartN,    // стартовый символ
			GRBALPHABET pstbottomT, // дно стека
			short psize,            // количество правил
			Rule r, ...             // правила
		);
		short getRule (              // получить правило, возвращается номер правила или -1
			GRBALPHABET pnn,        // левый символ правила
			Rule& prule             // возвращаемое правило грамматики
		);
		Rule getRule ( short n );      // получить правило по номеру
	};

	Greibach getGreibach ( );         // получить грамматику
};
```

### GRB.cpp

```cpp
#include "stdafx.h"
#include "GRB.h"
#define GRB_ERROR_SERIES 600

namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)

	Greibach greibach ( NS ( 'S' ), TS ( '$' ),
		19,

		// S – программа: блоки <unit>, <act>, <origin>
		Rule ( NS ( 'S' ), GRB_ERROR_SERIES + 0,   // 600 Неверная структура программы
			6,   // S -> <fHS | <aPS | <mONMS | <fH | <aP | <mONM
			Rule::Chain ( 4, TS ( '<' ), TS ( 'f' ), NS ( 'H' ), NS ( 'S' ) ),
			Rule::Chain ( 4, TS ( '<' ), TS ( 'a' ), NS ( 'P' ), NS ( 'S' ) ),
			Rule::Chain ( 6, TS ( '<' ), TS ( 'm' ), NS ( 'O' ), NS ( 'N' ), TS ( 'M' ), NS ( 'S' ) ),
			Rule::Chain ( 3, TS ( '<' ), TS ( 'f' ), NS ( 'H' ) ),
			Rule::Chain ( 3, TS ( '<' ), TS ( 'a' ), NS ( 'P' ) ),
			Rule::Chain ( 5, TS ( '<' ), TS ( 'm' ), NS ( 'O' ), NS ( 'N' ), TS ( 'M' ) )
		),

		// H – функция после <unit: тип имя [: параметры] > тело </unit>
		Rule ( NS ( 'H' ), GRB_ERROR_SERIES + 1,   // 601 Ошибка в заголовке функции
			2,   // H -> ti:FONU | tiONU
			Rule::Chain ( 7, TS ( 't' ), TS ( 'i' ), TS ( ':' ), NS ( 'F' ), NS ( 'O' ), NS ( 'N' ), TS ( 'U' ) ),
			Rule::Chain ( 5, TS ( 't' ), TS ( 'i' ), NS ( 'O' ), NS ( 'N' ), TS ( 'U' ) )
		),

		// P – процедура после <act: имя [: параметры] > тело </act>
		Rule ( NS ( 'P' ), GRB_ERROR_SERIES + 2,   // 602 Ошибка в заголовке процедуры
			2,   // P -> i:FONA | iONA
			Rule::Chain ( 6, TS ( 'i' ), TS ( ':' ), NS ( 'F' ), NS ( 'O' ), NS ( 'N' ), TS ( 'A' ) ),
			Rule::Chain ( 4, TS ( 'i' ), NS ( 'O' ), NS ( 'N' ), TS ( 'A' ) )
		),

		// F – параметры: тип имя, ...
		Rule ( NS ( 'F' ), GRB_ERROR_SERIES + 3,   // 603 Ошибка в списке параметров
			2,   // F -> ti,F | ti
			Rule::Chain ( 4, TS ( 't' ), TS ( 'i' ), TS ( ',' ), NS ( 'F' ) ),
			Rule::Chain ( 2, TS ( 't' ), TS ( 'i' ) )
		),

		// N – последовательность инструкций
		Rule ( NS ( 'N' ), GRB_ERROR_SERIES + 12,   // 612 Ожидается закрывающая инструкция
			2,   // N -> <IN | <I
			Rule::Chain ( 3, TS ( '<' ), NS ( 'I' ), NS ( 'N' ) ),
			Rule::Chain ( 2, TS ( '<' ), NS ( 'I' ) )
		),

		// I – инструкция после <
		Rule ( NS ( 'I' ), GRB_ERROR_SERIES + 0,   // 600 Неверная структура программы
			11,   // I -> sB | dD | xX | wEC | kEG | qL | zEOVZ | gR | pEO | eEO | rET
			Rule::Chain ( 2, TS ( 's' ), NS ( 'B' ) ),
			Rule::Chain ( 2, TS ( 'd' ), NS ( 'D' ) ),
			Rule::Chain ( 2, TS ( 'x' ), NS ( 'X' ) ),
			Rule::Chain ( 3, TS ( 'w' ), NS ( 'E' ), NS ( 'C' ) ),
			Rule::Chain ( 3, TS ( 'k' ), NS ( 'E' ), NS ( 'G' ) ),
			Rule::Chain ( 2, TS ( 'q' ), NS ( 'L' ) ),
			Rule::Chain ( 5, TS ( 'z' ), NS ( 'E' ), NS ( 'O' ), NS ( 'V' ), TS ( 'Z' ) ),
			Rule::Chain ( 2, TS ( 'g' ), NS ( 'R' ) ),
			Rule::Chain ( 3, TS ( 'p' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 3, TS ( 'e' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 3, TS ( 'r' ), NS ( 'E' ), NS ( 'T' ) )
		),

		// B – после set: имя = выражение >
		Rule ( NS ( 'B' ), GRB_ERROR_SERIES + 5,   // 605 Ошибка в присваивании
			2,   // B -> i=EO | i[E]=EO
			Rule::Chain ( 4, TS ( 'i' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 7, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) )
		),

		// D – после var: тип имя [= выражение | [литерал]] >
		Rule ( NS ( 'D' ), GRB_ERROR_SERIES + 4,   // 604 Ошибка в объявлении
			3,   // D -> tiO | ti=EO | ti[l]O
			Rule::Chain ( 3, TS ( 't' ), TS ( 'i' ), NS ( 'O' ) ),
			Rule::Chain ( 5, TS ( 't' ), TS ( 'i' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 6, TS ( 't' ), TS ( 'i' ), TS ( '[' ), TS ( 'l' ), TS ( ']' ), NS ( 'O' ) )
		),

		// X – после run: имя(аргументы) >
		Rule ( NS ( 'X' ), GRB_ERROR_SERIES + 7,   // 607 Ошибка в вызове подпрограммы
			2,   // X -> i(EYO | i()O
			Rule::Chain ( 5, TS ( 'i' ), TS ( '(' ), NS ( 'E' ), NS ( 'Y' ), NS ( 'O' ) ),
			Rule::Chain ( 4, TS ( 'i' ), TS ( '(' ), TS ( ')' ), NS ( 'O' ) )
		),

		// Y – продолжение списка аргументов
		Rule ( NS ( 'Y' ), GRB_ERROR_SERIES + 7,   // 607 Ошибка в вызове подпрограммы
			2,   // Y -> ) | ,EY
			Rule::Chain ( 1, TS ( ')' ) ),
			Rule::Chain ( 3, TS ( ',' ), NS ( 'E' ), NS ( 'Y' ) )
		),

		// C – после условия spin: > тело </spin>
		Rule ( NS ( 'C' ), GRB_ERROR_SERIES + 8,   // 608 Ошибка в цикле <spin>
			1,   // C -> >NW
			Rule::Chain ( 3, TS ( '>' ), NS ( 'N' ), TS ( 'W' ) )
		),

		// G – после условия check: > тело [<other> тело] </check>
		Rule ( NS ( 'G' ), GRB_ERROR_SERIES + 9,   // 609 Ошибка в условии <check>
			2,   // G -> >N<oONK | >NK
			Rule::Chain ( 7, TS ( '>' ), NS ( 'N' ), TS ( '<' ), TS ( 'o' ), NS ( 'O' ), NS ( 'N' ), TS ( 'K' ) ),
			Rule::Chain ( 3, TS ( '>' ), NS ( 'N' ), TS ( 'K' ) )
		),

		// R – после ask: имя > | имя[выражение] >
		Rule ( NS ( 'R' ), GRB_ERROR_SERIES + 10,   // 610 Ошибка в инструкции ввода или вывода
			2,   // R -> iO | i[E]O
			Rule::Chain ( 2, TS ( 'i' ), NS ( 'O' ) ),
			Rule::Chain ( 5, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), NS ( 'O' ) )
		),

		// T – после выражения give: >
		Rule ( NS ( 'T' ), GRB_ERROR_SERIES + 11,   // 611 Ошибка в инструкции <give>
			1,   // T -> >
			Rule::Chain ( 1, TS ( '>' ) )
		),

		// L – после loop: счетчик from выражение to выражение > тело </loop>
		Rule ( NS ( 'L' ), GRB_ERROR_SERIES + 14,   // 614 Ошибка в цикле loop
			1,   // L -> ihEjEONQ
			Rule::Chain ( 8, TS ( 'i' ), TS ( 'h' ), NS ( 'E' ), TS ( 'j' ), NS ( 'E' ), NS ( 'O' ), NS ( 'N' ), TS ( 'Q' ) )
		),

		// V – ветви <when литерал> ... [<other> ...]
		Rule ( NS ( 'V' ), GRB_ERROR_SERIES + 15,   // 615 Ошибка в операторе выбора choose
			3,   // V -> <vlONV | <vlON<oON | <vlON
			Rule::Chain ( 6, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ), NS ( 'V' ) ),
			Rule::Chain ( 9, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ), TS ( '<' ), TS ( 'o' ), NS ( 'O' ), NS ( 'N' ) ),
			Rule::Chain ( 5, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ) )
		),

		// E – выражение
		Rule ( NS ( 'E' ), GRB_ERROR_SERIES + 6,   // 606 Ошибка в выражении
			11,   // E -> i | l | (E) | nE | i(EY | i[E] | iJ | lJ | (E)J | i(EYJ | i[E]J
			Rule::Chain ( 1, TS ( 'i' ) ),
			Rule::Chain ( 1, TS ( 'l' ) ),
			Rule::Chain ( 3, TS ( '(' ), NS ( 'E' ), TS ( ')' ) ),
			Rule::Chain ( 2, TS ( 'n' ), NS ( 'E' ) ),
			Rule::Chain ( 4, TS ( 'i' ), TS ( '(' ), NS ( 'E' ), NS ( 'Y' ) ),
			Rule::Chain ( 4, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ) ),
			Rule::Chain ( 2, TS ( 'i' ), NS ( 'J' ) ),
			Rule::Chain ( 2, TS ( 'l' ), NS ( 'J' ) ),
			Rule::Chain ( 4, TS ( '(' ), NS ( 'E' ), TS ( ')' ), NS ( 'J' ) ),
			Rule::Chain ( 5, TS ( 'i' ), TS ( '(' ), NS ( 'E' ), NS ( 'Y' ), NS ( 'J' ) ),
			Rule::Chain ( 5, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), NS ( 'J' ) )
		),

		// J – знак операции и правый операнд
		Rule ( NS ( 'J' ), GRB_ERROR_SERIES + 6,   // 606 Ошибка в выражении
			7,   // J -> +E | -E | *E | /E | %E | cE | bE
			Rule::Chain ( 2, TS ( '+' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '-' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '*' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '/' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '%' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( 'c' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( 'b' ), NS ( 'E' ) )
		),

		// O – конец инструкции или заголовка
		Rule ( NS ( 'O' ), GRB_ERROR_SERIES + 13,   // 613 Ожидается символ >
			1,   // O -> >
			Rule::Chain ( 1, TS ( '>' ) )
		)
	);
	// ---------------- Rule::Chain ----------------

	Rule::Chain::Chain ( short psize, GRBALPHABET s, ... )
	{
		nt = new GRBALPHABET[size = psize];
		nt[0] = s;
		va_list args;
		va_start ( args, s );
		for ( short i = 1; i < psize; i++ )
			nt[i] = (GRBALPHABET)va_arg ( args, int );   // short в "..." передаётся как int
		va_end ( args );
	}

	char* Rule::Chain::getCChain ( char* b )
	{
		for ( int i = 0; i < size; i++ )
			b[i] = alphabet_to_char ( nt[i] );
		b[size] = 0x00;
		return b;
	}

	// ---------------- Rule ----------------

	Rule::Rule ( GRBALPHABET pnn, int piderror, short psize, Chain c, ... )
	{
		nn = pnn;
		iderror = piderror;
		chains = new Chain[size = psize];
		chains[0] = c;
		va_list args;
		va_start ( args, c );
		for ( short i = 1; i < psize; i++ )
			chains[i] = va_arg ( args, Chain );
		va_end ( args );
	}

	char* Rule::getCRule ( char* b, short nchain )
	{
		char bchain[200];
		int k = 0;
		b[k++] = Chain::alphabet_to_char ( nn );
		b[k++] = '-';
		b[k++] = '>';
		if ( nchain >= 0 && nchain < size ) {
			chains[nchain].getCChain ( bchain );
			for ( int i = 0; bchain[i] != 0x00; i++ )
				b[k++] = bchain[i];
		}
		b[k] = 0x00;
		return b;
	}

	short Rule::getNextChain ( GRBALPHABET t, Rule::Chain& pchain, short j )
	{
		short rc = -1;
		while ( j < size && chains[j].nt[0] != t )
			++j;
		rc = (j < size ? j : -1);
		if ( rc >= 0 )
			pchain = chains[rc];
		return rc;
	}

	// ---------------- Greibach ----------------

	Greibach::Greibach ( GRBALPHABET pstartN, GRBALPHABET pstbottomT, short psize, Rule r, ... )
	{
		startN = pstartN;
		stbottomT = pstbottomT;
		rules = new Rule[size = psize];
		rules[0] = r;
		va_list args;
		va_start ( args, r );
		for ( short i = 1; i < psize; i++ )
			rules[i] = va_arg ( args, Rule );
		va_end ( args );
	}

	short Greibach::getRule ( GRBALPHABET pnn, Rule& prule )
	{
		short rc = -1;
		short k = 0;
		while ( k < size && rules[k].nn != pnn )
			k++;
		if ( k < size ) {
			prule = rules[rc = k];
		}
		return rc;
	}

	Rule Greibach::getRule ( short n )
	{
		Rule rc;
		if ( n >= 0 && n < size )
			rc = rules[n];
		return rc;
	}

	Greibach getGreibach ( )
	{
		return greibach;
	}
};
```

### Mfst.h

```cpp
#pragma once
#include <stack>
#include <iostream>
#include <iomanip>
#include "GRB.h"
#include "LEX.h"

#define MFST_DIAGN_MAXSIZE 2*ERROR_MAXSIZE_MESSAGE   // размер строки диагностики
#define MFST_DIAGN_NUMBER  3                         // количество сохраняемых диагностик

typedef std::stack<short> MFSTSTSTACK;               // стек автомата

// заголовок трассировки
#define MFST_TRACE_START if (MFST::trace) *MFST::trace << std::setw(4) << std::left << "Шаг" << ":" \
                                   << std::setw(20) << std::left << " Правило"            \
                                   << std::setw(30) << std::left << " Входная лента"      \
                                   << std::setw(20) << std::left << " Стек"               \
                                   << std::endl;

namespace MFST
{
	extern std::ostream* trace;
	struct MfstState                        // состояние автомата (для сохранения)
	{
		short lenta_position;               // позиция на ленте
		short nrulechain;                   // номер текущей цепочки, текущего правила
		MFSTSTSTACK st;                     // стек автомата
		MfstState ( );
		MfstState (
			short pposition,                // позиция на ленте
			MFSTSTSTACK pst,                // стек автомата
			short pnrulechain               // номер текущей цепочки, текущего правила
		);
	};

	struct Mfst                             // магазинный автомат
	{
		enum RC_STEP
		{                      // код возврата функции step
			NS_OK,                          // найдено правило и цепочка, цепочка записана в стек
			NS_NORULE,                      // не найдено правило грамматики (ошибка в грамматике)
			NS_NORULECHAIN,                 // не найдена подходящая цепочка правила (ошибка в исходном коде)
			NS_ERROR,                       // неизвестный нетерминальный символ грамматики
			TS_OK,                          // тек. символ ленты == вершине стека, продвинулась лента, pop стека
			TS_NOK,                         // тек. символ ленты != вершине стека, восстановлено состояние
			LENTA_END,                      // текущая позиция ленты >= lenta_size
			SURPRISE                        // неожиданный код возврата (ошибка в step)
		};

		struct MfstDiagnosis                // диагностика
		{
			short   lenta_position;         // позиция на ленте
			RC_STEP rc_step;                // код завершения шага
			short   nrule;                  // номер правила
			short   nrule_chain;            // номер цепочки правила
			MfstDiagnosis ( );
			MfstDiagnosis (
				short plenta_position,      // позиция на ленте
				RC_STEP prc_step,           // код завершения шага
				short pnrule,               // номер правила
				short pnrule_chain          // номер цепочки правила
			);
		} diagnosis[MFST_DIAGN_NUMBER];     // последние самые глубокие сообщения

		GRBALPHABET* lenta;                 // перекодированная (TS/NS) лента (из LEX)
		short lenta_position;               // текущая позиция на ленте
		short nrule;                        // номер текущего правила
		short nrulechain;                   // номер текущей цепочки, текущего правила
		short lenta_size;                   // размер ленты
		GRB::Greibach grebach;              // грамматика Грейбах
		LEX::LEX lex;                       // результат работы лексического анализатора
		MFSTSTSTACK st;                     // стек автомата
		std::stack<MfstState> storestate;   // стек для сохранения состояний
		Mfst ( );
		Mfst (
			LEX::LEX plex,                  // результат работы лексического анализатора
			GRB::Greibach pgrebach          // грамматика Грейбах
		);
		char* getCSt ( char* buf );            // получить содержимое стека
		char* getCLenta ( char* buf, short pos, short n = 25 );    // лента: n символов с pos
		char* getDiagnosis ( short n, char* buf );                 // получить n-ую строку диагностики или 0x00
		bool savestate ( );                   // сохранить состояние автомата
		bool reststate ( );                   // восстановить состояние автомата
		bool push_chain (                    // поместить цепочку правила в стек
			GRB::Rule::Chain chain          // цепочка правила
		);
		RC_STEP step ( );                     // выполнить шаг автомата
		bool start ( );                       // запустить автомат
		bool savediagnosis (
			RC_STEP pprc_step               // код завершения шага
		);
	};
};
```

### Mfst.cpp

```cpp
#include "stdafx.h"
#include "MFST.h"

int  FST_TRACE_n = -1;                                  // номер шага
char rbuf[205], sbuf[205], lbuf[1024];                  // буферы для печати
#define NS(n)   GRB::Rule::Chain::N(n)
#define TS(n)   GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)
#define MFST_OUT if (MFST::trace) *MFST::trace

// шаг с правилом: номер, правило, лента, стек
#define MFST_TRACE1 MFST_OUT << std::setw(4) << std::left << ++FST_TRACE_n << ": " \
	<< std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain)                   \
	<< std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
	<< std::setw(20) << std::left << getCSt(sbuf)                                      \
	<< std::endl;

// состояние после шага (номер шага не меняется)
#define MFST_TRACE2 MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "      \
	<< std::setw(20) << std::left << " "                                               \
	<< std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
	<< std::setw(20) << std::left << getCSt(sbuf)                                      \
	<< std::endl;

// новый шаг без правила (сдвиг ленты)
#define MFST_TRACE3 MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": "    \
	<< std::setw(20) << std::left << " "                                               \
	<< std::setw(30) << std::left << getCLenta(lbuf, lenta_position)                   \
	<< std::setw(20) << std::left << getCSt(sbuf)                                      \
	<< std::endl;

#define MFST_TRACE4(c)   MFST_OUT  << std::setw(4) << std::left << ++FST_TRACE_n << ": " << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE5(c)  MFST_OUT  << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << std::endl;
#define MFST_TRACE6(c, k) MFST_OUT << std::setw(4) << std::left << FST_TRACE_n << ": "   << std::setw(20) << std::left << c << k << std::endl;

namespace MFST
{
	std::ostream* trace = nullptr;
	MfstState::MfstState ( )
	{
		lenta_position = 0;
		nrulechain = -1;
	};

	MfstState::MfstState ( short pposition, MFSTSTSTACK pst, short pnrulechain )
	{
		lenta_position = pposition;
		st = pst;
		nrulechain = pnrulechain;
	};

	Mfst::MfstDiagnosis::MfstDiagnosis ( )
	{
		lenta_position = -1;
		rc_step = SURPRISE;
		nrule = -1;
		nrule_chain = -1;
	};

	Mfst::MfstDiagnosis::MfstDiagnosis ( short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain )
	{
		lenta_position = plenta_position;
		rc_step = prc_step;
		nrule = pnrule;
		nrule_chain = pnrule_chain;
	};

	Mfst::Mfst ( ) { lenta = 0; lenta_size = lenta_position = 0; nrule = nrulechain = -1; };

	Mfst::Mfst ( LEX::LEX plex, GRB::Greibach pgrebach )
	{
		grebach = pgrebach;
		lex = plex;
		lenta = new short[lex.lextable.size + 1];
		lenta_size = 0;
		for ( int k = 0; k < lex.lextable.size; k++ )
			lenta[lenta_size++] = TS ( lex.lextable.table[k].lexema[0] );
		if ( lenta_size == 0 || lenta[lenta_size - 1] != grebach.stbottomT )
			lenta[lenta_size++] = grebach.stbottomT;
		lenta_position = 0;
		nrule = -1;
		nrulechain = -1;
		st.push ( grebach.stbottomT );
		st.push ( grebach.startN );
	};

	Mfst::RC_STEP Mfst::step ( )
	{
		RC_STEP rc = SURPRISE;
		if ( lenta_position < lenta_size ) {
			if ( st.empty ( ) ) {
				MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" )
					rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN;
			}
			else if ( ISNS ( st.top ( ) ) ) {
				GRB::Rule rule;
				if ( (nrule = grebach.getRule ( st.top ( ), rule )) >= 0 ) {
					GRB::Rule::Chain chain;
					if ( (nrulechain = rule.getNextChain ( lenta[lenta_position], chain, nrulechain + 1 )) >= 0 ) {
						MFST_TRACE1
							savestate ( );
						st.pop ( );
						push_chain ( chain );
						rc = NS_OK;
						MFST_TRACE2
					}
					else {
						MFST_TRACE4 ( "TNS_NORULECHAIN/NS_NORULE" )
							savediagnosis ( NS_NORULECHAIN );
						rc = reststate ( ) ? NS_NORULECHAIN : NS_NORULE;
					};
				}
				else rc = NS_ERROR;
			}
			else if ( st.top ( ) == lenta[lenta_position] ) {
				lenta_position++;
				st.pop ( );
				nrulechain = -1;
				rc = TS_OK;
				MFST_TRACE3
			}
			else { MFST_TRACE4 ( "TS_NOK/NS_NORULECHAIN" ) rc = reststate ( ) ? TS_NOK : NS_NORULECHAIN; };
		}
		else { rc = LENTA_END; MFST_TRACE4 ( "LENTA_END" ) };
		return rc;
	};

	bool Mfst::push_chain ( GRB::Rule::Chain chain )
	{
		for ( int k = chain.size - 1; k >= 0; k-- ) st.push ( chain.nt[k] );
		return true;
	};

	bool Mfst::savestate ( )
	{
		storestate.push ( MfstState ( lenta_position, st, nrulechain ) );
		MFST_TRACE6 ( "SAVESTATE:", storestate.size ( ) );
		return true;
	};

	bool Mfst::reststate ( )
	{
		bool rc = false;
		MfstState state;
		if ( rc = (storestate.size ( ) > 0) ) {
			state = storestate.top ( );
			lenta_position = state.lenta_position;
			st = state.st;
			nrulechain = state.nrulechain;
			storestate.pop ( );
			MFST_TRACE5 ( "RESSTATE" )
				MFST_TRACE2
		};
		return rc;
	};

	bool Mfst::savediagnosis ( RC_STEP prc_step )
	{
		bool rc = false;
		short k = 0;
		while ( k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position ) k++;
		if ( rc = (k < MFST_DIAGN_NUMBER) ) {
			diagnosis[k] = MfstDiagnosis ( lenta_position, prc_step, nrule, nrulechain );
			for ( short j = k + 1; j < MFST_DIAGN_NUMBER; j++ ) diagnosis[j].lenta_position = -1;
		};
		return rc;
	};

	// ---------------- запуск автомата ----------------

	bool Mfst::start ( )
	{
		bool rc = false;
		RC_STEP rc_step = SURPRISE;
		char buf[MFST_DIAGN_MAXSIZE];
		FST_TRACE_n = -1;
		rc_step = step ( );
		while ( rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK ) rc_step = step ( );

		int lines = (lex.lextable.size > 0) ? lex.lextable.table[lex.lextable.size - 1].sn : 0;

		switch ( rc_step ) {
			case LENTA_END:      MFST_TRACE4 ( "------>LENTA_END" )
				std::cout << "-------------------------------------------------------------------------------------" << std::endl;
				std::cout << std::setw ( 4 ) << std::left << 0 << ": всего строк " << lines << ", синтаксический анализ выполнен без ошибок" << std::endl;
				rc = true;
				break;
			case NS_NORULE:      MFST_TRACE4 ( "------>NS_NORULE" )
				std::cout << "-------------------------------------------------------------------------------------" << std::endl;
				std::cout << getDiagnosis ( 0, buf ) << std::endl;
				std::cout << getDiagnosis ( 1, buf ) << std::endl;
				std::cout << getDiagnosis ( 2, buf ) << std::endl;
				break;
			case NS_NORULECHAIN: MFST_TRACE4 ( "------>NS_NORULECHAIN" ) break;
			case NS_ERROR:       MFST_TRACE4 ( "------>NS_ERROR" ) break;
			case SURPRISE:       MFST_TRACE4 ( "------>SURPRISE" ) break;
			default: break;
		};
		return rc;
	};

	// ---------------- вспомогательные функции для печати ----------------

	char* Mfst::getCSt ( char* buf )                       // содержимое стека, вершина - первая
	{
		MFSTSTSTACK tmp = st;
		short k = 0;
		while ( !tmp.empty ( ) ) {
			buf[k++] = GRB::Rule::Chain::alphabet_to_char ( tmp.top ( ) );
			tmp.pop ( );
		}
		buf[k] = 0x00;
		return buf;
	};

	char* Mfst::getCLenta ( char* buf, short pos, short n )
	{
		short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
		for ( i = pos; i < k; i++ ) buf[i - pos] = GRB::Rule::Chain::alphabet_to_char ( lenta[i] );
		buf[(i - pos) > 0 ? i - pos : 0] = 0x00;
		return buf;
	};

	char* Mfst::getDiagnosis ( short n, char* buf )
	{
		buf[0] = 0x00;
		int errid = 0;
		int lpos = -1;
		if ( n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0 ) {
			errid = grebach.getRule ( diagnosis[n].nrule ).iderror;
			Error::ERROR err = Error::geterror ( errid );
			int idx = (lpos < lex.lextable.size) ? lpos : lex.lextable.size - 1;
			int line = (idx >= 0) ? lex.lextable.table[idx].sn : 0;
			int pos = (idx >= 0) ? lex.lextable.table[idx].pos : 0;
			snprintf ( buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, позиция %d, %s",
				err.id, line, pos, err.message );
		};
		return buf;
	};
};
```
