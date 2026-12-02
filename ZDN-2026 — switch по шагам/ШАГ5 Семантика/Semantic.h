#pragma once
#include "LT.h"
#include "IT.h"

namespace Semantic                      // семантический анализатор
{
	// проверяет программу по таблицам лексем и идентификаторов;
	// при первой ошибке – throw ERROR_THROW_IN(код 300–334, строка, позиция)
	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable );
}
