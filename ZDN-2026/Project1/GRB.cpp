#include "Header.h"
#include "GRB.h"
#define GRB_ERROR_SERIES 600

namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)

	Greibach greibach ( NS ( 'S' ), TS ( '$' ),
		22,

		// S Ц программа: блоки <unit>, <act>, <origin>
		Rule ( NS ( 'S' ), GRB_ERROR_SERIES + 0,
			6,   // S -> <fHS | <aPS | <mONM | <fH | <aP | <mONMS
			Rule::Chain ( 4, TS ( '<' ), TS ( 'f' ), NS ( 'H' ), NS ( 'S' ) ),
			Rule::Chain ( 4, TS ( '<' ), TS ( 'a' ), NS ( 'P' ), NS ( 'S' ) ),
			Rule::Chain ( 5, TS ( '<' ), TS ( 'm' ), NS ( 'O' ), NS ( 'N' ), TS ( 'M' ) ),
			Rule::Chain ( 3, TS ( '<' ), TS ( 'f' ), NS ( 'H' ) ),
			Rule::Chain ( 3, TS ( '<' ), TS ( 'a' ), NS ( 'P' ) ),
			Rule::Chain ( 6, TS ( '<' ), TS ( 'm' ), NS ( 'O' ), NS ( 'N' ), TS ( 'M' ), NS ( 'S' ) )
		),

		// H Ц функци€ после <unit: тип им€ [: параметры] > тело </unit>
		Rule ( NS ( 'H' ), GRB_ERROR_SERIES + 1,   // 601 ќшибка в заголовке функции
			2,   // H -> ti:FONU | tiONU
			Rule::Chain ( 7, TS ( 't' ), TS ( 'i' ), TS ( ':' ), NS ( 'F' ), NS ( 'O' ), NS ( 'N' ), TS ( 'U' ) ),
			Rule::Chain ( 5, TS ( 't' ), TS ( 'i' ), NS ( 'O' ), NS ( 'N' ), TS ( 'U' ) )
		),

		// P Ц процедура после <act: им€ [: параметры] > тело </act>
		Rule ( NS ( 'P' ), GRB_ERROR_SERIES + 2,   // 602 ќшибка в заголовке процедуры
			2,   // P -> i:FONA | iONA
			Rule::Chain ( 6, TS ( 'i' ), TS ( ':' ), NS ( 'F' ), NS ( 'O' ), NS ( 'N' ), TS ( 'A' ) ),
			Rule::Chain ( 4, TS ( 'i' ), NS ( 'O' ), NS ( 'N' ), TS ( 'A' ) )
		),

		// F Ц параметры: тип им€, ...
		Rule ( NS ( 'F' ), GRB_ERROR_SERIES + 3,   // 603 ќшибка в списке параметров
			2,   // F -> ti,F | ti
			Rule::Chain ( 4, TS ( 't' ), TS ( 'i' ), TS ( ',' ), NS ( 'F' ) ),
			Rule::Chain ( 2, TS ( 't' ), TS ( 'i' ) )
		),

		// N Ц последовательность инструкций
		Rule ( NS ( 'N' ), GRB_ERROR_SERIES + 12,   // 612 ќжидаетс€ закрывающа€ инструкци€
			2,   // N -> <I | <IN
			Rule::Chain ( 2, TS ( '<' ), NS ( 'I' ) ),
			Rule::Chain ( 3, TS ( '<' ), NS ( 'I' ), NS ( 'N' ) )
		),

		// I Ц инструкци€ после <
		Rule ( NS ( 'I' ), GRB_ERROR_SERIES + 0,   // 600 Ќеверна€ структура программы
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
		// K Ц инструкци€ внутри other оператора choose
		Rule ( NS ( 'K' ), GRB_ERROR_SERIES + 15,
			11,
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

		// A Ц одна или несколько инструкций внутри other оператора choose
		Rule ( NS ( 'A' ), GRB_ERROR_SERIES + 15,
			2,
			Rule::Chain ( 2, TS ( '<' ), NS ( 'K' ) ),
			Rule::Chain ( 3, TS ( '<' ), NS ( 'K' ), NS ( 'A' ) )
		),
		// B Ц после set: им€ = выражение >
		Rule ( NS ( 'B' ), GRB_ERROR_SERIES + 5,   // 605 ќшибка в присваивании
			2,   // B -> i=EO | i[E]=EO
			Rule::Chain ( 4, TS ( 'i' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 7, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) )
		),

		// D Ц после var: тип им€ [= выражение | [литерал]] >
		Rule ( NS ( 'D' ), GRB_ERROR_SERIES + 4,   // 604 ќшибка в объ€влении
			3,   // D -> tiO | ti=EO | ti[lW
			Rule::Chain ( 3, TS ( 't' ), TS ( 'i' ), NS ( 'O' ) ),
			Rule::Chain ( 5, TS ( 't' ), TS ( 'i' ), TS ( '=' ), NS ( 'E' ), NS ( 'O' ) ),
			Rule::Chain ( 5, TS ( 't' ), TS ( 'i' ), TS ( '[' ), TS ( 'l' ), NS ( 'W' ) )
		),

		// X Ц после run: им€(аргументы) >
		Rule ( NS ( 'X' ), GRB_ERROR_SERIES + 7,   // 607 ќшибка в вызове подпрограммы
			2,   // X -> i(EYO | i()O
			Rule::Chain ( 5, TS ( 'i' ), TS ( '(' ), NS ( 'E' ), NS ( 'Y' ), NS ( 'O' ) ),
			Rule::Chain ( 4, TS ( 'i' ), TS ( '(' ), TS ( ')' ), NS ( 'O' ) )
		),

		// Y Ц продолжение списка аргументов
		Rule ( NS ( 'Y' ), GRB_ERROR_SERIES + 7,   // 607 ќшибка в вызове подпрограммы
			2,   // Y -> ) | ,EY
			Rule::Chain ( 1, TS ( ')' ) ),
			Rule::Chain ( 3, TS ( ',' ), NS ( 'E' ), NS ( 'Y' ) )
		),

		// C Ц после услови€ spin: > тело </spin>
		Rule ( NS ( 'C' ), GRB_ERROR_SERIES + 8,   // 608 ќшибка в цикле <spin>
			1,   // C -> >NW
			Rule::Chain ( 3, TS ( '>' ), NS ( 'N' ), TS ( 'W' ) )
		),

		// G Ц после услови€ check: > тело [<other> тело] </check>
		Rule ( NS ( 'G' ), GRB_ERROR_SERIES + 9,   // 609 ќшибка в условии <check>
			2,   // G -> >N<oONK | >NK
			Rule::Chain ( 7, TS ( '>' ), NS ( 'N' ), TS ( '<' ), TS ( 'o' ), NS ( 'O' ), NS ( 'N' ), TS ( 'K' ) ),
			Rule::Chain ( 3, TS ( '>' ), NS ( 'N' ), TS ( 'K' ) )
		),

		// R Ц после ask: им€ > | им€[выражение] >
		Rule ( NS ( 'R' ), GRB_ERROR_SERIES + 10,   // 610 ќшибка в инструкции ввода или вывода
			2,   // R -> iO | i[E]O
			Rule::Chain ( 2, TS ( 'i' ), NS ( 'O' ) ),
			Rule::Chain ( 5, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), NS ( 'O' ) )
		),

		// T Ц после выражени€ give: >
		Rule ( NS ( 'T' ), GRB_ERROR_SERIES + 11,   // 611 ќшибка в инструкции <give>
			1,   // T -> >
			Rule::Chain ( 1, TS ( '>' ) )
		),

		// L Ц после loop: счетчик from выражение to выражение > тело </loop>
		Rule ( NS ( 'L' ), GRB_ERROR_SERIES + 14,   // 614 ќшибка в цикле loop
			1,   // L -> ihEjEONQ
			Rule::Chain ( 8, TS ( 'i' ), TS ( 'h' ), NS ( 'E' ), TS ( 'j' ), NS ( 'E' ), NS ( 'O' ), NS ( 'N' ), TS ( 'Q' ) )
		),

		// V Ц ветви <when литерал> ... [<other> ...]
		Rule ( NS ( 'V' ), GRB_ERROR_SERIES + 15,
			3,   // V -> <vlON | <vlON<oOA | <vlONV
			Rule::Chain ( 5, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ) ),
			Rule::Chain ( 9, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ),
				TS ( '<' ), TS ( 'o' ), NS ( 'O' ), NS ( 'A' ) ),
			Rule::Chain ( 6, TS ( '<' ), TS ( 'v' ), TS ( 'l' ), NS ( 'O' ), NS ( 'N' ), NS ( 'V' ) )
		),

		// E Ц выражение
		Rule ( NS ( 'E' ), GRB_ERROR_SERIES + 6,   // 606 ќшибка в выражении
			13,   // E -> i | l | (E) | nE | i(EY | i[E] | iJ | lJ | (E)J | i(EYJ | i[E]J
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
			Rule::Chain ( 5, TS ( 'i' ), TS ( '[' ), NS ( 'E' ), TS ( ']' ), NS ( 'J' ) ),
			Rule::Chain ( 4, TS ( 'i' ), TS ( '(' ), TS ( ')' ), NS ( 'J' ) ),
			Rule::Chain ( 3, TS ( 'i' ), TS ( '(' ), TS ( ')' ) )
		),

		// J Ц знак операции и правый операнд
		Rule ( NS ( 'J' ), GRB_ERROR_SERIES + 6,   // 606 ќшибка в выражении
			7,   // J -> +E | -E | *E | /E | %E | cE | bE
			Rule::Chain ( 2, TS ( '+' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '-' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '*' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '/' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( '%' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( 'c' ), NS ( 'E' ) ),
			Rule::Chain ( 2, TS ( 'b' ), NS ( 'E' ) )
		),
		// W Ц закрытие квадратной скобки в объ€влении массива
		Rule ( NS ( 'W' ), GRB_ERROR_SERIES + 4,   // 604 ќшибка в объ€влении
			1,   // W -> ]O
			Rule::Chain ( 2, TS ( ']' ), NS ( 'O' ) )
		),
		// O Ц конец инструкции или заголовка
		Rule ( NS ( 'O' ), GRB_ERROR_SERIES + 13,   // 613 ќжидаетс€ символ >
			1,   // O -> >
			Rule::Chain ( 1, TS ( '>' ) )
		)
	);
	//  Rule::Chain

	Rule::Chain::Chain ( short psize, GRBALPHABET s, ... )
	{
		nt = new GRBALPHABET[size = psize];
		nt[0] = s;
		va_list args;
		va_start ( args, s );
		for ( short i = 1; i < psize; i++ )
			nt[i] = (GRBALPHABET)va_arg ( args, int );   // short в "..." передаЄтс€ как int
		va_end ( args );
	}

	char* Rule::Chain::getCChain ( char* b )
	{
		for ( int i = 0; i < size; i++ )
			b[i] = alphabet_to_char ( nt[i] );
		b[size] = 0x00;
		return b;
	}

	//  Rule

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

	//  Greibach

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