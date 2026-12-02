# ШАГ7 Библиотека и генерация

Записка, подразделы 1.18, 1.22 и 1.23. Текущий вывод библиотеки использует простое условие, а генерация MASM остаётся следующим этапом.

## Файлы шага

[ZDNLib.h](ZDNLib.h) · [ZDNLib.cpp](ZDNLib.cpp)

## Как устроен код

В текущем WriteAll один выбор зависит от наличия консольного потока. Для этого достаточно if. В генераторе switch по типу данных или коду операции можно будет показать по рабочему коду после его появления.

## Для чего нужна каждая функция

В этом шаге `ZDNLib.cpp` пока содержит реализованный вспомогательный вывод и заготовку чтения. В таблице для `ZDNLib.h` описано назначение объявлений. Их реализацию ещё предстоит написать. Генератор MASM в этих файлах отсутствует.

### Фактический код ZDNLib.cpp

| Функция | Что делает |
|---|---|
| `WriteAll(text)` | Считает длину строки до нулевого байта. При пустом тексте сразу выходит. `output` — стандартный выход процесса, `mode` нужен для проверки консоли, `written` принимает число записанных байтов. В консоль выводит через `WriteConsoleA`, в перенаправленный поток — через `WriteFile`. |
| `ReadLine(buffer, capacity)` | Заготовка для чтения строки. `buffer` — место для результата, `capacity` — вместимость. Сигнатура предусматривает признак успеха через `bool`, но тело пока пустое. |

### Функции языка, объявленные в ZDNLib.h

| Функция | Назначение по сигнатуре и спецификации |
|---|---|
| `random(n)` | Получить случайное целое. `n` задаёт границу диапазона. |
| `absolute(value)` | Получить модуль числа `value`. |
| `min(a, b)` | Вернуть меньшее из двух чисел. |
| `max(a, b)` | Вернуть большее из двух чисел. |
| `power(base, exponent)` | Возвести основание `base` в степень `exponent`. |
| `code(character)` | Получить числовой код символа. |
| `sign(value)` | Вернуть символ, обозначающий знак числа. |
| `length(text)` | Узнать число символов строки до завершающего нуля. |
| `symbolat(text, index)` | Получить символ строки по индексу. |
| `concat(left, right)` | Соединить левую и правую строки. Объявление возвращает `char*`, а способ хранения результата предстоит определить в реализации. |

### Служебные функции, объявленные для сгенерированного кода

| Функция | Назначение |
|---|---|
| `OutDigit(value)` | Вывести целое число. |
| `OutLetter(value)` | Вывести один символ. |
| `OutLogic(value)` | Вывести логическое значение. |
| `OutText(text)` | Вывести строку, на которую указывает `text`. |
| `OutLine()` | Вывести перевод строки. |
| `InDigit()` | Прочитать и вернуть целое число. |
| `InLetter()` | Прочитать и вернуть один символ. |
| `InText(buffer)` | Прочитать строку и записать её в переданный буфер. |
| `EqualText(left, right)` | Сравнить содержимое двух строк. Возвращаемое целое передаёт результат сравнения. |
| `ZDNDivideByZero()` | Обработать деление на ноль, обнаруженное при выполнении программы. |
| `ZDNRuntimeIndexError()` | Обработать выход индекса за границы во время выполнения программы. |

`extern "C"` задаёт C-связывание имён, а `__stdcall` указывает соглашение о вызовах для согласованного взаимодействия C++ и MASM x86. Функция `size` распознаётся и проверяется на предыдущих шагах. В данном заголовке её объявления нет.

## Как проверить шаг

Здесь проверяется только существующий вывод. Для генератора отдельно понадобятся тесты после его реализации.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта. Здесь приведено текущее содержимое ZDNLib. Генератор MASM пока не реализован.

### ZDNLib.h

```cpp
#pragma once
extern "C" {
	int __stdcall random ( int n );
	int __stdcall absolute ( int value );
	int __stdcall min ( int a, int b );
	int __stdcall max ( int a, int b );
	int __stdcall power ( int base, int exponent );
	int __stdcall code ( char character );
	char __stdcall sign ( int value );
	int __stdcall length ( const char* text );
	char __stdcall symbolat ( const char* text, int index );
	char* __stdcall concat ( const char* left, const char* right );
	void __stdcall OutDigit ( int value );
	void __stdcall OutLetter ( char value );
	void __stdcall OutLogic ( int value );
	void __stdcall OutText ( const char* text );
	void __stdcall OutLine ( );
	int __stdcall InDigit ( );
	char __stdcall InLetter ( );
	void __stdcall InText ( char* buffer );
	int __stdcall EqualText ( const char* left, const char* right );
	void __stdcall ZDNDivideByZero ( );
	void __stdcall ZDNRuntimeIndexError ( );
}
```

### ZDNLib.cpp

```cpp
#include "ZDNLib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
namespace
{
	void WriteAll ( const char* text )
	{
		DWORD length = 0; if ( text ) while ( text[length] ) length++;
		if ( !length )return;
		HANDLE output = GetStdHandle ( STD_OUTPUT_HANDLE );
		DWORD mode = 0, written = 0;
		if ( output != INVALID_HANDLE_VALUE && GetConsoleMode ( output, &mode ) )
			WriteConsoleA ( output, text, length, &written, 0 );
		else
			WriteFile ( output, text, length, &written, 0 );
	}

	bool ReadLine ( char* buffer, int capacity )
	{
	}
}
```
