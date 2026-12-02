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