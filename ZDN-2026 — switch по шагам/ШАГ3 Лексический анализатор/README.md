# ШАГ3 Лексический анализатор

Записка, подразделы 3.4, 3.6 и 3.10. В Lexer.cpp показана дополнительная развилка после распознавания одиночного знака.

## Файлы шага

[LT.h](LT.h) · [LT.cpp](LT.cpp) · [IT.h](IT.h) · [IT.cpp](IT.cpp) · [FST.h](FST.h) · [FST.cpp](FST.cpp) · [Graphs.h](Graphs.h) · [Lexer.h](Lexer.h) · [Lexer.cpp](Lexer.cpp)

## Как устроен код

Уже есть switch по первой букве библиотечного имени, категории лексемы, виду объявления и типу литерала. Это образец для остальных шагов. Проверки на совпадение полного имени, длину и допустимость символа выполняются внутри нужной ветки.

### Lexer::Scan — действие после одиночного знака

Внутри case SYMBOL после записи лексемы выбираем действие по r->lexema. Для [ сначала проверяем, что прямо перед ней было имя объявляемой переменной. Тогда pendingVar даёт индекс её записи в ТИ, а pendingSize запоминает запись, в которую следующая числовая лексема запишет размер.

```cpp
switch ( r->lexema ) {
case LEX_TAGCLOSE:
    inHeader = false;
    break;
case LEX_LBRACKET:
    if ( pendingVar >= 0 && lt.size >= 2 &&
         lt.table[lt.size - 2].idxTI == pendingVar ) {
        it.table[pendingVar].idtype = IT::A;
        pendingSize = pendingVar;
    }
    break;
default:
    break;
}
```

## Как проверить шаг

Прогнать <var digit a[5]> и заголовок функции с параметрами. Проверить, что ТИ хранит размер 5, а знак > завершает разбор заголовка.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта.

### LT.h

```cpp
#pragma once
#define LEXEMA_FIXSIZE   1            // фиксированный размер лексемы
#define LT_MAXSIZE       4096         // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX    0xffffffff   // нет элемента таблицы идентификаторов

// ---- лексемы ZDN-2026 ----
#define LEX_TYPE        't'   // digit, letter, logic, text
#define LEX_ID          'i'   // идентификатор
#define LEX_LITERAL     'l'   // литерал
#define LEX_UNIT        'f'   // unit   (функция)
#define LEX_ACT         'a'   // act    (процедура)
#define LEX_ORIGIN      'm'   // origin (главный блок)
#define LEX_VAR         'd'   // var
#define LEX_SET         's'   // set
#define LEX_RUN         'x'   // run
#define LEX_SPIN        'w'   // spin
#define LEX_CHECK       'k'   // check
#define LEX_OTHER       'o'   // other
#define LEX_GIVE        'r'   // give
#define LEX_ASK         'g'   // ask
#define LEX_SHOW        'p'   // show
#define LEX_SHOWLINE    'e'   // showline
#define LEX_LOOP        'q'   // loop
#define LEX_FROM        'h'   // from
#define LEX_TO          'j'   // to
#define LEX_CHOOSE      'z'   // choose
#define LEX_WHEN        'v'   // when
#define LEX_COMPARE     'c'   // equal, noteq, less, more, lesseq, moreeq
#define LEX_LOGICOP     'b'   // and, or
#define LEX_NOT         'n'   // not
#define LEX_END_UNIT    'U'   // </unit>
#define LEX_END_ACT     'A'   // </act>
#define LEX_END_ORIGIN  'M'   // </origin>
#define LEX_END_SPIN    'W'   // </spin>
#define LEX_END_CHECK   'K'   // </check>
#define LEX_END_LOOP    'Q'   // </loop>
#define LEX_END_CHOOSE  'Z'   // </choose>
#define LEX_TAGOPEN     '<'
#define LEX_TAGCLOSE    '>'
#define LEX_LBRACKET    '['
#define LEX_RBRACKET    ']'
#define LEX_ASSIGN      '='
#define LEX_COLON       ':'
#define LEX_COMMA       ','
#define LEX_LEFTHESIS   '('
#define LEX_RIGHTHESIS  ')'
#define LEX_PLUS        '+'
#define LEX_MINUS       '-'
#define LEX_STAR        '*'
#define LEX_DIRSLASH    '/'
#define LEX_REMAINDER   '%'

namespace LT                       // таблица лексем
{
	// уточнение для лексем c и b (поле sub)
	enum OPCODE { OP_NONE = 0, OP_EQUAL, OP_NOTEQ, OP_LESS, OP_MORE, OP_LESSEQ, OP_MOREEQ, OP_AND, OP_OR };

	struct Entry                   // строка таблицы лексем
	{
		char lexema[LEXEMA_FIXSIZE];   // лексема
		int  sn;                       // номер строки в исходном тексте
		int  pos;                      // позиция в строке
		int  idxTI;                    // индекс в таблице идентификаторов или LT_TI_NULLIDX
		int  sub;                      // для t – тип данных (IT::IDDATATYPE), для c и b – OPCODE
	};

	struct LexTable                // экземпляр таблицы лексем
	{
		int    maxsize;
		int    size;
		Entry* table;
	};

	LexTable Create ( int size );                  // создать таблицу лексем
	void Add ( LexTable& lextable, Entry entry );  // добавить строку
	Entry GetEntry ( LexTable& lextable, int n );  // получить строку
	void Delete ( LexTable& lextable );            // удалить таблицу лексем
}
```

### LT.cpp

```cpp
#include "stdafx.h"

namespace LT
{
	LexTable Create ( int size )
	{
		LexTable lt;
		lt.maxsize = size;
		lt.size = 0;
		lt.table = new Entry[size];
		return lt;
	}

	void Add ( LexTable& lextable, Entry entry )
	{
		if ( lextable.size >= lextable.maxsize ) throw ERROR_THROW_IN ( 120, entry.sn, entry.pos );
		lextable.table[lextable.size++] = entry;
	}

	Entry GetEntry ( LexTable& lextable, int n )
	{
		return lextable.table[n];
	}

	void Delete ( LexTable& lextable )
	{
		delete[] lextable.table;
		lextable.table = nullptr;
		lextable.size = lextable.maxsize = 0;
	}
}
```

### IT.h

```cpp
#pragma once
#define ID_MAXSIZE      8              // максимальная длина идентификатора
#define TI_MAXSIZE      4096           // максимальное количество строк в таблице идентификаторов
#define TI_INT_DEFAULT  0x00000000     // значение по умолчанию для digit и logic
#define TI_STR_DEFAULT  0x00           // значение по умолчанию для letter и text
#define TI_NULLIDX      0xffffffff     // нет элемента таблицы идентификаторов
#define TI_STR_MAXSIZE  255            // максимальная длина строкового литерала
#define TI_MAX_PARAMS   5              // максимальное количество параметров подпрограммы
#define TI_SCOPE_ORIGIN "origin"       // область видимости главного блока

namespace IT                           // таблица идентификаторов
{
	enum IDDATATYPE { NODEF = 0, DIGIT = 1, LETTER = 2, LOGIC = 3, TEXT = 4 };
	enum IDTYPE
	{
		V = 1,   // переменная
		F = 2,   // функция
		P = 3,   // параметр
		L = 4,   // литерал
		A = 5,   // массив
		R = 6,   // процедура
		N = 7    // встретился, но не объявлен (проверяет семантический анализ)
	};

	struct Entry                       // строка таблицы идентификаторов
	{
		int         idxfirstLE;                // индекс первой строки в таблице лексем (-1 у библиотечных)
		char        id[ID_MAXSIZE + 1];        // имя ("" у литералов)
		char        scope[ID_MAXSIZE + 1];     // область видимости: имя подпрограммы, "origin" или ""
		IDDATATYPE  iddatatype;                // тип данных
		IDTYPE      idtype;                    // вид идентификатора
		bool        lib;                       // функция стандартной библиотеки
		int         arrsize;                   // размер массива
		int         nparams;                   // количество параметров подпрограммы
		IDDATATYPE  ptype[TI_MAX_PARAMS];      // типы параметров (NODEF у size – массив)
		union
		{
			int vint;                          // digit, logic
			struct
			{
				unsigned char len;             // длина строки
				char str[TI_STR_MAXSIZE + 1];  // символы (letter – один символ)
			} vstr;
		} value;
	};

	struct IdTable                     // экземпляр таблицы идентификаторов
	{
		int    maxsize;
		int    size;
		Entry* table;
	};

	IdTable Create ( int size );                                    // создать таблицу
	int Add ( IdTable& idtable, Entry entry );                      // добавить строку, вернуть ее номер
	Entry GetEntry ( IdTable& idtable, int n );                     // получить строку
	int IsId ( IdTable& idtable, const char* id, const char* scope ); // номер строки или TI_NULLIDX
	void Delete ( IdTable& idtable );                               // удалить таблицу
	Entry NewEntry ( );                                            // пустая строка (все поля обнулены)
}
```

### IT.cpp

```cpp
#include "stdafx.h"

namespace IT
{
	IdTable Create ( int size )
	{
		IdTable it;
		it.maxsize = size;
		it.size = 0;
		it.table = new Entry[size];
		return it;
	}

	int Add ( IdTable& idtable, Entry entry )
	{
		if ( idtable.size >= idtable.maxsize ) throw ERROR_THROW ( 121 );
		idtable.table[idtable.size] = entry;
		return idtable.size++;
	}

	Entry GetEntry ( IdTable& idtable, int n )
	{
		return idtable.table[n];
	}

	int IsId ( IdTable& idtable, const char* id, const char* scope )
	{
		for ( int i = 0; i < idtable.size; i++ ) {
			Entry& e = idtable.table[i];
			if ( e.idtype == L ) continue;
			if ( strcmp ( e.id, id ) == 0 && strcmp ( e.scope, scope ) == 0 )
				return i;
		}
		return (int)TI_NULLIDX;
	}

	void Delete ( IdTable& idtable )
	{
		delete[] idtable.table;
		idtable.table = nullptr;
		idtable.size = idtable.maxsize = 0;
	}

	Entry NewEntry ( )
	{
		Entry e;
		memset ( &e, 0, sizeof ( Entry ) );
		e.idxfirstLE = -1;
		e.iddatatype = NODEF;
		e.idtype = N;
		return e;
	}
}
```

### FST.h

```cpp
#pragma once
#include "stdafx.h"
namespace FST
{
	struct RELATION
	{
		char symbol;
		char nnode;
		RELATION (
			char c = 0x00,
			short ns = NULL
		);
	};

	struct NODE
	{
		short n_relation;
		RELATION* relations;
		NODE ( );
		NODE (
			short n,
			RELATION rel, ...
		);
	};

	struct FST
	{
		char* string;
		short position;
		short nstates;
		NODE* nodes;
		short* rstates;
		FST (
			char* s,
			short ns,
			NODE n, ...
		);
	};
	bool execute (
		FST& fst
	);
};
```

### FST.cpp

```cpp
#include "stdafx.h"

namespace FST
{
	RELATION::RELATION ( char c, short ns )
	{
		symbol = c;
		nnode = (char)ns;
	}

	NODE::NODE ( )
	{
		n_relation = 0;
		relations = nullptr;
	}

	NODE::NODE ( short n, RELATION rel, ... )
	{
		n_relation = n;
		relations = new RELATION[n_relation];
		va_list args;
		va_start ( args, rel );
		relations[0] = rel;
		for ( short i = 1; i < n_relation; i++ )
			relations[i] = va_arg ( args, RELATION );
		va_end ( args );
	}
	FST::FST ( char* s, short ns, NODE n, ... )
	{
		string = s;
		position = 0;
		nstates = ns;
		nodes = new NODE[nstates];
		va_list args;
		va_start ( args, n );
		nodes[0] = n;
		for ( short i = 1; i < nstates; i++ )
			nodes[i] = va_arg ( args, NODE );
		va_end ( args );
		rstates = new short[nstates];
		memset ( rstates, 0xFF, sizeof ( short ) * nstates );
	}

	// разбор цепочки на двух массивах (лекция 10):
	// cur – состояния на текущем шаге, nxt – на следующем; в элементе хранится число разобранных символов
	bool execute ( FST& fst )
	{
		int n = fst.nstates;
		int len = (int)strlen ( fst.string );
		short* cur = new short[n];
		short* nxt = new short[n];

		cur[0] = 0;
		for ( int i = 1; i < n; i++ ) cur[i] = -1;

		fst.position = 0;
		while ( fst.position < len ) {
			char ch = fst.string[fst.position];
			for ( int i = 0; i < n; i++ ) nxt[i] = -1;

			bool anyActive = false;
			for ( int s = 0; s < n; s++ ) {
				if ( cur[s] == -1 ) continue;
				NODE& node = fst.nodes[s];
				for ( int r = 0; r < node.n_relation; r++ ) {
					if ( node.relations[r].symbol == ch ) {
						nxt[node.relations[r].nnode] = cur[s] + 1;
						anyActive = true;
					}
				}
			}
			short* tmp = cur; cur = nxt; nxt = tmp;
			fst.position++;
			if ( !anyActive ) break;
		}

		// результат копируем в rstates (массив из конструктора), временные массивы освобождаем
		memcpy ( fst.rstates, cur, sizeof ( short ) * n );
		delete[] cur;
		delete[] nxt;
		return fst.rstates[n - 1] == len;
	}
}
```

### Graphs.h

```cpp
#pragma once

#include "FST.h"
// строчные латинские буквы (26 шт.)
#define LETTERS(n) \
	FST::RELATION('a', n), FST::RELATION('b', n), FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), \
	FST::RELATION('g', n), FST::RELATION('h', n), FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), \
	FST::RELATION('m', n), FST::RELATION('n', n), FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), \
	FST::RELATION('s', n), FST::RELATION('t', n), FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), \
	FST::RELATION('y', n), FST::RELATION('z', n)
// цифры 0..9 (10 шт.)
#define DIGITS(n) \
	FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), \
	FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// цифры 1..9 (9 шт.)
#define NZDIGITS(n) \
	FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), \
	FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// ---------- типы данных ----------
// digit
#define FST_DIGIT 6, \
	FST::NODE(1, FST::RELATION('d', 1)), \
	FST::NODE(1, FST::RELATION('i', 2)), \
	FST::NODE(1, FST::RELATION('g', 3)), \
	FST::NODE(1, FST::RELATION('i', 4)), \
	FST::NODE(1, FST::RELATION('t', 5)), \
	FST::NODE()
// letter
#define FST_LETTER 7, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('r', 6)), \
	FST::NODE()
// logic
#define FST_LOGIC 6, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('g', 3)), \
	FST::NODE(1, FST::RELATION('i', 4)), \
	FST::NODE(1, FST::RELATION('c', 5)), \
	FST::NODE()
// text
#define FST_TEXT 5, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('x', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE()

// ---------- ключевые слова ----------
// unit
#define FST_UNIT 5, \
	FST::NODE(1, FST::RELATION('u', 1)), \
	FST::NODE(1, FST::RELATION('n', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE()
// act
#define FST_ACT 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('c', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()
// origin
#define FST_ORIGIN 7, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('g', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('n', 6)), \
	FST::NODE()
// var
#define FST_VAR 4, \
	FST::NODE(1, FST::RELATION('v', 1)), \
	FST::NODE(1, FST::RELATION('a', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE()
// set
#define FST_SET 4, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()
// run
#define FST_RUN 4, \
	FST::NODE(1, FST::RELATION('r', 1)), \
	FST::NODE(1, FST::RELATION('u', 2)), \
	FST::NODE(1, FST::RELATION('n', 3)), \
	FST::NODE()
// spin
#define FST_SPIN 5, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('p', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE()
// check
#define FST_CHECK 6, \
	FST::NODE(1, FST::RELATION('c', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('e', 3)), \
	FST::NODE(1, FST::RELATION('c', 4)), \
	FST::NODE(1, FST::RELATION('k', 5)), \
	FST::NODE()
// other
#define FST_OTHER 6, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('t', 2)), \
	FST::NODE(1, FST::RELATION('h', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('r', 5)), \
	FST::NODE()
// give
#define FST_GIVE 5, \
	FST::NODE(1, FST::RELATION('g', 1)), \
	FST::NODE(1, FST::RELATION('i', 2)), \
	FST::NODE(1, FST::RELATION('v', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// ask
#define FST_ASK 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('s', 2)), \
	FST::NODE(1, FST::RELATION('k', 3)), \
	FST::NODE()
// show
#define FST_SHOW 5, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('w', 4)), \
	FST::NODE()
// showline
#define FST_SHOWLINE 9, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('w', 4)), \
	FST::NODE(1, FST::RELATION('l', 5)), \
	FST::NODE(1, FST::RELATION('i', 6)), \
	FST::NODE(1, FST::RELATION('n', 7)), \
	FST::NODE(1, FST::RELATION('e', 8)), \
	FST::NODE()
// loop
#define FST_LOOP 5, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('p', 4)), \
	FST::NODE()
// from
#define FST_FROM 5, \
	FST::NODE(1, FST::RELATION('f', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('m', 4)), \
	FST::NODE()
// to
#define FST_TO 3, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE()
// choose
#define FST_CHOOSE 7, \
	FST::NODE(1, FST::RELATION('c', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('o', 4)), \
	FST::NODE(1, FST::RELATION('s', 5)), \
	FST::NODE(1, FST::RELATION('e', 6)), \
	FST::NODE()
// when
#define FST_WHEN 5, \
	FST::NODE(1, FST::RELATION('w', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('e', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE()

// ---------- логические литералы ----------
// true
#define FST_TRUE 5, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// false
#define FST_FALSE 6, \
	FST::NODE(1, FST::RELATION('f', 1)), \
	FST::NODE(1, FST::RELATION('a', 2)), \
	FST::NODE(1, FST::RELATION('l', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE()

// ---------- операции сравнения и логические операции ----------
// equal
#define FST_EQUAL 6, \
	FST::NODE(1, FST::RELATION('e', 1)), \
	FST::NODE(1, FST::RELATION('q', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('a', 4)), \
	FST::NODE(1, FST::RELATION('l', 5)), \
	FST::NODE()
// noteq
#define FST_NOTEQ 6, \
	FST::NODE(1, FST::RELATION('n', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('q', 5)), \
	FST::NODE()
// less
#define FST_LESS 5, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE()
// more
#define FST_MORE 5, \
	FST::NODE(1, FST::RELATION('m', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// lesseq
#define FST_LESSEQ 7, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('q', 6)), \
	FST::NODE()
// moreeq
#define FST_MOREEQ 7, \
	FST::NODE(1, FST::RELATION('m', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('q', 6)), \
	FST::NODE()
// and
#define FST_AND 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('n', 2)), \
	FST::NODE(1, FST::RELATION('d', 3)), \
	FST::NODE()
// or
#define FST_OR 3, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE()
// not
#define FST_NOT 4, \
	FST::NODE(1, FST::RELATION('n', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()

// ---------- закрывающие инструкции ----------
// </unit>
#define FST_ENDUNIT 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('t', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </act>
#define FST_ENDACT 7, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('a', 3)), \
	FST::NODE(1, FST::RELATION('c', 4)), \
	FST::NODE(1, FST::RELATION('t', 5)), \
	FST::NODE(1, FST::RELATION('>', 6)), \
	FST::NODE()
// </origin>
#define FST_ENDORIGIN 10, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('r', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('g', 6)), \
	FST::NODE(1, FST::RELATION('i', 7)), \
	FST::NODE(1, FST::RELATION('n', 8)), \
	FST::NODE(1, FST::RELATION('>', 9)), \
	FST::NODE()
// </spin>
#define FST_ENDSPIN 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('p', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('n', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </check>
#define FST_ENDCHECK 9, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('c', 3)), \
	FST::NODE(1, FST::RELATION('h', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('c', 6)), \
	FST::NODE(1, FST::RELATION('k', 7)), \
	FST::NODE(1, FST::RELATION('>', 8)), \
	FST::NODE()
// </loop>
#define FST_ENDLOOP 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('l', 3)), \
	FST::NODE(1, FST::RELATION('o', 4)), \
	FST::NODE(1, FST::RELATION('o', 5)), \
	FST::NODE(1, FST::RELATION('p', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </choose>
#define FST_ENDCHOOSE 10, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('c', 3)), \
	FST::NODE(1, FST::RELATION('h', 4)), \
	FST::NODE(1, FST::RELATION('o', 5)), \
	FST::NODE(1, FST::RELATION('o', 6)), \
	FST::NODE(1, FST::RELATION('s', 7)), \
	FST::NODE(1, FST::RELATION('e', 8)), \
	FST::NODE(1, FST::RELATION('>', 9)), \
	FST::NODE()

// ---------- идентификатор: буква { буква | цифра } ----------
// 0 --буква--> 1 или 2;  1 --буква|цифра--> 1 или 2;  2 — конечное состояние
#define FST_ID 3, \
	FST::NODE(52, LETTERS(1), LETTERS(2)), \
	FST::NODE(72, LETTERS(1), DIGITS(1), LETTERS(2), DIGITS(2)), \
	FST::NODE()

// ---------- целочисленный литерал: 0 | цифра1..9 { цифра } ----------
// 0 --'0'--> 2;  0 --1..9--> 1 или 2;  1 --0..9--> 1 или 2;  2 — конечное состояние
#define FST_INTLIT 3, \
	FST::NODE(19, FST::RELATION('0', 2), NZDIGITS(1), NZDIGITS(2)), \
	FST::NODE(20, DIGITS(1), DIGITS(2)), \
	FST::NODE()

// ---------- границы инструкции, разделители и знаки операций ----------
#define FST_TAGOPEN 2, FST::NODE(1, FST::RELATION('<', 1)), FST::NODE()
#define FST_TAGCLOSE 2, FST::NODE(1, FST::RELATION('>', 1)), FST::NODE()
#define FST_ASSIGN 2, FST::NODE(1, FST::RELATION('=', 1)), FST::NODE()
#define FST_COLON 2, FST::NODE(1, FST::RELATION(':', 1)), FST::NODE()
#define FST_COMMA 2, FST::NODE(1, FST::RELATION(',', 1)), FST::NODE()
#define FST_LEFTHESIS 2, FST::NODE(1, FST::RELATION('(', 1)), FST::NODE()
#define FST_RIGHTHESIS 2, FST::NODE(1, FST::RELATION(')', 1)), FST::NODE()
#define FST_LBRACKET 2, FST::NODE(1, FST::RELATION('[', 1)), FST::NODE()
#define FST_RBRACKET 2, FST::NODE(1, FST::RELATION(']', 1)), FST::NODE()
#define FST_PLUS 2, FST::NODE(1, FST::RELATION('+', 1)), FST::NODE()
#define FST_MINUS 2, FST::NODE(1, FST::RELATION('-', 1)), FST::NODE()
#define FST_STAR 2, FST::NODE(1, FST::RELATION('*', 1)), FST::NODE()
#define FST_DIRSLASH 2, FST::NODE(1, FST::RELATION('/', 1)), FST::NODE()
#define FST_REMAINDER 2, FST::NODE(1, FST::RELATION('%', 1)), FST::NODE()
```

### Lexer.h

```cpp
#pragma once
#include "stdafx.h"

namespace Lexer
{
	// Лексический анализ: по тексту из In строит таблицу лексем и таблицу идентификаторов.
	// Текст: перевод строки заменен на '|'.
	bool IsLibraryName ( const char* name );
	void Scan ( In::IN& in, LT::LexTable& lt, IT::IdTable& it );
}
```

### Lexer.cpp

```cpp
#include "stdafx.h"
#include "Graphs.h"

namespace Lexer
{
	static char EMPTY[] = "";

	// ---------------- конечные автоматы ----------------
	static FST::FST fDigit ( EMPTY, FST_DIGIT ), fLetter ( EMPTY, FST_LETTER ),
		fLogic ( EMPTY, FST_LOGIC ), fText ( EMPTY, FST_TEXT ),
		fUnit ( EMPTY, FST_UNIT ), fAct ( EMPTY, FST_ACT ),
		fOrigin ( EMPTY, FST_ORIGIN ), fVar ( EMPTY, FST_VAR ),
		fSet ( EMPTY, FST_SET ), fRun ( EMPTY, FST_RUN ),
		fSpin ( EMPTY, FST_SPIN ), fCheck ( EMPTY, FST_CHECK ),
		fOther ( EMPTY, FST_OTHER ), fGive ( EMPTY, FST_GIVE ),
		fAsk ( EMPTY, FST_ASK ), fShow ( EMPTY, FST_SHOW ),
		fShowline ( EMPTY, FST_SHOWLINE ), fLoop ( EMPTY, FST_LOOP ),
		fFrom ( EMPTY, FST_FROM ), fTo ( EMPTY, FST_TO ),
		fChoose ( EMPTY, FST_CHOOSE ), fWhen ( EMPTY, FST_WHEN ),
		fTrue ( EMPTY, FST_TRUE ), fFalse ( EMPTY, FST_FALSE ),
		fEqual ( EMPTY, FST_EQUAL ), fNoteq ( EMPTY, FST_NOTEQ ),
		fLess ( EMPTY, FST_LESS ), fMore ( EMPTY, FST_MORE ),
		fLesseq ( EMPTY, FST_LESSEQ ), fMoreeq ( EMPTY, FST_MOREEQ ),
		fAnd ( EMPTY, FST_AND ), fOr ( EMPTY, FST_OR ),
		fNot ( EMPTY, FST_NOT ),
		fEndUnit ( EMPTY, FST_ENDUNIT ), fEndAct ( EMPTY, FST_ENDACT ),
		fEndOrigin ( EMPTY, FST_ENDORIGIN ), fEndSpin ( EMPTY, FST_ENDSPIN ),
		fEndCheck ( EMPTY, FST_ENDCHECK ), fEndLoop ( EMPTY, FST_ENDLOOP ),
		fEndChoose ( EMPTY, FST_ENDCHOOSE ),
		fId ( EMPTY, FST_ID ), fIntLit ( EMPTY, FST_INTLIT ),
		fTagOpen ( EMPTY, FST_TAGOPEN ), fTagClose ( EMPTY, FST_TAGCLOSE ),
		fAssign ( EMPTY, FST_ASSIGN ), fColon ( EMPTY, FST_COLON ),
		fComma ( EMPTY, FST_COMMA ), fLeftHesis ( EMPTY, FST_LEFTHESIS ),
		fRightHesis ( EMPTY, FST_RIGHTHESIS ), fLBracket ( EMPTY, FST_LBRACKET ),
		fRBracket ( EMPTY, FST_RBRACKET ), fPlus ( EMPTY, FST_PLUS ),
		fMinus ( EMPTY, FST_MINUS ), fStar ( EMPTY, FST_STAR ),
		fDirSlash ( EMPTY, FST_DIRSLASH ), fRemainder ( EMPTY, FST_REMAINDER );

	struct Rule { FST::FST* fst; char lexema; int sub; };

	// ключевые слова (порядок важен: ключевые слова проверяются раньше идентификатора)
	static Rule WORDS[] = {
		{ &fDigit, LEX_TYPE, IT::DIGIT },   { &fLetter, LEX_TYPE, IT::LETTER },
		{ &fLogic, LEX_TYPE, IT::LOGIC },   { &fText, LEX_TYPE, IT::TEXT },
		{ &fUnit, LEX_UNIT, 0 },            { &fAct, LEX_ACT, 0 },
		{ &fOrigin, LEX_ORIGIN, 0 },        { &fVar, LEX_VAR, 0 },
		{ &fSet, LEX_SET, 0 },              { &fRun, LEX_RUN, 0 },
		{ &fSpin, LEX_SPIN, 0 },            { &fCheck, LEX_CHECK, 0 },
		{ &fOther, LEX_OTHER, 0 },          { &fGive, LEX_GIVE, 0 },
		{ &fAsk, LEX_ASK, 0 },              { &fShow, LEX_SHOW, 0 },
		{ &fShowline, LEX_SHOWLINE, 0 },    { &fLoop, LEX_LOOP, 0 },
		{ &fFrom, LEX_FROM, 0 },            { &fTo, LEX_TO, 0 },
		{ &fChoose, LEX_CHOOSE, 0 },        { &fWhen, LEX_WHEN, 0 },
		{ &fEqual, LEX_COMPARE, LT::OP_EQUAL },   { &fNoteq, LEX_COMPARE, LT::OP_NOTEQ },
		{ &fLess, LEX_COMPARE, LT::OP_LESS },     { &fMore, LEX_COMPARE, LT::OP_MORE },
		{ &fLesseq, LEX_COMPARE, LT::OP_LESSEQ }, { &fMoreeq, LEX_COMPARE, LT::OP_MOREEQ },
		{ &fAnd, LEX_LOGICOP, LT::OP_AND },       { &fOr, LEX_LOGICOP, LT::OP_OR },
		{ &fNot, LEX_NOT, 0 }
	};
	// закрывающие инструкции
	static Rule ENDS[] = {
		{ &fEndUnit, LEX_END_UNIT, 0 },     { &fEndAct, LEX_END_ACT, 0 },
		{ &fEndOrigin, LEX_END_ORIGIN, 0 }, { &fEndSpin, LEX_END_SPIN, 0 },
		{ &fEndCheck, LEX_END_CHECK, 0 },   { &fEndLoop, LEX_END_LOOP, 0 },
		{ &fEndChoose, LEX_END_CHOOSE, 0 }
	};
	// односимвольные лексемы: лексема совпадает с символом
	static Rule SYMBOLS[] = {
		{ &fTagOpen, LEX_TAGOPEN, 0 },      { &fTagClose, LEX_TAGCLOSE, 0 },
		{ &fAssign, LEX_ASSIGN, 0 },        { &fColon, LEX_COLON, 0 },
		{ &fComma, LEX_COMMA, 0 },          { &fLeftHesis, LEX_LEFTHESIS, 0 },
		{ &fRightHesis, LEX_RIGHTHESIS, 0 },{ &fLBracket, LEX_LBRACKET, 0 },
		{ &fRBracket, LEX_RBRACKET, 0 },    { &fPlus, LEX_PLUS, 0 },
		{ &fMinus, LEX_MINUS, 0 },          { &fStar, LEX_STAR, 0 },
		{ &fDirSlash, LEX_DIRSLASH, 0 },    { &fRemainder, LEX_REMAINDER, 0 }
	};

	static bool check ( FST::FST& fst, char* str )
	{
		fst.string = str;
		return FST::execute ( fst );
	}

	static const Rule* find ( Rule* rules, int count, char* str )
	{
		for ( int k = 0; k < count; k++ )
			if ( check ( *rules[k].fst, str ) ) return &rules[k];
		return nullptr;
	}

	// копирование имени длиной не больше ID_MAXSIZE (без strcpy – он запрещен проверками SDL)
	static void copyStr ( char* dst, const char* src )
	{
		int k = 0;
		while ( k < ID_MAXSIZE && src[k] != '\0' ) { dst[k] = src[k]; k++; }
		dst[k] = '\0';
	}

	// Сигнатура библиотечной функции, найденной в исходном тексте.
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

	bool IsLibraryName ( const char* name )
	{
		IT::IDDATATYPE type, first, second;
		int count;
		return librarySignature ( name, type, count, first, second );
	}

	// ---------------- вспомогательное ----------------
	static bool isLetter ( unsigned char c ) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
	static bool isDigit ( unsigned char c ) { return c >= '0' && c <= '9'; }

	enum TokenKind { END_TAG, WORD, INTEGER, QUOTED_LITERAL, SYMBOL };

	static TokenKind tokenKind ( unsigned char c, unsigned char next )
	{
		if ( c == '<' && next == '/' ) return END_TAG;
		if ( isLetter ( c ) ) return WORD;
		if ( isDigit ( c ) ) return INTEGER;
		if ( c == '\'' || c == '"' ) return QUOTED_LITERAL;
		return SYMBOL;
	}

	static bool literalChar ( unsigned char c, unsigned char quote )
	{
		return c != quote && c != IN_CODE_SEP &&
			((c >= 0x20 && c <= 0x7E) || (c >= 0x80 && c != 0x98));
	}

	// литерал уже есть в таблице? (одинаковые литералы хранятся один раз)
	static int findLiteral ( IT::IdTable& it, IT::IDDATATYPE type, int vint, const char* str, int len )
	{
		for ( int i = 0; i < it.size; i++ ) {
			IT::Entry& e = it.table[i];
			if ( e.idtype != IT::L || e.iddatatype != type ) continue;
			switch ( type ) {
			case IT::DIGIT:
			case IT::LOGIC:
				if ( e.value.vint == vint ) return i;
				break;
			default:
				if ( e.value.vstr.len == len && memcmp ( e.value.vstr.str, str, len ) == 0 )
					return i;
				break;
			}
		}
		return (int)TI_NULLIDX;
	}

	static void addLexema ( LT::LexTable& lt, char lexema, int line, int pos, int idx = (int)LT_TI_NULLIDX, int sub = 0 )
	{
		LT::Entry e;
		e.lexema[0] = lexema;
		e.sn = line;
		e.pos = pos;
		e.idxTI = idx;
		e.sub = sub;
		LT::Add ( lt, e );
	}

	// ---------------- лексический анализ ----------------
	void Scan ( In::IN& in, LT::LexTable& lt, IT::IdTable& it )
	{
		unsigned char* text = in.text;
		int size = in.size;
		char buf[TI_STR_MAXSIZE + 64];

		char scope[ID_MAXSIZE + 1] = "";   // текущая область видимости
		int  curSub = -1;                  // строка ТИ текущей подпрограммы
		bool inHeader = false;             // внутри заголовка unit/act (до >)
		int  pendingVar = -1;              // только что объявленная переменная (может стать массивом)
		int  pendingSize = -1;             // массив, для которого ждем размер

		int i = 0, line = 1, lineStart = 0;
		while ( i < size ) {
			unsigned char c = text[i];
			int pos = i - lineStart + 1;

			if ( c == IN_CODE_SEP ) { line++; i++; lineStart = i; continue; }   // конец строки
			if ( c == ' ' ) { i++; continue; }                                    // пробел

			// комментарий // до конца строки
			if ( c == '/' && i + 1 < size && text[i + 1] == '/' ) {
				while ( i < size && text[i] != IN_CODE_SEP ) i++;
				continue;
			}

			int lexBefore = lt.size;

			unsigned char next = i + 1 < size ? text[i + 1] : 0;
			switch ( tokenKind ( c, next ) ) {
			// ---- закрывающая инструкция </имя> ----
			case END_TAG: {
				int j = i + 2, len = 2;
				buf[0] = '<'; buf[1] = '/';
				while ( j < size && isLetter ( text[j] ) && len < 60 ) buf[len++] = (char)text[j++];
				if ( j < size && text[j] == '>' ) { buf[len++] = '>'; j++; }
				buf[len] = '\0';
				const Rule* r = find ( ENDS, sizeof ( ENDS ) / sizeof ( Rule ), buf );
				if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );
				addLexema ( lt, r->lexema, line, pos );
				if ( r->lexema == LEX_END_UNIT || r->lexema == LEX_END_ACT || r->lexema == LEX_END_ORIGIN ) {
					scope[0] = '\0';
					curSub = -1;
				}
				i = j;
				break;
			}
			// ---- слово: ключевое слово или идентификатор ----
			case WORD: {
				int j = i, len = 0;
				while ( j < size && (isLetter ( text[j] ) || isDigit ( text[j] )) ) {
					if ( len < 60 ) buf[len] = (char)text[j];
					len++; j++;
				}
				buf[len < 60 ? len : 60] = '\0';
				i = j;

				const Rule* r = find ( WORDS, sizeof ( WORDS ) / sizeof ( Rule ), buf );
				if ( r ) {
					addLexema ( lt, r->lexema, line, pos, (int)LT_TI_NULLIDX, r->sub );
					if ( r->lexema == LEX_ORIGIN && lt.size >= 2 && lt.table[lt.size - 2].lexema[0] == LEX_TAGOPEN ) {
						copyStr ( scope, TI_SCOPE_ORIGIN );
						curSub = -1;
					}
					break;
				}
				bool isTrue = check ( fTrue, buf );
				if ( isTrue || check ( fFalse, buf ) ) {
					int v = isTrue ? 1 : 0;
					int idx = findLiteral ( it, IT::LOGIC, v, nullptr, 0 );
					if ( idx == (int)TI_NULLIDX ) {
						IT::Entry e = IT::NewEntry ( );
						e.idtype = IT::L;
						e.iddatatype = IT::LOGIC;
						e.value.vint = v;
						e.idxfirstLE = lt.size;
						idx = IT::Add ( it, e );
					}
					addLexema ( lt, LEX_LITERAL, line, pos, idx );
					break;
				}
				if ( !check ( fId, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );
				if ( len > ID_MAXSIZE ) throw ERROR_THROW_IN ( 123, line, pos );

				int n = lt.size;
				char l1 = n >= 1 ? lt.table[n - 1].lexema[0] : 0;
				char l2 = n >= 2 ? lt.table[n - 2].lexema[0] : 0;
				IT::IDDATATYPE type = (l1 == LEX_TYPE) ? (IT::IDDATATYPE)lt.table[n - 1].sub : IT::NODEF;
				int idx;

				char declaration = 0;
				switch ( l1 ) {
				case LEX_ACT:
					declaration = LEX_ACT;
					break;
				case LEX_TYPE:
					if ( l2 == LEX_UNIT ) declaration = LEX_UNIT;
					if ( declaration == 0 && inHeader ) declaration = LEX_TYPE;
					if ( declaration == 0 && l2 == LEX_VAR ) declaration = LEX_VAR;
					break;
				}

				switch ( declaration ) {
				case LEX_UNIT: {                                  // <unit тип ИМЯ
					IT::Entry e = IT::NewEntry ( );
					copyStr ( e.id, buf );
					e.idtype = IT::F;
					e.iddatatype = type;
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
					copyStr ( scope, buf );
					curSub = idx;
					inHeader = true;
					break;
				}
				case LEX_ACT: {                                   // <act ИМЯ
					IT::Entry e = IT::NewEntry ( );
					copyStr ( e.id, buf );
					e.idtype = IT::R;
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
					copyStr ( scope, buf );
					curSub = idx;
					inHeader = true;
					break;
				}
				case LEX_TYPE: {                                  // параметр: тип ИМЯ
					IT::Entry e = IT::NewEntry ( );
					copyStr ( e.id, buf );
					copyStr ( e.scope, scope );
					e.idtype = IT::P;
					e.iddatatype = type;
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
					if ( curSub >= 0 ) {
						IT::Entry& f = it.table[curSub];
						if ( f.nparams < TI_MAX_PARAMS ) f.ptype[f.nparams] = type;
						f.nparams++;
					}
					break;
				}
				case LEX_VAR: {                                   // <var тип ИМЯ
					IT::Entry e = IT::NewEntry ( );
					copyStr ( e.id, buf );
					copyStr ( e.scope, scope );
					e.idtype = IT::V;
					e.iddatatype = type;
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
					pendingVar = idx;
					break;
				}
				default: {                                        // использование имени
					idx = IT::IsId ( it, buf, scope );                // в своей области
					if ( idx == (int)TI_NULLIDX )
						idx = IT::IsId ( it, buf, "" );               // среди подпрограмм
					if ( idx == (int)TI_NULLIDX ) {
						IT::Entry e = IT::NewEntry ( );
						copyStr ( e.id, buf );
						e.idxfirstLE = lt.size;
						if ( librarySignature ( buf, e.iddatatype, e.nparams, e.ptype[0], e.ptype[1] ) ) {
							e.idtype = IT::F;
							e.lib = true;
						}
						else {
							copyStr ( e.scope, scope );
							e.idtype = IT::N;
						}
						idx = IT::Add ( it, e );
					}
					break;
				}
				}
				addLexema ( lt, LEX_ID, line, pos, idx );
				break;
			}
			// ---- целочисленный литерал ----
			case INTEGER: {
				int j = i, len = 0;
				bool onlyDigits = true;
				while ( j < size && (isDigit ( text[j] ) || isLetter ( text[j] )) ) {
					if ( !isDigit ( text[j] ) ) onlyDigits = false;
					if ( len < 60 ) buf[len] = (char)text[j];
					len++; j++;
				}
				buf[len < 60 ? len : 60] = '\0';
				if ( !onlyDigits ) throw ERROR_THROW_IN ( 122, line, pos );
				if ( len > 1 && buf[0] == '0' ) throw ERROR_THROW_IN ( 129, line, pos );
				if ( len > 10 || (len == 10 && strcmp ( buf, "2147483647" ) > 0) ) throw ERROR_THROW_IN ( 128, line, pos );
				if ( !check ( fIntLit, buf ) ) throw ERROR_THROW_IN ( 122, line, pos );

				int v = atoi ( buf );
				int idx = findLiteral ( it, IT::DIGIT, v, nullptr, 0 );
				if ( idx == (int)TI_NULLIDX ) {
					IT::Entry e = IT::NewEntry ( );
					e.idtype = IT::L;
					e.iddatatype = IT::DIGIT;
					e.value.vint = v;
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
				}
				if ( pendingSize >= 0 )                                  // <var тип имя [РАЗМЕР]
				{
					it.table[pendingSize].arrsize = v;
					pendingSize = -1;
				}
				addLexema ( lt, LEX_LITERAL, line, pos, idx );
				i = j;
				break;
			}
			// ---- символьный литерал 'x' и строковый литерал "..." ----
			case QUOTED_LITERAL: {
				IT::IDDATATYPE type = (c == '\'') ? IT::LETTER : IT::TEXT;
				int j = i + 1;
				while ( j < size && text[j] != c && text[j] != IN_CODE_SEP ) j++;
				if ( j >= size || text[j] != c )                         // нет закрывающей кавычки в строке
					throw ERROR_THROW_IN ( type == IT::LETTER ? 124 : 125, line, pos );
				int len = j - i - 1;                                   // длина без кавычек
				if ( type == IT::LETTER && len != 1 ) throw ERROR_THROW_IN ( 126, line, pos );
				if ( type == IT::TEXT && len > TI_STR_MAXSIZE ) throw ERROR_THROW_IN ( 127, line, pos );

				for ( int k = i + 1; k < j; k++ )
					if ( !literalChar ( text[k], c ) ) throw ERROR_THROW_IN ( 122, line, pos );

				const char* body = (const char*)(text + i + 1);
				int idx = findLiteral ( it, type, 0, body, len );
				if ( idx == (int)TI_NULLIDX ) {
					IT::Entry e = IT::NewEntry ( );
					e.idtype = IT::L;
					e.iddatatype = type;
					e.value.vstr.len = (unsigned char)len;
					memcpy ( e.value.vstr.str, body, len );
					e.value.vstr.str[len] = '\0';
					e.idxfirstLE = lt.size;
					idx = IT::Add ( it, e );
				}
				addLexema ( lt, LEX_LITERAL, line, pos, idx );
				i = j + 1;
				break;
			}
			// ---- односимвольные лексемы ----
			case SYMBOL: {
				buf[0] = (char)c; buf[1] = '\0';
				const Rule* r = find ( SYMBOLS, sizeof ( SYMBOLS ) / sizeof ( Rule ), buf );
				if ( !r ) throw ERROR_THROW_IN ( 122, line, pos );          // например, русская буква вне литерала
				addLexema ( lt, r->lexema, line, pos );
				switch ( r->lexema ) {
				case LEX_TAGCLOSE:
				    inHeader = false;
				    break;
				case LEX_LBRACKET:
				    if ( pendingVar >= 0 && lt.size >= 2 &&
				         lt.table[lt.size - 2].idxTI == pendingVar ) {
				        it.table[pendingVar].idtype = IT::A;
				        pendingSize = pendingVar;
				    }
				    break;
				default:
				    break;
				}
				i++;
				break;
			}
			}

			// «ожидания» живут ровно одну лексему:
			// после имени в <var тип имя ждем [, после [ ждем размер
			if ( lt.size > lexBefore ) {
				char last = lt.table[lt.size - 1].lexema[0];
				if ( last != LEX_ID && last != LEX_LBRACKET ) pendingVar = -1;
				if ( last != LEX_LBRACKET ) pendingSize = -1;
			}
		}
	}
}
```
