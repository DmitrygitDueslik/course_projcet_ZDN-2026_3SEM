#include "ZDNLib.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "Windows.h"
#include <cerrno>
#include <cctype>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

namespace
{
	constexpr UINT TEXT_CODE_PAGE = 1251;
	constexpr int TEXT_CAPACITY = 256;
	void WriteAll ( const char* text, DWORD stream = STD_OUTPUT_HANDLE )
	{
		if ( !text || !*text )return;
		HANDLE output = GetStdHandle ( stream );
		if ( !output || output == INVALID_HANDLE_VALUE )return;

		DWORD mode = 0;
		bool console = GetConsoleMode ( output, &mode ) != 0;
		size_t remaining = std::strlen ( text );
		while ( remaining > 0 ) {
			wchar_t wide[TEXT_CAPACITY];
			DWORD length = remaining < TEXT_CAPACITY ? (DWORD)remaining : TEXT_CAPACITY;
			DWORD written = 0;

			if ( console ) {
				int count = MultiByteToWideChar ( TEXT_CODE_PAGE, 0, text, length, wide, TEXT_CAPACITY );
				if ( !count || !WriteConsoleW ( output, wide, count, &written, nullptr ) )return;
			}
			else if ( !WriteFile ( output, text, length, &written, nullptr ) )return;

			if ( written == 0 )return;
			text += written;
			remaining -= written;
		}
	}

	bool ReadLine ( char* buffer, int capacity, bool allowTruncation = true )
	{
		if ( !buffer || capacity <= 0 )return false;
		buffer[0] = '\0';
		HANDLE input = GetStdHandle ( STD_INPUT_HANDLE );
		if ( !input || input == INVALID_HANDLE_VALUE )return FALSE;

		DWORD mode = 0;
		bool console = GetConsoleMode ( input, &mode ) != 0;
		int length = 0;
		bool hasInput = false;
		bool truncated = false;

		for ( ;; ) {
			char character;
			if ( console ) {
				wchar_t wide;
				DWORD read = 0;
				if ( !ReadConsoleW ( input, &wide, 1, &read, nullptr ) || !read ) break;
				if ( !WideCharToMultiByte ( TEXT_CODE_PAGE, WC_NO_BEST_FIT_CHARS,
					&wide, 1, &character, 1, nullptr, nullptr ) )break;
			}
			else {
				DWORD read = 0;
				if ( !ReadFile ( input, &character, 1, &read, nullptr ) || !read )	break;
			}
			hasInput = true;
			switch ( character ) {
				case '\n':
					buffer[length] = '\0';
					return allowTruncation || !truncated;
				case '\r':
					break;
				default:
					if ( length < capacity - 1 )buffer[length++] = character;
					else truncated = true;
					break;
			}
		}
		buffer[length] = '\0';
		return hasInput && (allowTruncation || !truncated);
	}

	void RuntimeError ( const wchar_t* message )
	{
		char text[80];
		if ( WideCharToMultiByte ( TEXT_CODE_PAGE, 0, message, -1,
			text, sizeof text, nullptr, nullptr ) )
			WriteAll ( text, STD_ERROR_HANDLE );
		ExitProcess ( 1 );
	}
}

int __stdcall random ( int n )
{
	if ( n <= 0 )return 0;
	static std::mt19937 engine ( GetTickCount ( ) );
	std::uniform_int_distribution<int> distribution ( 0, n - 1 );
	return distribution ( engine );
}

int __stdcall absolute ( int value )
{
	if ( value == INT_MIN )RuntimeError ( L"Переполнение при вычислении модуля\r\n" );
	return value < 0 ? -value : value;
}

int __stdcall min ( int a, int b )
{
	return a < b ? a : b;
}
int __stdcall max ( int a, int b )
{
	return a > b ? a : b;
}
int __stdcall power ( int base, int exponent )
{
	if ( exponent < 0 ) {
		switch ( base ) {
			case 0:ZDNDivideByZero ( );
				break;
			case 1: return 1;
			case -1:return exponent % 2 == 0 ? 1 : -1;
			default:
				break;
		}
		return 0;
	}
	unsigned int factor = (unsigned int)base;
	unsigned int result = 1;
	while ( exponent > 0 ) {
		if ( exponent % 2 )result *= factor;
		exponent /= 2;
		if ( exponent > 0 )factor *= factor;
	}
	return (int)result;
}

int __stdcall code ( char character )
{
	return (unsigned char)character;
}
char __stdcall sign ( int value )
{
	if ( value < 0 || value > UCHAR_MAX )return '\0';
	return (char)(unsigned char)value;
}

int __stdcall length ( const char* text )
{
	return text ? (int)std::strlen ( text ) : 0;
}
char __stdcall symbolat ( const char* text, int index )
{
	if ( index < 0 || index >= length ( text ) ) {
		ZDNRuntimeIndexError ( );
		return '\0';
	}
	return text[index];
}

char* __stdcall concat ( const char* left, const char* right )
{
	static char result[TEXT_CAPACITY];
	char joined[TEXT_CAPACITY];
	int count = 0;

	if ( left )
		while ( count < TEXT_CAPACITY - 1 && *left ) joined[count++] = *left++;
	if ( right )
		while ( count < TEXT_CAPACITY - 1 && *right )joined[count++] = *right++;

	joined[count] = '\0';
	std::memcpy ( result, joined, count + 1 );
	return result;
}
void __stdcall OutDigit ( int value )
{
	char text[16];
	sprintf_s ( text, sizeof text, "%d", value );
	WriteAll ( text );
}

void __stdcall OutLetter ( char value )
{
	char text[] = { value, '\0' };
	WriteAll ( text );
}

void __stdcall OutLogic ( int value )
{
	WriteAll ( value ? "true" : "false" );
}

void __stdcall OutText ( const char* text )
{
	WriteAll ( text );
}

void __stdcall OutLine ( )
{
	WriteAll ( "\r\n" );
}
int __stdcall InDigit ( )
{
	char text[TEXT_CAPACITY];
	if ( !ReadLine ( text, TEXT_CAPACITY, false ) ) return 0;

	char* end;
	errno = 0;
	long value = std::strtol ( text, &end, 10 );
	if ( end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX ) return 0;
	while ( std::isspace ( (unsigned char)*end ) ) end++;
	return *end == '\0' ? (int)value : 0;
}

char __stdcall InLetter ( )
{
	char text[2];
	return ReadLine ( text, sizeof text ) ? text[0] : '\0';
}

void __stdcall InText ( char* buffer )
{
	ReadLine ( buffer, TEXT_CAPACITY );
}

int __stdcall EqualText ( const char* left, const char* right )
{
	return std::strcmp ( left ? left : "", right ? right : "" ) == 0;
}

void __stdcall ZDNDivideByZero ( )
{
	RuntimeError ( L"Деление на ноль\r\n" );
}

void __stdcall ZDNRuntimeIndexError ( )
{
	RuntimeError ( L"Индекс вне границ\r\n" );
}