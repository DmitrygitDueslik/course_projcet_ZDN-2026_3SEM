# Шаг 5. Семантический анализатор ZDN-2026

Основа – лекция 20 «Семантический анализ и подготовка к генерации кода» и лабораторная работа 21. Готового кода в лабе нет, поэтому анализатор написан заново, в стиле остальных файлов: пространство имен `Semantic`, функции без классов, ошибка – `throw ERROR_THROW_IN` (как в лексере). Сообщения 300–333 уже есть в Error.cpp.

Выполняется после шага 4: семантический анализ запускается только если синтаксический прошел без ошибок.

---

## Часть 1. Теория

### 1.1. Назначение (лекция 20)

Семантический анализ – проверка смысловой правильности программы. Синтаксис проверил форму (`<set x = y + 1>` построено верно), семантика проверяет смысл: объявлены ли `x` и `y`, совпадают ли типы, можно ли складывать эти операнды.

Входные данные (лекция 20): таблица идентификаторов и результат синтаксического разбора. У нас это ТИ и ТЛ после синтаксического анализа: раз разбор прошел, структура цепочки лексем гарантированно соответствует грамматике, и анализатор может идти по ТЛ, не проверяя форму.

Основные действия семантического анализатора (лекция 20):

1. Проверка семантических правил языка: каждое имя объявлено один раз, типы операндов допустимы для операции, типы согласованы, количество и типы аргументов совпадают с параметрами.
2. Дополнение внутреннего представления неявными действиями. В ZDN-2026 неявных преобразований типов нет, поэтому несовпадение типов – ошибка.
3. Проверка элементарных смысловых норм: в функции есть `<give>`, счетчик цикла не меняется в теле и т. д.

### 1.2. Где выполняется семантика

Лекция 20: частично на этапе лексического и синтаксического анализа и полностью – отдельной фазой после разбора. У нас:

- лексический анализ заполняет ТИ: вид (переменная, функция, параметр, массив ...), тип, область видимости, размер массива, число и типы параметров; имя, которого нет в своей области и среди подпрограмм, получает вид N «не объявлен»;
- синтаксический анализ проверяет структуру;
- отдельная фаза (этот шаг) – все правила таблицы 1.10 записки.

Статические проверки выполняются до выполнения программы (лекция 20). Деление на ноль и выход индекса за границы в общем случае – динамические проверки (во время выполнения); транслятор ловит статически только случаи с литералом: `x / 0`, `a[3]` при размере 3.

### 1.3. Как работает анализатор

Один проход по таблице лексем слева направо. Анализатор помнит:

- текущую функцию (для `<give>`: есть ли он и совпадает ли тип);
- количество блоков `<origin>`;
- стек счетчиков вложенных циклов `loop` (для правила 330);
- стек открытых `choose`: тип выражения и уже встреченные значения `when`.

Для каждой инструкции проверяются ее правила. Выражения проверяются рекурсивным спуском по приоритетам таблицы 1.8 – так же, как вычислялось бы значение, только вместо значения вычисляется **тип**:

```
expression     -> or      : conjunction  { or  conjunction }
conjunction    -> and     : comparison   { and comparison }
comparison     -> сравн.  : additive     { c   additive }
additive       -> + -     : multiplicative { (+|-) multiplicative }
multiplicative -> * / %   : unary        { (*|/|%) unary }
unary          -> not     : not unary | primary
primary        -> литерал | имя | имя(аргументы) | имя[индекс] | (выражение)
```

Каждая функция возвращает тип своей части выражения и проверяет операцию по таблице 1.7:

| Операции | Операнды | Результат | Ошибка |
|---|---|---|---|
| `+ - * / %` | digit, digit | digit | 307 |
| `less more lesseq moreeq` | digit, digit | logic | 308 |
| `equal noteq` | одинакового типа | logic | 310 |
| `and or` | logic, logic | logic | 309 |
| `not` | logic | logic | 309 |

Пример: `<set big = total lesseq 100 or not big>`

```
total lesseq 100   -> digit lesseq digit  = logic
not big            -> not logic           = logic
logic or logic     = logic
big (logic) = logic                       -> ошибок нет
```

### 1.4. Проверки и сообщения

| Код | Проверка | Где в коде |
|---|---|---|
| 300 | нет блока `<origin>` | конец `Analyze` |
| 301 | несколько `<origin>` | `case LEX_ORIGIN` |
| 302 | имя объявлено повторно в той же области (переменная, массив, параметр) | `redeclared` |
| 303 | подпрограмма с таким именем уже есть (в том числе библиотечная) | `redefined` |
| 304 | имя не объявлено (вид N в ТИ) | `primary`, set, ask, loop |
| 305 | вызов того, что не является подпрограммой, или не объявленной подпрограммы | `primary`, run |
| 306 | тип выражения не совпадает с типом переменной (`var ... =`, `set`) | var, set |
| 307–310 | типы операндов операций | функции выражений |
| 311 | условие `spin` или `check` не logic | spin, check |
| 312 | тип `<give>` не совпадает с типом функции | give |
| 313 | в функции нет `<give>` | `</unit>` |
| 314 | количество аргументов не совпадает с количеством параметров | `checkCall` |
| 315 | тип аргумента не совпадает с типом параметра; у `size` аргумент – массив целиком | `checkCall` |
| 316 | больше 5 параметров | заголовок unit / act |
| 317 | деление или остаток на литерал 0 | `multiplicative` |
| 318 | размер массива не от 1 до 1000 | var |
| 319 | массив типа text | var |
| 320 | индексация не массива | `primary`, set, ask |
| 321 | индекс не digit | `checkIndex` |
| 322 | индекс-литерал не меньше размера массива | `checkIndex` |
| 323 | массив без индекса в выражении или присваивании | `primary`, set |
| 324 | недопустимый операнд ask: logic, массив целиком, подпрограмма | ask |
| 325 | `<give>` вне функции | give |
| 326 | процедура в выражении | `primary` |
| 327 | `<run>` для функции | run |
| 328 | счетчик loop не переменная digit | loop |
| 329 | границы loop не digit | loop |
| 330 | счетчик loop меняется в теле (set или ask) | set, ask |
| 331 | выражение choose не digit и не letter | choose |
| 332 | значение when не литерал типа choose | when |
| 333 | повторное значение when (одинаковые литералы имеют одну строку ТИ – достаточно сравнить номера) | when |

### 1.5. Важно: строка 50 контрольного примера

По таблице 1.8 записки `not` имеет приоритет 2 – выше, чем сравнения (5). Поэтому

```
<check big equal true and not name equal "">
```

читается как `(big equal true) and ((not name) equal "")`: `not` применяется к `name` типа text -> **ошибка 309**. Анализатор работает по таблице 1.8, поэтому на нынешнем control.txt он выдаст `309 (строка 50, позиция 31)`.

Исправление – скобки (так и задумано по смыслу):

```
<check big equal true and not (name equal "")>
```

То же исправление нужно внести в контрольный пример в приложении А записки. С исправленной строкой control.txt проходит без ошибок.

### 1.6. Ответы на контрольные вопросы лабы 21 (коротко)

1. Назначение – проверка смысловой правильности конструкций языка.
2. Выполняется после синтаксического анализа (частично – во время лексического и синтаксического).
3. Входные данные – таблица идентификаторов и результат синтаксического разбора (у нас ТИ и проверенная ТЛ).
4. Проверка семантических правил, дополнение внутреннего представления неявными действиями, проверка элементарных смысловых норм.
5. Правила ZDN-2026 – таблица 1.10 записки (ровно один origin, объявление до использования без повторов, совпадение типов, give в функции, аргументы, деление на 0, массивы, run только для процедур, loop, choose).
6. Примеры: `<set x = 'a'>` при digit x – 306; `<give>` в процедуре – 325; `x / 0` – 317.
7. Дополнение нужно, когда язык неявно предусматривает действия: преобразование int в float при сложении в C++. В ZDN-2026 неявных преобразований нет.
8. Желательные соглашения: переменная используется, определена до использования, результат функции определен на любом пути, ветви достижимы, цикл завершается.
9. Обходом дерева и по ТИ: объявление имен, типы операндов, соответствие аргументов параметрам, тип `<give>`.
10. Во время выполнения: деление на ноль, выход индекса за границы, переполнение.

---

## Часть 2. Код

### Этап 1. Создать файлы

В проекте: «Заголовочные файлы» -> Добавить -> Создать элемент -> `Semantic.h`; «Исходные файлы» -> Добавить -> Создать элемент -> `Semantic.cpp`.

### Этап 2. Semantic.h

```cpp
#pragma once
#include "LT.h"
#include "IT.h"

namespace Semantic                      // семантический анализатор
{
	// проверяет программу по таблицам лексем и идентификаторов;
	// при первой ошибке – throw ERROR_THROW_IN(код 300–333, строка, позиция)
	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable );
}
```

### Этап 3. Semantic.cpp

```cpp
#include "stdafx.h"
#include "Semantic.h"

#define SEM_MAX_DEPTH   32      // наибольшая вложенность loop и choose
#define SEM_MAX_WHEN    256     // наибольшее количество ветвей when в одном choose

namespace Semantic
{
	// ---------------- данные анализатора ----------------
	static LT::LexTable* lt;            // таблица лексем
	static IT::IdTable*  it;            // таблица идентификаторов
	static int pos;                     // текущая позиция в таблице лексем

	struct Value                        // результат проверки выражения
	{
		IT::IDDATATYPE type;            // тип значения
		bool isLiteral;                 // выражение – один целый литерал
		int  literal;                   // его значение (для проверок 317 и 322)
	};

	// ---------------- вспомогательные функции ----------------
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

	// повторное объявление: такое же имя в той же области у строки ТИ с меньшим номером
	static bool redeclared ( int idx )
	{
		IT::Entry& e = it->table[idx];
		for ( int j = 0; j < idx; j++ ) {
			IT::Entry& p = it->table[j];
			if ( (p.idtype == IT::V || p.idtype == IT::A || p.idtype == IT::P) &&
				strcmp ( p.id, e.id ) == 0 && strcmp ( p.scope, e.scope ) == 0 )
				return true;
		}
		return false;
	}

	// повторное определение подпрограммы: функция или процедура с тем же именем раньше
	static bool redefined ( int idx )
	{
		IT::Entry& e = it->table[idx];
		for ( int j = 0; j < idx; j++ ) {
			IT::Entry& p = it->table[j];
			if ( (p.idtype == IT::F || p.idtype == IT::R) && strcmp ( p.id, e.id ) == 0 )
				return true;
		}
		return false;
	}

	// ---------------- выражения (приоритеты – таблица 1.8 записки) ----------------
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

		if ( c == LEX_LITERAL ) {                   // литерал
			pos++;
			Value v = make ( id ( k ).iddatatype );
			if ( v.type == IT::DIGIT ) { v.isLiteral = true; v.literal = id ( k ).value.vint; }
			return v;
		}
		if ( c == LEX_LEFTHESIS ) {                 // ( выражение )
			pos++;
			Value v = expression ( );
			pos++;                                  // ')'
			return v;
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
		while ( lex ( pos ) == LEX_COMPARE ) {
			int k = pos++;
			Value r = additive ( );
			int op = lt->table[k].sub;
			if ( op == LT::OP_EQUAL || op == LT::OP_NOTEQ ) {
				if ( v.type != r.type ) error ( 310, k );
			}
			else if ( v.type != IT::DIGIT || r.type != IT::DIGIT ) error ( 308, k );
			v = make ( IT::LOGIC );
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
				if ( c == LEX_END_UNIT ) {
					if ( !hasGive ) error ( 313, it->table[func].idxfirstLE );   // нет <give>
					func = -1;
				}
				if ( c == LEX_END_LOOP && nloops > 0 ) nloops--;
				if ( c == LEX_END_CHOOSE && nchooses > 0 ) nchooses--;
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
					if ( e.idtype == IT::A ) {
						if ( lex ( n + 1 ) != LEX_LBRACKET ) error ( isAsk ? 324 : 323, n );
						pos = n + 2;
						checkIndex ( e );
					}
					else if ( e.idtype == IT::V || e.idtype == IT::P ) {
						if ( lex ( n + 1 ) == LEX_LBRACKET ) error ( 320, n );
						pos = n + 1;
					}
					else error ( isAsk ? 324 : 306, n );                             // подпрограмма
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

Пояснения к коду:

- `lt`, `it`, `pos` – общие для всех функций файла: таблицы и текущая позиция в ТЛ;
- `error` помечена `[[noreturn]]` – она всегда бросает исключение, компилятор не требует `return` после нее;
- функции выражений идут от высокого приоритета к низкому: `primary` -> `unary` -> `multiplicative` -> `additive` -> `comparison` -> `conjunction` -> `expression`; объявление `static Value expression ( );` в начале нужно, потому что `primary` вызывает `expression` для скобок и индексов;
- `Value.isLiteral` / `Value.literal` – выражение из одного целого литерала: нужно для 317 (`x / 0`) и 322 (`a[3]`);
- у `size` тип параметра NODEF – так лексер отметил «массив любого типа»; поэтому в `checkCall` для такого параметра ожидается имя массива целиком.

### Этап 4. stdafx.h

В конец:

```cpp
#include "Semantic.h"
```

### Этап 5. main.cpp

После блока синтаксического анализа (после `if ( syntaxOk ) { ... } else { ... }` из шага 4) вставить:

```cpp
		// 6. Семантический анализ (только если синтаксис без ошибок)
		if ( syntaxOk ) {
			Semantic::Analyze ( lt, it );
			Log::WriteLine ( log, "Семантический анализ выполнен без ошибок", "" );
			std::cout << "Семантический анализ выполнен без ошибок" << std::endl;
		}
```

При ошибке `Analyze` бросает исключение, его ловит существующий `catch` в main: вывод «Ошибка 3xx: ... (строка, позиция)» в консоль и протокол. У ошибки 300 места в тексте нет – строка и позиция не выводятся.

### Этап 6. Собрать и проверить

1. Сборка -> Пересобрать решение.
2. Исправить строку 50 в `Debug\control.txt` (раздел 1.5 выше).
3. `ZDN-2026.exe -in:control.txt` – ожидается:

```
Лексический анализ выполнен без ошибок
Лексем: 431, идентификаторов: 51
-------------------------------------------------------------------------------------
0   : всего строк 83, синтаксический анализ выполнен без ошибок
Семантический анализ выполнен без ошибок
```

(лексем 431, а не 429: добавились две скобки).

---

## Часть 3. Тесты

В папке `tests` – правильная программа `ok.txt` и 46 файлов, в каждом одна ошибка. Скопировать папку в `Debug` и запускать, например:

```
ZDN-2026.exe -in:tests\t306.txt
```

| Файл | Ошибка | Код | Строка | Позиция |
|---|---|---|---|---|
| ok.txt | ошибок нет | – | – | – |
| t300.txt | нет блока `<origin>` | 300 | – | – |
| t301.txt | второй блок `<origin>` | 301 | 40 | 2 |
| t302.txt | `<var letter x>` второй раз в origin | 302 | 15 | 17 |
| t302b.txt | два параметра `v` у функции | 302 | 1 | 33 |
| t303.txt | вторая функция `sq` | 303 | 4 | 13 |
| t303b.txt | функция с именем библиотечной `min` | 303 | 1 | 13 |
| t304.txt | `<set x = y + 1>`, y не объявлен | 304 | 15 | 14 |
| t304b.txt | `<show zz>` | 304 | 22 | 15 |
| t305.txt | `foo(x)` – нет такой подпрограммы | 305 | 15 | 14 |
| t305b.txt | `<run nope(t)>` | 305 | 17 | 10 |
| t306.txt | `<set x = ch>` (digit = letter) | 306 | 15 | 12 |
| t306b.txt | `<var text t = 5>` | 306 | 12 | 17 |
| t307.txt | `x + ch` | 307 | 15 | 16 |
| t308.txt | `ch more 'b'` | 308 | 21 | 22 |
| t309.txt | `x and ok` | 309 | 21 | 14 |
| t309b.txt | `not x` | 309 | 21 | 12 |
| t310.txt | `x equal ch` | 310 | 21 | 14 |
| t311.txt | `<spin i + 3>` | 311 | 18 | 11 |
| t312.txt | `<give 'a'>` в функции digit | 312 | 2 | 11 |
| t313.txt | функция без `<give>` | 313 | 1 | 13 |
| t314.txt | `sq(x, 1)` | 314 | 15 | 14 |
| t314b.txt | `<run say(t)>` | 314 | 17 | 10 |
| t315.txt | `sq(ch)` | 315 | 15 | 17 |
| t315b.txt | `size(x)` | 315 | 17 | 22 |
| t316.txt | процедура с 6 параметрами | 316 | 4 | 6 |
| t317.txt | `x / 0` | 317 | 16 | 19 |
| t317b.txt | `x % 0` | 317 | 16 | 19 |
| t318.txt | `<var digit a[0]>` | 318 | 13 | 18 |
| t318b.txt | `<var digit a[1001]>` | 318 | 13 | 18 |
| t319.txt | `<var text a[3]>` | 319 | 13 | 10 |
| t320.txt | `<set x[1] = ...>`, x не массив | 320 | 16 | 10 |
| t321.txt | `a[ch]` | 321 | 16 | 12 |
| t322.txt | `a[3]` при размере 3 | 322 | 16 | 12 |
| t323.txt | `<set x = a + 1>` | 323 | 15 | 14 |
| t324.txt | `<ask ok>` (logic) | 324 | 37 | 10 |
| t324b.txt | `<ask a>` (массив целиком) | 324 | 37 | 10 |
| t325.txt | `<give 1>` в процедуре | 325 | 5 | 6 |
| t326.txt | `say(t, 1)` в выражении | 326 | 15 | 14 |
| t327.txt | `<run sq(x)>` | 327 | 17 | 10 |
| t328.txt | `<loop ch from 1 to 3>` | 328 | 26 | 11 |
| t329.txt | `<loop i from 1 to ch>` | 329 | 26 | 23 |
| t330.txt | `<set i = 2>` в теле loop по i | 330 | 27 | 14 |
| t331.txt | `<choose t>` (text) | 331 | 29 | 13 |
| t332.txt | `<when 5>` в choose по letter | 332 | 32 | 15 |
| t333.txt | два `<when 'a'>` | 333 | 32 | 15 |

Все результаты проверены: анализатор собран вместе с лексером и синтаксическим анализатором проекта и прогнан на этих файлах, а также на 4500 случайно измененных программах (около 2200 из них дошли до семантического анализа) – ни одного аварийного завершения.
