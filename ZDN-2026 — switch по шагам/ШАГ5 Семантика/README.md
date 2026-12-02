# ШАГ5 Семантика

Записка, раздел 5. В Semantic.cpp предлагаем выбирать ветку по коду сравнения, типу лексемы или виду идентификатора.

## Файлы шага

[Semantic.h](Semantic.h) · [Semantic.cpp](Semantic.cpp)

## Как устроен код

### Semantic::comparison — действие по коду сравнения

```cpp
switch ( op ) {
case LT::OP_EQUAL:
case LT::OP_NOTEQ:
    if ( v.type != r.type ) error ( 310, k );
    break;
default:
    if ( v.type != IT::DIGIT || r.type != IT::DIGIT ) error ( 308, k );
    break;
}
```

После блока присваиваем результату тип logic. Проверку повторного сравнения с кодом 334 оставляем после него.

### Semantic::Analyze — закрывающие лексемы

Этот блок находится внутри существующего if (c != LEX_TAGOPEN). Продвижение позиции выполняется один раз после switch.

```cpp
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
```

### Semantic::Analyze — допустимая цель set или ask

```cpp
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
```

Проверка IT::N остаётся перед обходом loop, как в исходнике. Этот switch выполняется после проверки счётчика. Для var условие о наличии присваивания проверяет соседнюю лексему, а проверка массива — тип записи ТИ.

### Semantic::primary — выбор вида первичного выражения

Первая развилка выбирает между литералом, скобками и именем. В первых двух ветках функция возвращает результат. Ветка default передаёт имя в существующий switch (e.idtype). Порядок действий с pos сохраняется.

```cpp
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

IT::Entry& e = id ( k );
char next = lex ( k + 1 );
// Далее существующий switch (e.idtype).
```

## Для чего нужна каждая функция

ТЛ — таблица лексем, ТИ — таблица идентификаторов. `lt` и `it` указывают на них. `pos` — индекс лексемы, которую анализатор ещё должен обработать. Функции разбора выражений читают лексемы с этой позиции, передвигают `pos` и возвращают `Value`. В `Value` хранятся тип результата, признак целого литерала и его число, когда оно известно из записи литерала.

### Доступ к таблицам и сообщения об ошибках

| Функция | Что делает |
|---|---|
| `lex(k)` | Возвращает код лексемы в позиции `k`. При достижении конца ТЛ возвращает `$`. `pos` при этом не меняется. |
| `id(k)` | Берёт `idxTI` из строки `k` таблицы лексем и возвращает ссылку на соответствующую запись ТИ. Вызывается для лексемы, у которой есть запись в ТИ, например имени или литерала. |
| `error(code, k)` | Берёт координаты из лексемы `k` и выбрасывает ошибку `code`. Если `k` за концом непустой ТЛ, использует последнюю лексему. `[[noreturn]]` означает, что после вызова выполнение в этом месте не продолжится. |
| `make(type)` | Создаёт `Value` заданного типа. Ставит `isLiteral = false` и `literal = 0`. В `primary` эти поля уточняются для целого литерала. |
| `skipTo(k, lexema)` | Ищет, начиная с `k`, ближайшую лексему с указанным кодом. Возвращает индекс после неё. Например, по `LEX_TAGCLOSE` можно перейти за `>`. Вызывающий код присваивает возвращённый индекс переменной `pos`, когда нужно передвинуть разбор. |

### Проверки объявлений, индексов и вызовов

| Функция | Что делает |
|---|---|
| `redeclared(idx)` | Проверяет имя переменной, массива или параметра. `idx` — строка ТИ с новым объявлением. Возвращает `true`, если это имя библиотечной функции или подпрограммы либо если такое имя уже встречалось в той же области видимости. Вызывающая ветка выдаёт 302. |
| `redefined(idx)` | Проверяет имя объявляемой функции или процедуры. Ищет совпадение с библиотечным именем или с более ранней записью подпрограммы. При `true` вызывающая ветка выдаёт 303. |
| `checkIndex(arr)` | Проверяет индекс массива. `arr` — запись массива в ТИ, `pos` указывает на начало индекса после `[`. Проверяет тип `digit` и известную верхнюю границу для литерала. Коды 321 и 322. После успеха переходит за `]`. |
| `checkCall(k)` | Проверяет вызов функции или процедуры. `k` — позиция имени, `pos` — первый аргумент или закрывающая скобка. `n` считает аргументы, `a` запоминает начало текущего аргумента для диагностики. Типы сверяются с `ptype`, число аргументов — с `nparams`. Для `size` требуется имя массива целиком. Коды 314 и 315. После успеха `pos` указывает за `)`. |

### Разбор выражений по приоритету

Каждый уровень вызывает следующий, чтобы сначала обработать более сильную операцию. Если операции своего уровня нет, функция возвращает тип, который получила от следующей.

| Функция | Что делает |
|---|---|
| `primary()` | Разбирает самый простой операнд. Первый `switch` различает литерал, выражение в скобках и имя. Второй `switch` для имени различает функцию, процедуру, массив, переменную, параметр и необъявленное имя. Например, для функции вызывается `checkCall`, для элемента массива — `checkIndex`. |
| `unary()` | Обрабатывает `not`. При повторном `not` вызывает себя для следующего операнда. Ожидает `logic`, возвращает `logic` или выдаёт 309. Если `not` отсутствует, передаёт разбор в `primary()`. |
| `multiplicative()` | Разбирает `*`, `/` и `%`. `v` — левая часть, `r` — правый операнд, `k` — позиция операции. Оба операнда должны быть `digit`. Код 307 означает неправильный тип, 317 — деление или остаток с нулевым литералом справа. |
| `additive()` | Разбирает `+` и `-`. Операнды получает через `multiplicative()`, поэтому умножение и деление обрабатываются раньше. Возвращает `digit` для корректной операции, при неверных типах выдаёт 307. |
| `comparison()` | Проверяет сравнение. В `op` хранится подвид лексемы: `equal` и `noteq` требуют одинаковых типов, сравнения порядка требуют два `digit`. Результат сравнения имеет тип `logic`. Коды 308, 310 и 334. Последний означает второе сравнение подряд без скобок. |
| `conjunction()` | Разбирает `and` после сравнений. Оба операнда должны быть `logic`. При успехе результат `logic`, при неподходящем типе — 309. |
| `expression()` | Точка входа для любого выражения. Разбирает `or`, а части выражения получает через `conjunction()`, поэтому `and` имеет более высокий приоритет. Для `or` требует два `logic` и возвращает `logic`. Объявление этой функции выше по файлу позволяет вызвать её из разбора скобок, аргументов и индексов. |

### Главный проход

`Analyze(lextable, idtable)` сохраняет адреса таблиц, ставит `pos = 0` и проходит по инструкциям после успешного синтаксического анализа. Функция возвращает управление при успехе. Первая ошибка останавливает проход через `error` или `throw`.

- `origins` считает блоки `origin`.
- `func` хранит индекс текущей функции. `hasGive` показывает, встретился ли в её теле хотя бы один `give`.
- `loops` хранит индексы счётчиков активных циклов, `nloops` — количество таких циклов. Это позволяет проверить изменение счётчика через `set` или `ask` даже во вложенном цикле.
- `chooses` хранит открытые операторы выбора, `nchooses` — их количество. Для каждого `choose` запоминаются тип выражения, число веток `nwhen` и индексы литералов `when`.

Например, при проверке `max(a,b) + 1` функция `primary()` распознаёт вызов `max`. `checkCall()` проверяет два аргумента по ТИ. Результат вызова имеет тип `digit`, поэтому `additive()` может проверить сложение с `1`. Значение суммы на этом этапе не вычисляется.

## Как проверить шаг

Сравнить результаты для равенства разных типов, сравнения порядка с недопустимым типом, индексации обычной переменной и закрытия функции без give.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта.

### Semantic.h

```cpp
#pragma once
#include "LT.h"
#include "IT.h"

namespace Semantic                      // семантический анализатор
{
	// проверяет программу по таблицам лексем и идентификаторов;
	// при первой ошибке – throw ERROR_THROW_IN(код 300–334, строка, позиция)
	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable );
}
```

### Semantic.cpp

```cpp
#include "stdafx.h"
#include "Semantic.h"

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

	static bool redeclared ( int idx )
	{
		IT::Entry& e = it->table[idx];
		if ( Lexer::IsLibraryName ( e.id ) ) return true;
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
		if ( Lexer::IsLibraryName ( e.id ) ) return true;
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

	// ---------------- инструкции ----------------
	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable )
	{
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
```
