#include "stdafx.h"
#include "PolishNotation.h"
#include <string>

namespace Polish
{
	std::ostream* out = nullptr;
}

// 0: ( )    1: ,    2: or    3: and    4: сравнения    5: + -    6: * / %    7: not
static int OpPrio ( const LT::Entry& e )
{
	switch ( e.lexema[0] ) {
		case LEX_LOGICOP:   return e.sub == LT::OP_OR ? 2 : 3;
		case LEX_COMPARE:   return 4;
		case LEX_PLUS:
		case LEX_MINUS:     return 5;
		case LEX_STAR:
		case LEX_DIRSLASH:
		case LEX_REMAINDER: return 6;
		case LEX_NOT:       return 7;
		default:            return -1;
	}
}

enum { ST_OP, ST_GROUP, ST_CALL, ST_INDEX };    // операция, ( , имя функции + ( , имя массива + [

struct Item
{
	LT::Entry e;
	int kind;
	int args;         // для вызова: число запятых
	int lpos;         // для вызова: позиция ( в таблице лексем
};

static Item         st[POLISH_MAXSIZE];     // стек
static LT::Entry    res[POLISH_MAXSIZE];    // результат
static int          top, rn;

static bool emit ( const LT::Entry& e )
{
	if ( rn >= POLISH_MAXSIZE ) return false;
	res[rn++] = e;
	return true;
}

static bool emitMark ( const LT::Entry& at, int n )   // @n
{
	LT::Entry m = at;
	m.lexema[0] = LEX_CALLMARK;
	m.idxTI = (int)LT_TI_NULLIDX;
	m.sub = n;
	return emit ( m );
}

static bool push ( const LT::Entry& e, int kind, int lpos )
{
	if ( top >= POLISH_MAXSIZE ) return false;
	st[top].e = e; st[top].kind = kind; st[top].args = 0; st[top].lpos = lpos;
	top++;
	return true;
}

static bool popOps ( )
{
	while ( top > 0 && st[top - 1].kind == ST_OP )
		if ( !emit ( st[--top].e ) ) return false;
	return top > 0;       // false – скобки нет
}

int PolishEnd ( int pos, LT::LexTable& lt )
{
	int depth = 0;
	for ( int i = pos; i < lt.size; i++ ) {
		char c = lt.table[i].lexema[0];
		switch ( c ) {
		case LEX_LEFTHESIS:
		case LEX_LBRACKET:
		    depth++;
		    break;
		case LEX_RIGHTHESIS:
		case LEX_RBRACKET:
		    if ( depth == 0 ) return i;
		    depth--;
		    break;
		case LEX_TAGCLOSE:
		case LEX_TO:
		case LEX_COMMA:
		    if ( depth == 0 ) return i;
		    break;
		default:
		    break;
		}
	}
	return -1;
}

static std::string LexToStr ( const LT::Entry& e, IT::IdTable& it )
{
	char buf[64];
	switch ( e.lexema[0] ) {
		case LEX_ID:
			if ( e.idxTI >= 0 && e.idxTI < it.size ) return std::string ( it.table[e.idxTI].id );
			return "?";
		case LEX_LITERAL: {
		    if ( e.idxTI < 0 || e.idxTI >= it.size ) return "?";
		    IT::Entry& v = it.table[e.idxTI];
		    switch ( v.iddatatype ) {
		    case IT::DIGIT:
		        snprintf ( buf, sizeof ( buf ), "%d", v.value.vint );
		        return buf;
		    case IT::LOGIC:
		        return v.value.vint ? "true" : "false";
		    case IT::LETTER:
		        return std::string ( "'" ) + v.value.vstr.str + "'";
		    default:
		        return std::string ( "\"" ) + v.value.vstr.str + "\"";
		    }
		}
		case LEX_COMPARE:
			switch ( e.sub ) {
				case LT::OP_EQUAL: return "equal";   case LT::OP_NOTEQ: return "noteq";
				case LT::OP_LESS:  return "less";    case LT::OP_MORE:  return "more";
				case LT::OP_LESSEQ: return "lesseq"; case LT::OP_MOREEQ: return "moreeq";
				default: return "?";
			}
		case LEX_LOGICOP:   return e.sub == LT::OP_OR ? "or" : "and";
		case LEX_NOT:       return "not";
		case LEX_CALLMARK:  snprintf ( buf, sizeof ( buf ), "@%d", e.sub ); return buf;
		default:            return std::string ( 1, e.lexema[0] );
	}
}

static std::string InfixToStr ( LT::LexTable& lt, IT::IdTable& it, int from, int to )
{
	std::string s;
	for ( int i = from; i < to; i++ ) {
		char c = lt.table[i].lexema[0];
		char prev = i > from ? lt.table[i - 1].lexema[0] : 0;
		bool noSpace = s.empty ( ) || c == LEX_RIGHTHESIS || c == LEX_RBRACKET || c == LEX_COMMA ||
			prev == LEX_LEFTHESIS || prev == LEX_LBRACKET ||
			((c == LEX_LEFTHESIS || c == LEX_LBRACKET) && prev == LEX_ID);
		if ( !noSpace ) s += ' ';
		s += LexToStr ( lt.table[i], it );
	}
	return s;
}

bool PolishNotation ( int pos, LT::LexTable& lt, IT::IdTable& it )
{
	if ( pos < 0 || pos >= lt.size ) return false;
	int end = PolishEnd ( pos, lt );
	if ( end < 0 || end == pos ) return false;

	top = rn = 0;
	bool needOperand = true;          // ожидается операнд, ( , not или вызов

	for ( int i = pos; i < end; i++ ) {
		LT::Entry e = lt.table[i];
		char c = e.lexema[0];

		switch ( c ) {
		case LEX_ID:
		case LEX_LITERAL: {
			if ( !needOperand ) return false;
			char next = (c == LEX_ID && i + 1 < end) ? lt.table[i + 1].lexema[0] : 0;
			switch ( next ) {
			case LEX_LEFTHESIS:
				if ( !push ( e, ST_CALL, i + 1 ) ) return false;
				i++;
				break;
			case LEX_LBRACKET:
				if ( !emit ( e ) || !push ( lt.table[i + 1], ST_INDEX, i + 1 ) ) return false;
				i++;
				break;
			default:
				if ( !emit ( e ) ) return false;
				needOperand = false;
				break;
			}
			break;
		}
		case LEX_NOT:
			if ( !needOperand || !push ( e, ST_OP, 0 ) ) return false;
			break;
		case LEX_LEFTHESIS:
			if ( !needOperand || !push ( e, ST_GROUP, 0 ) ) return false;
			break;
		case LEX_RIGHTHESIS: {
		    if ( !popOps ( ) ) return false;
		    Item& t = st[top - 1];
		    switch ( t.kind ) {
		    case ST_GROUP:
		        if ( needOperand ) return false;
		        top--;
		        break;
		    case ST_CALL: {
		        int n = (i == t.lpos + 1) ? 0 : t.args + 1;
		        if ( n > 0 && needOperand ) return false;
		        LT::Entry func = t.e;
		        top--;
		        if ( !emit ( func ) || !emitMark ( e, n ) ) return false;
		        break;
		    }
		    default:
		        return false;
		    }
		    needOperand = false;
		    break;
		}
		case LEX_COMMA:
			if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_CALL ) return false;
			st[top - 1].args++;
			needOperand = true;
			break;
		case LEX_RBRACKET:
			if ( needOperand || !popOps ( ) || st[top - 1].kind != ST_INDEX ) return false;
			top--;
			if ( !emitMark ( e, 1 ) ) return false;                // a i @1
			needOperand = false;
			break;
		case LEX_LOGICOP:
		case LEX_COMPARE:
		case LEX_PLUS:
		case LEX_MINUS:
		case LEX_STAR:
		case LEX_DIRSLASH:
		case LEX_REMAINDER: {
			if ( needOperand ) return false;
			int p = OpPrio ( e );
			while ( top > 0 && st[top - 1].kind == ST_OP && OpPrio ( st[top - 1].e ) >= p ) {
				if ( p == 4 && OpPrio ( st[top - 1].e ) == 4 ) return false;   // сравнения неассоциативны
				if ( !emit ( st[--top].e ) ) return false;
			}
			if ( !push ( e, ST_OP, 0 ) ) return false;
			needOperand = true;
			break;
		}
		default:
			return false;
		}
	}

	if ( needOperand ) return false;
	while ( top > 0 ) {                                            // остаток стека
		if ( st[top - 1].kind != ST_OP ) return false;             // незакрытая скобка
		if ( !emit ( st[--top].e ) ) return false;
	}
	if ( rn > end - pos ) return false;                            // ПОЛИЗ не длиннее исходного выражения

	if ( Polish::out ) {                                           // протокол: выражение / ПОЛИЗ
		std::string post;
		for ( int k = 0; k < rn; k++ ) { if ( k ) post += ' '; post += LexToStr ( res[k], it ); }
		*Polish::out << "Выражение: " << InfixToStr ( lt, it, pos, end ) << std::endl
			<< "ПОЛИЗ:     " << post << std::endl;
	}

	for ( int k = 0; k < end - pos; k++ ) {
		if ( k < rn ) { res[k].sn = lt.table[pos + k].sn; res[k].pos = lt.table[pos + k].pos; lt.table[pos + k] = res[k]; }
		else {                                                     // заполнитель
			LT::Entry f = lt.table[pos + k];
			f.lexema[0] = LEX_FILLER; f.idxTI = (int)LT_TI_NULLIDX; f.sub = 0;
			lt.table[pos + k] = f;
		}
	}
	return true;
}

static void convert ( int pos, LT::LexTable& lt, IT::IdTable& it, int& count, int& end )
{
	end = PolishEnd ( pos, lt );
	if ( end < 0 || !PolishNotation ( pos, lt, it ) ) {
		int k = (pos >= 0 && pos < lt.size) ? pos : lt.size - 1;
		throw ERROR_THROW_IN ( 700, lt.table[k].sn, lt.table[k].pos );
	}
	count++;
}

int PolishAll ( LT::LexTable& lt, IT::IdTable& it )
{
	int count = 0, end = 0;
	for ( int k = 0; k < lt.size; k++ ) {
		char c = lt.table[k].lexema[0];
		switch ( c ) {
			case LEX_SPIN: case LEX_CHECK: case LEX_GIVE: case LEX_SHOW:
			case LEX_SHOWLINE: case LEX_CHOOSE:                    // <w E>  <k E>  <r E>  <p E>  <e E>  <z E>
				convert ( k + 1, lt, it, count, end );
				break;
			case LEX_SET:                                          // <s i = E>  <s i [ E ] = E>
				if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) {
					convert ( k + 3, lt, it, count, end );         // индекс, end указывает на ]
					convert ( end + 2, lt, it, count, end );       // после ] стоит =
				}
				else convert ( k + 3, lt, it, count, end );
				break;
			case LEX_VAR:                                          // <d t i = E>
				if ( lt.table[k + 3].lexema[0] == LEX_ASSIGN ) convert ( k + 4, lt, it, count, end );
				break;
			case LEX_LOOP:                                         // <q i h E j E>
				convert ( k + 3, lt, it, count, end );
				convert ( end + 1, lt, it, count, end );
				break;
			case LEX_ASK:                                          // <g i>  <g i [ E ]>
				if ( lt.table[k + 2].lexema[0] == LEX_LBRACKET ) convert ( k + 3, lt, it, count, end );
				break;
			case LEX_RUN: {                                        // <x i ( E , E ... )>
					int p = k + 3;
					if ( lt.table[p].lexema[0] == LEX_RIGHTHESIS ) break;   // без аргументов
					while ( true ) {
						convert ( p, lt, it, count, end );
						if ( lt.table[end].lexema[0] != LEX_COMMA ) break;
						p = end + 1;
					}
					break;
				}
			default: break;
		}
	}
	return count;
}