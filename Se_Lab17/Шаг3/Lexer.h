#pragma once
#include "stdafx.h"

namespace Lexer
{
    // Лексический анализ: по тексту из In строит таблицу лексем и таблицу идентификаторов.
    // Текст: перевод строки заменен на '|'.
    void Scan(In::IN& in, LT::LexTable& lt, IT::IdTable& it);
}
