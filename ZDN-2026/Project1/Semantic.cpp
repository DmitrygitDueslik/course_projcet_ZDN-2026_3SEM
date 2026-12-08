#include "Header.h"
#include "Semantic.h"
#include <vector>

#define SEM_MAX_DEPTH   32      // наибольшая вложенность loop и choose
#define SEM_MAX_WHEN    256     // наибольшее количество ветвей when в одном choose

namespace Semantic
{
	static LT::LexTable* lt;            // таблица лексем
	static IT::IdTable* it;            // таблица идентификаторов
	static int pos;                     // текущая позиция в таблице лексем

	struct Value                        // результат проверки выражения
	{
		IT::IDDATATYPE type;            // тип значения
		bool isLiteral;                 // выражение – один целый литерал
		int  literal;                   // его значение (для проверок 317 и 322)
	};

	static char lex ( int k )                       // лексема в позиции k ('$' – за концом)
	{
		return (k < lt->size) ? lt->table[k].lexema[0] : '$';
	}

	static IT::Entry& id ( int k )                  // строка ТИ для лексемы i или l в позиции k
	{
		return it->table[lt->table[k].idxTI];
	}

	[[noreturn]] static void error ( int code, int k )           // ошибка с местом в исходном тексте
	{
		if ( k >= lt->size ) k = lt->size - 1;
		throw ERROR_THROW_IN ( code, lt->table[k].sn, lt->table[k].pos );
	}

	static Value make ( IT::IDDATATYPE type )
	{
		Value v;
		v.type = type;
		v.isLiteral = false;
		v.literal = 0;
		return v;
	}

	static int skipTo ( int k, char lexema )        // позиция после ближайшей лексемы lexema
	{
		while ( k < lt->size && lex ( k ) != lexema ) k++;
		return k + 1;
	}

	// Сигнатура библиотечной функции
	static bool librarySignature ( const char* name, IT::IDDATATYPE& type,
		int& count, IT::IDDATATYPE& first, IT::IDDATATYPE& second )
	{
		IT::IDDATATYPE result = IT::DIGIT;
		IT::IDDATATYPE arg1 = IT::DIGIT;
		IT::IDDATATYPE arg2 = IT::NODEF;

		switch ( name[0] ) {
			case 'a':
				if ( strcmp ( name, "absolute" ) != 0 ) return false;
				break;
			case 'c':
				if ( strcmp ( name, "code" ) == 0 ) {
					arg1 = IT::LETTER;
					break;
				}
				if ( strcmp ( name, "concat" ) != 0 ) return false;
				result = IT::TEXT;
				arg1 = arg2 = IT::TEXT;
				break;
			case 'l':
				if ( strcmp ( name, "length" ) != 0 ) return false;
				arg1 = IT::TEXT;
				break;
			case 'm':
				if ( strcmp ( name, "min" ) != 0 && strcmp ( name, "max" ) != 0 ) return false;
				arg2 = IT::DIGIT;
				break;
			case 'p':
				if ( strcmp ( name, "power" ) != 0 ) return false;
				arg2 = IT::DIGIT;
				break;
			case 'r':
				if ( strcmp ( name, "random" ) != 0 ) return false;
				break;
			case 's':
				if ( strcmp ( name, "sign" ) == 0 ) {
					result = IT::LETTER;
					break;
				}
				if ( strcmp ( name, "size" ) == 0 ) {
					arg1 = IT::NODEF;
					break;
				}
				if ( strcmp ( name, "symbolat" ) != 0 ) return false;
				result = IT::LETTER;
				arg1 = IT::TEXT;
				arg2 = IT::DIGIT;
				break;
			default:
				return false;
		}

		type = result;
		count = arg2 == IT::NODEF ? 1 : 2;
		first = arg1;
		second = arg2;
		return true;
	}

	static bool isLibraryName ( const char* name )
	{
		IT::IDDATATYPE type, first, second;
		int count;
		return librarySignature ( name, type, count, first, second );
	}

	//  вспомогательное
	// В ТИ записи идут в порядке первого появления имени или литерала.
	static void resolveNames ( LT::LexTable& lextable, IT::IdTable& idtable )
	{
		std::vector<int> newIndex ( idtable.size );
		IT::IdTable resolved = idtable;
		resolved.size = 0;

		for ( int i = 0; i < idtable.size; i++ ) {
			IT::Entry e = idtable.table[i];
			int idx = (int)TI_NULLIDX;

			if ( e.idtype == IT::N ) {
				idx = IT::IsId ( resolved, e.id, e.scope );
				if ( idx == (int)TI_NULLIDX )
					idx = IT::IsId ( resolved, e.id, "" );

				if ( idx == (int)TI_NULLIDX &&
					librarySignature ( e.id, e.iddatatype, e.nparams, e.ptype[0], e.ptype[1] ) ) {
					e.idtype = IT::F;
					e.lib = true;
					e.scope[0] = '\0';
				}
			}

			// Записываем только новые записи. Повторное имя получает уже известный индекс.
			if ( idx == (int)TI_NULLIDX ) idx = IT::Add ( resolved, e );
			newIndex[i] = idx;
		}

		// После уплотнения все ссылки лексем должны указывать на новые номера записей.
		for ( int k = 0; k < lextable.size; k++ ) {
			int& idx = lextable.table[k].idxTI;
			if ( idx != (int)LT_TI_NULLIDX ) idx = newIndex[idx];
		}
		idtable.size = resolved.size;
	}

	static bool redeclared ( int idx )
	{
		IT::Entry& e = it->table[idx];
		if ( isLibraryName ( e.id ) ) return true;
		for ( int j = 0; j < it->size; j++ ) {                       // имя уже занято подпрограммой
			IT::Entry& p = it->table[j];
			if ( (p.idtype == IT::F || p.idtype == IT::R) && strcmp ( p.id, e.id ) == 0 )
				return true;
		}
		for ( int j = 0; j < idx; j++ ) {
			IT::Entry& p = it->table[j];
			if ( (p.idtype == IT::V || p.idtype == IT::A || p.idtype == IT::P) &&
				strcmp ( p.id, e.id ) == 0 && strcmp ( p.scope, e.scope ) == 0 )
				return true;
		}
		return false;
	}

	static bool redefined ( int idx )
	{
		IT::Entry& e = it->table[idx];
		if ( isLibraryName ( e.id ) ) return true;
		for ( int j = 0; j < idx; j++ ) {
			IT::Entry& p = it->table[j];
			if ( (p.idtype == IT::F || p.idtype == IT::R) && strcmp ( p.id, e.id ) == 0 )
				return true;
		}
		return false;
	}

	//   or  <  and  <  сравнения  <  + -  <  * / %  <  not  <  ( ) [ ]
	static Value expression ( );

	static void checkIndex ( IT::Entry& arr )       // pos – на лексеме после '['
	{
		int k = pos;
		Value index = expression ( );
		if ( index.type != IT::DIGIT ) error ( 321, k );                   // индекс не digit
		if ( index.isLiteral && index.literal >= arr.arrsize ) error ( 322, k );   // вне границ
		pos++;                                                             // ']'
	}

	// вызов подпрограммы: k – позиция имени, pos – на лексеме после '('
	static void checkCall ( int k )
	{
		IT::Entry& f = id ( k );
		int n = 0;                                  // количество аргументов
		if ( lex ( pos ) == LEX_RIGHTHESIS ) pos++;
		else
			while ( true ) {
				int a = pos;
				if ( n < f.nparams && n < TI_MAX_PARAMS && f.ptype[n] == IT::NODEF ) {
					// параметр-массив (функция size): имя массива целиком
					if ( !(lex ( a ) == LEX_ID && id ( a ).idtype == IT::A &&
						(lex ( a + 1 ) == LEX_COMMA || lex ( a + 1 ) == LEX_RIGHTHESIS)) )
						error ( 315, a );
					pos++;
				}
				else {
					Value v = expression ( );
					if ( n < f.nparams && n < TI_MAX_PARAMS && v.type != f.ptype[n] ) error ( 315, a );
				}
				n++;
				if ( lex ( pos ) == LEX_COMMA ) { pos++; continue; }
				pos++;                              // ')'
				break;
			}
		if ( n != f.nparams ) error ( 314, k );     // неверное количество аргументов
	}

	static Value primary ( )
	{
		int k = pos;
		char c = lex ( k );

		switch ( c ) {
			case LEX_LITERAL: {
					pos++;
					Value v = make ( id ( k ).iddatatype );
					if ( v.type == IT::DIGIT ) {
						v.isLiteral = true;
						v.literal = id ( k ).value.vint;
					}
					return v;
				}
			case LEX_LEFTHESIS: {
					pos++;
					Value v = expression ( );
					pos++; // закрывающая скобка
					return v;
				}
			default:
				break; // имя обрабатывается следующим switch
		}

		// идентификатор
		IT::Entry& e = id ( k );
		char next = lex ( k + 1 );
		switch ( e.idtype ) {
			case IT::N:                             // не объявлен
				error ( next == LEX_LEFTHESIS ? 305 : 304, k );
			case IT::R:                             // процедура в выражении
				error ( 326, k );
			case IT::F:                             // вызов функции
				if ( next != LEX_LEFTHESIS ) error ( 314, k );
				pos = k + 2;
				checkCall ( k );
				return make ( e.iddatatype );
			case IT::A:                             // элемент массива
				if ( next != LEX_LBRACKET ) error ( 323, k );
				pos = k + 2;
				checkIndex ( e );
				return make ( e.iddatatype );
			default:                                // переменная или параметр
				if ( next == LEX_LBRACKET ) error ( 320, k );
				if ( next == LEX_LEFTHESIS ) error ( 305, k );
				pos = k + 1;
				return make ( e.iddatatype );
		}
	}

	static Value unary ( )                          // not
	{
		if ( lex ( pos ) == LEX_NOT ) {
			int k = pos++;
			Value v = unary ( );
			if ( v.type != IT::LOGIC ) error ( 309, k );
			return make ( IT::LOGIC );
		}
		return primary ( );
	}

	static Value multiplicative ( )                 // * / %
	{
		Value v = unary ( );
		while ( lex ( pos ) == LEX_STAR || lex ( pos ) == LEX_DIRSLASH || lex ( pos ) == LEX_REMAINDER ) {
			int k = pos++;
			Value r = unary ( );
			if ( v.type != IT::DIGIT || r.type != IT::DIGIT ) error ( 307, k );
			if ( lex ( k ) != LEX_STAR && r.isLiteral && r.literal == 0 ) error ( 317, k );
			v = make ( IT::DIGIT );
		}
		return v;
	}

	static Value additive ( )                       // + -
	{
		Value v = multiplicative ( );
		while ( lex ( pos ) == LEX_PLUS || lex ( pos ) == LEX_MINUS ) {
			int k = pos++;
			Value r = multiplicative ( );
			if ( v.type != IT::DIGIT || r.type != IT::DIGIT ) error ( 307, k );
			v = make ( IT::DIGIT );
		}
		return v;
	}

	static Value comparison ( )                     // equal noteq less more lesseq moreeq
	{
		Value v = additive ( );
		if ( lex ( pos ) == LEX_COMPARE ) {         // сравнения неассоциативны: не больше одного без скобок
			int k = pos++;
			Value r = additive ( );
			int op = lt->table[k].sub;
			switch ( op ) {
				case LT::OP_EQUAL:
				case LT::OP_NOTEQ:
					if ( v.type != r.type ) error ( 310, k );
					break;
				default:
					if ( v.type != IT::DIGIT || r.type != IT::DIGIT ) error ( 308, k );
					break;
			}
			v = make ( IT::LOGIC );
			if ( lex ( pos ) == LEX_COMPARE ) error ( 334, pos );     // a less b less c
		}
		return v;
	}

	static Value conjunction ( )                    // and
	{
		Value v = comparison ( );
		while ( lex ( pos ) == LEX_LOGICOP && lt->table[pos].sub == LT::OP_AND ) {
			int k = pos++;
			Value r = comparison ( );
			if ( v.type != IT::LOGIC || r.type != IT::LOGIC ) error ( 309, k );
			v = make ( IT::LOGIC );
		}
		return v;
	}

	static Value expression ( )                     // or
	{
		Value v = conjunction ( );
		while ( lex ( pos ) == LEX_LOGICOP && lt->table[pos].sub == LT::OP_OR ) {
			int k = pos++;
			Value r = conjunction ( );
			if ( v.type != IT::LOGIC || r.type != IT::LOGIC ) error ( 309, k );
			v = make ( IT::LOGIC );
		}
		return v;
	}

	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable )
	{
		resolveNames ( lextable, idtable );
		lt = &lextable;
		it = &idtable;
		pos = 0;

		int origins = 0;                    // количество блоков <origin>
		int func = -1;                      // строка ТИ текущей функции (-1 – не в функции)
		bool hasGive = false;               // в текущей функции встретился <give>

		int loops[SEM_MAX_DEPTH];           // счетчики вложенных циклов loop
		int nloops = 0;

		struct Choose                       // открытый оператор choose
		{
			IT::IDDATATYPE type;            // тип выражения choose
			int nwhen;                      // количество ветвей when
			int when[SEM_MAX_WHEN];         // строки ТИ значений when
		};
		static Choose chooses[SEM_MAX_DEPTH];
		int nchooses = 0;

		while ( pos < lt->size ) {
			char c = lex ( pos );

			if ( c != LEX_TAGOPEN ) {                       // закрывающие лексемы
				switch ( c ) {
					case LEX_END_UNIT:
						if ( !hasGive ) error ( 313, it->table[func].idxfirstLE );
						func = -1;
						break;
					case LEX_END_LOOP:
						if ( nloops > 0 ) nloops--;
						break;
					case LEX_END_CHOOSE:
						if ( nchooses > 0 ) nchooses--;
						break;
					default:
						break;
				}
				pos++;
				continue;
			}

			int k = pos + 1;                                // ключевое слово после '<'
			switch ( lex ( k ) ) {
				case LEX_UNIT:                              // <unit тип имя [: параметры]>
				case LEX_ACT:                               // <act имя [: параметры]>
					{
						int n = (lex ( k ) == LEX_UNIT) ? k + 2 : k + 1;   // позиция имени
						int idx = lt->table[n].idxTI;
						if ( redefined ( idx ) ) error ( 303, n );
						if ( it->table[idx].nparams > TI_MAX_PARAMS ) error ( 316, n );
						pos = n + 1;
						while ( lex ( pos ) != LEX_TAGCLOSE ) {  // параметры: повторные имена
							if ( lex ( pos ) == LEX_ID && redeclared ( lt->table[pos].idxTI ) ) error ( 302, pos );
							pos++;
						}
						pos++;
						if ( lex ( k ) == LEX_UNIT ) { func = idx; hasGive = false; }
						break;
					}

				case LEX_ORIGIN:                            // <origin>
					if ( ++origins > 1 ) error ( 301, k );
					pos = k + 2;
					break;

				case LEX_VAR:                               // <var тип имя [= выражение | [размер]]>
					{
						int n = k + 2;
						IT::Entry& e = id ( n );
						if ( redeclared ( lt->table[n].idxTI ) ) error ( 302, n );
						if ( e.idtype == IT::A ) {
							if ( e.iddatatype == IT::TEXT ) error ( 319, k + 1 );        // массив text
							if ( e.arrsize < 1 || e.arrsize > 1000 ) error ( 318, n + 2 );
							pos = skipTo ( n, LEX_TAGCLOSE );
						}
						else if ( lex ( n + 1 ) == LEX_ASSIGN ) {
							pos = n + 2;
							Value v = expression ( );
							if ( v.type != e.iddatatype ) error ( 306, n + 1 );
							pos++;                                                       // '>'
						}
						else pos = n + 2;
						break;
					}

				case LEX_SET:                               // <set имя[индекс] = выражение>
				case LEX_ASK:                               // <ask имя[индекс]>
					{
						bool isAsk = (lex ( k ) == LEX_ASK);
						int n = k + 1;
						IT::Entry& e = id ( n );
						int idx = lt->table[n].idxTI;
						if ( e.idtype == IT::N ) error ( 304, n );
						for ( int j = 0; j < nloops; j++ )
							if ( loops[j] == idx ) error ( 330, n );                     // счетчик loop
						switch ( e.idtype ) {
							case IT::A:
								if ( lex ( n + 1 ) != LEX_LBRACKET ) error ( isAsk ? 324 : 323, n );
								pos = n + 2;
								checkIndex ( e );
								break;
							case IT::V:
							case IT::P:
								if ( lex ( n + 1 ) == LEX_LBRACKET ) error ( 320, n );
								pos = n + 1;
								break;
							default:
								error ( isAsk ? 324 : 306, n );
								break;
						}
						if ( isAsk ) {
							if ( e.iddatatype == IT::LOGIC ) error ( 324, n );           // logic не вводится
							pos++;                                                       // '>'
						}
						else {
							int a = pos++;                                               // '='
							Value v = expression ( );
							if ( v.type != e.iddatatype ) error ( 306, a );
							pos++;                                                       // '>'
						}
						break;
					}

				case LEX_RUN:                               // <run имя(аргументы)>
					{
						int n = k + 1;
						IT::Entry& e = id ( n );
						if ( e.idtype == IT::F ) error ( 327, n );                       // run для функции
						if ( e.idtype != IT::R ) error ( 305, n );
						pos = n + 2;
						checkCall ( n );
						pos++;                                                           // '>'
						break;
					}

				case LEX_SPIN:                              // <spin условие>
				case LEX_CHECK:                             // <check условие>
					{
						pos = k + 1;
						Value v = expression ( );
						if ( v.type != IT::LOGIC ) error ( 311, k + 1 );
						pos++;                                                           // '>'
						break;
					}

				case LEX_LOOP:                              // <loop счетчик from выражение to выражение>
					{
						int n = k + 1;
						IT::Entry& e = id ( n );
						if ( e.idtype == IT::N ) error ( 304, n );
						if ( (e.idtype != IT::V && e.idtype != IT::P) || e.iddatatype != IT::DIGIT ) error ( 328, n );
						for ( int j = 0; j < nloops; j++ )                               // счетчик внешнего loop
							if ( loops[j] == lt->table[n].idxTI ) error ( 330, n );
						pos = n + 2;                                                     // после from
						int b = pos;
						if ( expression ( ).type != IT::DIGIT ) error ( 329, b );
						b = ++pos;                                                       // после to
						if ( expression ( ).type != IT::DIGIT ) error ( 329, b );
						pos++;                                                           // '>'
						if ( nloops < SEM_MAX_DEPTH ) loops[nloops++] = lt->table[n].idxTI;
						break;
					}

				case LEX_CHOOSE:                            // <choose выражение>
					{
						pos = k + 1;
						Value v = expression ( );
						if ( v.type != IT::DIGIT && v.type != IT::LETTER ) error ( 331, k + 1 );
						pos++;                                                           // '>'
						if ( nchooses < SEM_MAX_DEPTH ) {
							chooses[nchooses].type = v.type;
							chooses[nchooses].nwhen = 0;
							nchooses++;
						}
						break;
					}

				case LEX_WHEN:                              // <when литерал>
					{
						int n = k + 1;
						Choose& ch = chooses[nchooses - 1];
						int idx = lt->table[n].idxTI;
						if ( id ( n ).iddatatype != ch.type ) error ( 332, n );
						for ( int j = 0; j < ch.nwhen; j++ )                             // одинаковые литералы
							if ( ch.when[j] == idx ) error ( 333, n );                   // имеют одну строку ТИ
						if ( ch.nwhen < SEM_MAX_WHEN ) ch.when[ch.nwhen++] = idx;
						pos = n + 2;
						break;
					}

				case LEX_GIVE:                              // <give выражение>
					{
						if ( func < 0 ) error ( 325, k );                                // не в функции
						pos = k + 1;
						Value v = expression ( );
						if ( v.type != it->table[func].iddatatype ) error ( 312, k + 1 );
						hasGive = true;
						pos++;                                                           // '>'
						break;
					}

				case LEX_SHOW:                              // <show выражение>
				case LEX_SHOWLINE:                          // <showline выражение>
					pos = k + 1;
					expression ( );
					pos++;                                                           // '>'
					break;

				default:                                    // <other>
					pos = k + 2;
					break;
			}
		}

		if ( origins == 0 ) throw ERROR_THROW ( 300 );      // нет точки входа
	}
}