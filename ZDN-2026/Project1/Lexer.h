#pragma once
#include "Header.h"

namespace Lexer
{
	// Лексический анализ: по тексту из In строит таблицу лексем и таблицу идентификаторов.
	void Scan ( In::IN& in, LT::LexTable& lt, IT::IdTable& it );
}