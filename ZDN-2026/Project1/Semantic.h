#pragma once
#include "LT.h"
#include "IT.h"

namespace Semantic                      // семантический анализатор
{
	// провер€ет программу по таблицам лексем и идентификаторов;
	// при первой ошибке Ц throw ERROR_THROW_IN(код 300Ц334, строка, позици€)
	void Analyze ( LT::LexTable& lextable, IT::IdTable& idtable );
}
