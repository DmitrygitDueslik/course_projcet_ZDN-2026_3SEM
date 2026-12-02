# ШАГ2 Чтение исходника

Записка, подразделы 3.2 и 3.3. В In.cpp код из таблицы становится значением для switch.

## Файлы шага

[In.h](In.h) · [In.cpp](In.cpp)

## Как устроен код

В In.cpp берём один код из таблицы символов и выбираем действие. В этом фрагменте disp — байт, который будет записан. Проверка размера относится и к обычному, и к заменённому байту. Подсчёт line и col идёт после этого блока.

```cpp
int disp = code;
switch ( code ) {
case IN::F:
    delete[] in.text;
    throw ERROR_THROW_IN ( 111, line, col );
case IN::I:
    in.ignor++;
    break;
case IN::T:
    disp = uch;
    [[fallthrough]];
default:
    if ( in.size >= IN_MAX_LEN_TEXT - 1 ) {
        delete[] in.text;
        throw ERROR_THROW ( 1 );
    }
    in.text[in.size++] = (unsigned char)disp;
    break;
}
```

## Как проверить шаг

Проверить исходник с CRLF, табуляцией и последней строкой без перевода. Запрещённый байт должен дать 111 с той же строкой и позицией.

## Полные файлы шага

Ниже целиком приведены заголовки, исходники и относящиеся к шагу файлы проекта.

### In.h

```cpp
#pragma once

#define IN_MAX_LEN_TEXT (1024*1024)   // максимальный размер исходного кода
#define IN_CODE_ENDL '\n'             // конец строки
#define IN_CODE_SEP  '|'              // чем заменяется конец строки

// таблица проверки символов (Windows-1251):
// IN::T – разрешен, IN::F – запрещен, IN::I – пропускается, число – замена на этот символ
#define IN_CODE_TABLE { \
/*   0- 15 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F,   ' ',   '|', IN::F, IN::F, IN::I, IN::F, IN::F, \
/*  16- 31 */ IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, IN::F, \
/*  32- 47 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/*  48- 63 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/*  64- 79 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/*  80- 95 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/*  96-111 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 112-127 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::F, IN::T, IN::T, IN::F, \
/* 128-143 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 144-159 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::F, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 160-175 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 176-191 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 192-207 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 208-223 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 224-239 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, \
/* 240-255 */ IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T, IN::T  \
}

namespace In
{
	struct IN
	{
		enum { T = 1024, F = 2048, I = 4096 };  // T – разрешен, F – запрещен, I – пропускается
		int size;                // размер исходного кода
		int lines;               // количество строк
		int ignor;               // количество пропущенных символов
		unsigned char* text;     // исходный код
		int code[256];           // таблица проверки
	};

	IN getin ( wchar_t* infile );
}
```

### In.cpp

```cpp
#include "stdafx.h"

namespace In
{
	IN getin ( wchar_t* infile )
	{
		IN in;
		in.size = 0;
		in.lines = 0;
		in.ignor = 0;

		int codeTable[] = IN_CODE_TABLE;
		for ( int i = 0; i < 256; i++ ) {
			in.code[i] = codeTable[i];
		}

		std::ifstream file ( infile, std::ios::binary );
		if ( !file.is_open ( ) ) {
			throw ERROR_THROW ( 110 );
		}

		in.text = new unsigned char[IN_MAX_LEN_TEXT];
		memset ( in.text, 0, IN_MAX_LEN_TEXT );

		int line = 1, col = 1;
		bool lastWasEndl = false;
		bool sawAnyChar = false;
		char ch;

		while ( file.get ( ch ) ) {
			unsigned char uch = (unsigned char)ch;
			int code = in.code[uch];
			sawAnyChar = true;

			int disp = code;
			switch ( code ) {
			case IN::F:
			    delete[] in.text;
			    throw ERROR_THROW_IN ( 111, line, col );
			case IN::I:
			    in.ignor++;
			    break;
			case IN::T:
			    disp = uch;
			    [[fallthrough]];
			default:
			    if ( in.size >= IN_MAX_LEN_TEXT - 1 ) {
			        delete[] in.text;
			        throw ERROR_THROW ( 1 );
			    }
			    in.text[in.size++] = (unsigned char)disp;
			    break;
			}

			if ( uch == IN_CODE_ENDL ) {
				in.lines++;
				line++;
				col = 1;
				lastWasEndl = true;
			}
			else {
				if ( code != IN::I )col++;
				lastWasEndl = false;
			}
		}
		if ( sawAnyChar && !lastWasEndl ) {
			in.lines++;
		}

		in.text[in.size] = '\0';
		file.close ( );
		return in;
	}
}
```
