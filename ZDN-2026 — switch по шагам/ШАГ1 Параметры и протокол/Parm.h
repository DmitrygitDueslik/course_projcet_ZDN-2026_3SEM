#pragma once

#define PARM_IN		L"-in:"
#define PARM_OUT	L"-out:"
#define PARM_LOG	L"-log:"
#define PARM_LEX	L"-lex"
#define PARM_ID		L"-id"
#define PARM_TRACE	L"-trace"
#define PARM_RPN	L"-rpn"
#define PARM_ALL	L"-all"
#define PARM_MAX_SIZE 300
#define PARM_OUT_DEFAULT_EXT L".asm"
#define PARM_LOG_DEFAULT_EXT L".log"

namespace Parm
{
	struct PARM
	{
		wchar_t in[PARM_MAX_SIZE];
		wchar_t out[PARM_MAX_SIZE];
		wchar_t log[PARM_MAX_SIZE];
		bool lex;
		bool id;
		bool trace;
		bool rpn;
	};

	PARM getparm ( int argc, wchar_t* argv[] );
}