#pragma once
#include "LT.h"
#include "IT.h"

namespace Generator
{
	enum Result { Success, Unsupported, CannotWrite };

	Result Generate ( const LT::LexTable& lt, const IT::IdTable& it, const wchar_t* outPath );
}
