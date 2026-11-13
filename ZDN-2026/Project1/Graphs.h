#pragma once
// Graphs.h Ч графы переходов конечных автоматов €зыка ZDN-2026
// ‘ормат: <число состо€ний>, NODE(<число ребер>, RELATION(<символ>, <куда>), ...), ..., NODE()
// ѕоследний NODE() Ч конечное (единственное) состо€ние автомата.
#include "FST.h"
// строчные латинские буквы (26 шт.)
#define LETTERS(n) \
	FST::RELATION('a', n), FST::RELATION('b', n), FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), \
	FST::RELATION('g', n), FST::RELATION('h', n), FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), \
	FST::RELATION('m', n), FST::RELATION('n', n), FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), \
	FST::RELATION('s', n), FST::RELATION('t', n), FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), \
	FST::RELATION('y', n), FST::RELATION('z', n)
// цифры 0..9 (10 шт.)
#define DIGITS(n) \
	FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), \
	FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// цифры 1..9 (9 шт.)
#define NZDIGITS(n) \
	FST::RELATION('1', n), FST::RELATION('2', n), FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), \
	FST::RELATION('7', n), FST::RELATION('8', n), FST::RELATION('9', n)
// символы внутри символьного литерала (все допустимые, кроме ') (220 шт.)
#define CHRCHARS(n) \
	FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('\"', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), \
	FST::RELATION('&', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
	FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
	FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
	FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
	FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
	FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
	FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
	FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
	FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
	FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
	FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
	FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
	FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
	FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
	FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
	FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
	FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
	FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
	FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
	FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
	FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
	FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
	FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
	FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
	FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
	FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
	FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
	FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
	FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
	FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
	FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
	FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
	FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
	FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
	FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
	FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)
// символы внутри строкового литерала (все допустимые, кроме ") (220 шт.)
#define STRCHARS(n) \
	FST::RELATION(' ', n), FST::RELATION('!', n), FST::RELATION('#', n), FST::RELATION('$', n), FST::RELATION('%', n), FST::RELATION('&', n), \
	FST::RELATION('\'', n), FST::RELATION('(', n), FST::RELATION(')', n), FST::RELATION('*', n), FST::RELATION('+', n), FST::RELATION(',', n), \
	FST::RELATION('-', n), FST::RELATION('.', n), FST::RELATION('/', n), FST::RELATION('0', n), FST::RELATION('1', n), FST::RELATION('2', n), \
	FST::RELATION('3', n), FST::RELATION('4', n), FST::RELATION('5', n), FST::RELATION('6', n), FST::RELATION('7', n), FST::RELATION('8', n), \
	FST::RELATION('9', n), FST::RELATION(':', n), FST::RELATION(';', n), FST::RELATION('<', n), FST::RELATION('=', n), FST::RELATION('>', n), \
	FST::RELATION('?', n), FST::RELATION('@', n), FST::RELATION('A', n), FST::RELATION('B', n), FST::RELATION('C', n), FST::RELATION('D', n), \
	FST::RELATION('E', n), FST::RELATION('F', n), FST::RELATION('G', n), FST::RELATION('H', n), FST::RELATION('I', n), FST::RELATION('J', n), \
	FST::RELATION('K', n), FST::RELATION('L', n), FST::RELATION('M', n), FST::RELATION('N', n), FST::RELATION('O', n), FST::RELATION('P', n), \
	FST::RELATION('Q', n), FST::RELATION('R', n), FST::RELATION('S', n), FST::RELATION('T', n), FST::RELATION('U', n), FST::RELATION('V', n), \
	FST::RELATION('W', n), FST::RELATION('X', n), FST::RELATION('Y', n), FST::RELATION('Z', n), FST::RELATION('[', n), FST::RELATION('\\', n), \
	FST::RELATION(']', n), FST::RELATION('^', n), FST::RELATION('_', n), FST::RELATION('`', n), FST::RELATION('a', n), FST::RELATION('b', n), \
	FST::RELATION('c', n), FST::RELATION('d', n), FST::RELATION('e', n), FST::RELATION('f', n), FST::RELATION('g', n), FST::RELATION('h', n), \
	FST::RELATION('i', n), FST::RELATION('j', n), FST::RELATION('k', n), FST::RELATION('l', n), FST::RELATION('m', n), FST::RELATION('n', n), \
	FST::RELATION('o', n), FST::RELATION('p', n), FST::RELATION('q', n), FST::RELATION('r', n), FST::RELATION('s', n), FST::RELATION('t', n), \
	FST::RELATION('u', n), FST::RELATION('v', n), FST::RELATION('w', n), FST::RELATION('x', n), FST::RELATION('y', n), FST::RELATION('z', n), \
	FST::RELATION('{', n), FST::RELATION('}', n), FST::RELATION('~', n), FST::RELATION('\x80', n), FST::RELATION('\x81', n), FST::RELATION('\x82', n), \
	FST::RELATION('\x83', n), FST::RELATION('\x84', n), FST::RELATION('\x85', n), FST::RELATION('\x86', n), FST::RELATION('\x87', n), FST::RELATION('\x88', n), \
	FST::RELATION('\x89', n), FST::RELATION('\x8A', n), FST::RELATION('\x8B', n), FST::RELATION('\x8C', n), FST::RELATION('\x8D', n), FST::RELATION('\x8E', n), \
	FST::RELATION('\x8F', n), FST::RELATION('\x90', n), FST::RELATION('\x91', n), FST::RELATION('\x92', n), FST::RELATION('\x93', n), FST::RELATION('\x94', n), \
	FST::RELATION('\x95', n), FST::RELATION('\x96', n), FST::RELATION('\x97', n), FST::RELATION('\x99', n), FST::RELATION('\x9A', n), FST::RELATION('\x9B', n), \
	FST::RELATION('\x9C', n), FST::RELATION('\x9D', n), FST::RELATION('\x9E', n), FST::RELATION('\x9F', n), FST::RELATION('\xA0', n), FST::RELATION('\xA1', n), \
	FST::RELATION('\xA2', n), FST::RELATION('\xA3', n), FST::RELATION('\xA4', n), FST::RELATION('\xA5', n), FST::RELATION('\xA6', n), FST::RELATION('\xA7', n), \
	FST::RELATION('\xA8', n), FST::RELATION('\xA9', n), FST::RELATION('\xAA', n), FST::RELATION('\xAB', n), FST::RELATION('\xAC', n), FST::RELATION('\xAD', n), \
	FST::RELATION('\xAE', n), FST::RELATION('\xAF', n), FST::RELATION('\xB0', n), FST::RELATION('\xB1', n), FST::RELATION('\xB2', n), FST::RELATION('\xB3', n), \
	FST::RELATION('\xB4', n), FST::RELATION('\xB5', n), FST::RELATION('\xB6', n), FST::RELATION('\xB7', n), FST::RELATION('\xB8', n), FST::RELATION('\xB9', n), \
	FST::RELATION('\xBA', n), FST::RELATION('\xBB', n), FST::RELATION('\xBC', n), FST::RELATION('\xBD', n), FST::RELATION('\xBE', n), FST::RELATION('\xBF', n), \
	FST::RELATION('\xC0', n), FST::RELATION('\xC1', n), FST::RELATION('\xC2', n), FST::RELATION('\xC3', n), FST::RELATION('\xC4', n), FST::RELATION('\xC5', n), \
	FST::RELATION('\xC6', n), FST::RELATION('\xC7', n), FST::RELATION('\xC8', n), FST::RELATION('\xC9', n), FST::RELATION('\xCA', n), FST::RELATION('\xCB', n), \
	FST::RELATION('\xCC', n), FST::RELATION('\xCD', n), FST::RELATION('\xCE', n), FST::RELATION('\xCF', n), FST::RELATION('\xD0', n), FST::RELATION('\xD1', n), \
	FST::RELATION('\xD2', n), FST::RELATION('\xD3', n), FST::RELATION('\xD4', n), FST::RELATION('\xD5', n), FST::RELATION('\xD6', n), FST::RELATION('\xD7', n), \
	FST::RELATION('\xD8', n), FST::RELATION('\xD9', n), FST::RELATION('\xDA', n), FST::RELATION('\xDB', n), FST::RELATION('\xDC', n), FST::RELATION('\xDD', n), \
	FST::RELATION('\xDE', n), FST::RELATION('\xDF', n), FST::RELATION('\xE0', n), FST::RELATION('\xE1', n), FST::RELATION('\xE2', n), FST::RELATION('\xE3', n), \
	FST::RELATION('\xE4', n), FST::RELATION('\xE5', n), FST::RELATION('\xE6', n), FST::RELATION('\xE7', n), FST::RELATION('\xE8', n), FST::RELATION('\xE9', n), \
	FST::RELATION('\xEA', n), FST::RELATION('\xEB', n), FST::RELATION('\xEC', n), FST::RELATION('\xED', n), FST::RELATION('\xEE', n), FST::RELATION('\xEF', n), \
	FST::RELATION('\xF0', n), FST::RELATION('\xF1', n), FST::RELATION('\xF2', n), FST::RELATION('\xF3', n), FST::RELATION('\xF4', n), FST::RELATION('\xF5', n), \
	FST::RELATION('\xF6', n), FST::RELATION('\xF7', n), FST::RELATION('\xF8', n), FST::RELATION('\xF9', n), FST::RELATION('\xFA', n), FST::RELATION('\xFB', n), \
	FST::RELATION('\xFC', n), FST::RELATION('\xFD', n), FST::RELATION('\xFE', n), FST::RELATION('\xFF', n)

// ---------- типы данных ----------
// digit
#define FST_DIGIT 6, \
	FST::NODE(1, FST::RELATION('d', 1)), \
	FST::NODE(1, FST::RELATION('i', 2)), \
	FST::NODE(1, FST::RELATION('g', 3)), \
	FST::NODE(1, FST::RELATION('i', 4)), \
	FST::NODE(1, FST::RELATION('t', 5)), \
	FST::NODE()
// letter
#define FST_LETTER 7, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('r', 6)), \
	FST::NODE()
// logic
#define FST_LOGIC 6, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('g', 3)), \
	FST::NODE(1, FST::RELATION('i', 4)), \
	FST::NODE(1, FST::RELATION('c', 5)), \
	FST::NODE()
// text
#define FST_TEXT 5, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('x', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE()

// ---------- ключевые слова ----------
// unit
#define FST_UNIT 5, \
	FST::NODE(1, FST::RELATION('u', 1)), \
	FST::NODE(1, FST::RELATION('n', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('t', 4)), \
	FST::NODE()
// act
#define FST_ACT 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('c', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()
// origin
#define FST_ORIGIN 7, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('g', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('n', 6)), \
	FST::NODE()
// var
#define FST_VAR 4, \
	FST::NODE(1, FST::RELATION('v', 1)), \
	FST::NODE(1, FST::RELATION('a', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE()
// set
#define FST_SET 4, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()
// run
#define FST_RUN 4, \
	FST::NODE(1, FST::RELATION('r', 1)), \
	FST::NODE(1, FST::RELATION('u', 2)), \
	FST::NODE(1, FST::RELATION('n', 3)), \
	FST::NODE()
// spin
#define FST_SPIN 5, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('p', 2)), \
	FST::NODE(1, FST::RELATION('i', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE()
// check
#define FST_CHECK 6, \
	FST::NODE(1, FST::RELATION('c', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('e', 3)), \
	FST::NODE(1, FST::RELATION('c', 4)), \
	FST::NODE(1, FST::RELATION('k', 5)), \
	FST::NODE()
// other
#define FST_OTHER 6, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('t', 2)), \
	FST::NODE(1, FST::RELATION('h', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('r', 5)), \
	FST::NODE()
// give
#define FST_GIVE 5, \
	FST::NODE(1, FST::RELATION('g', 1)), \
	FST::NODE(1, FST::RELATION('i', 2)), \
	FST::NODE(1, FST::RELATION('v', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// ask
#define FST_ASK 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('s', 2)), \
	FST::NODE(1, FST::RELATION('k', 3)), \
	FST::NODE()
// show
#define FST_SHOW 5, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('w', 4)), \
	FST::NODE()
// showline
#define FST_SHOWLINE 9, \
	FST::NODE(1, FST::RELATION('s', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('w', 4)), \
	FST::NODE(1, FST::RELATION('l', 5)), \
	FST::NODE(1, FST::RELATION('i', 6)), \
	FST::NODE(1, FST::RELATION('n', 7)), \
	FST::NODE(1, FST::RELATION('e', 8)), \
	FST::NODE()
// loop
#define FST_LOOP 5, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('p', 4)), \
	FST::NODE()
// from
#define FST_FROM 5, \
	FST::NODE(1, FST::RELATION('f', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('m', 4)), \
	FST::NODE()
// to
#define FST_TO 3, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE()
// choose
#define FST_CHOOSE 7, \
	FST::NODE(1, FST::RELATION('c', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('o', 4)), \
	FST::NODE(1, FST::RELATION('s', 5)), \
	FST::NODE(1, FST::RELATION('e', 6)), \
	FST::NODE()
// when
#define FST_WHEN 5, \
	FST::NODE(1, FST::RELATION('w', 1)), \
	FST::NODE(1, FST::RELATION('h', 2)), \
	FST::NODE(1, FST::RELATION('e', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE()

// ---------- логические литералы ----------
// true
#define FST_TRUE 5, \
	FST::NODE(1, FST::RELATION('t', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// false
#define FST_FALSE 6, \
	FST::NODE(1, FST::RELATION('f', 1)), \
	FST::NODE(1, FST::RELATION('a', 2)), \
	FST::NODE(1, FST::RELATION('l', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE()

// ---------- операции сравнени€ и логические операции ----------
// equal
#define FST_EQUAL 6, \
	FST::NODE(1, FST::RELATION('e', 1)), \
	FST::NODE(1, FST::RELATION('q', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('a', 4)), \
	FST::NODE(1, FST::RELATION('l', 5)), \
	FST::NODE()
// noteq
#define FST_NOTEQ 6, \
	FST::NODE(1, FST::RELATION('n', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('q', 5)), \
	FST::NODE()
// less
#define FST_LESS 5, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE()
// more
#define FST_MORE 5, \
	FST::NODE(1, FST::RELATION('m', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE()
// lesseq
#define FST_LESSEQ 7, \
	FST::NODE(1, FST::RELATION('l', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('s', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('q', 6)), \
	FST::NODE()
// moreeq
#define FST_MOREEQ 7, \
	FST::NODE(1, FST::RELATION('m', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('r', 3)), \
	FST::NODE(1, FST::RELATION('e', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('q', 6)), \
	FST::NODE()
// and
#define FST_AND 4, \
	FST::NODE(1, FST::RELATION('a', 1)), \
	FST::NODE(1, FST::RELATION('n', 2)), \
	FST::NODE(1, FST::RELATION('d', 3)), \
	FST::NODE()
// or
#define FST_OR 3, \
	FST::NODE(1, FST::RELATION('o', 1)), \
	FST::NODE(1, FST::RELATION('r', 2)), \
	FST::NODE()
// not
#define FST_NOT 4, \
	FST::NODE(1, FST::RELATION('n', 1)), \
	FST::NODE(1, FST::RELATION('o', 2)), \
	FST::NODE(1, FST::RELATION('t', 3)), \
	FST::NODE()

// ---------- закрывающие инструкции ----------
// </unit>
#define FST_ENDUNIT 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('u', 3)), \
	FST::NODE(1, FST::RELATION('n', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('t', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </act>
#define FST_ENDACT 7, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('a', 3)), \
	FST::NODE(1, FST::RELATION('c', 4)), \
	FST::NODE(1, FST::RELATION('t', 5)), \
	FST::NODE(1, FST::RELATION('>', 6)), \
	FST::NODE()
// </origin>
#define FST_ENDORIGIN 10, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('o', 3)), \
	FST::NODE(1, FST::RELATION('r', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('g', 6)), \
	FST::NODE(1, FST::RELATION('i', 7)), \
	FST::NODE(1, FST::RELATION('n', 8)), \
	FST::NODE(1, FST::RELATION('>', 9)), \
	FST::NODE()
// </spin>
#define FST_ENDSPIN 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('s', 3)), \
	FST::NODE(1, FST::RELATION('p', 4)), \
	FST::NODE(1, FST::RELATION('i', 5)), \
	FST::NODE(1, FST::RELATION('n', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </check>
#define FST_ENDCHECK 9, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('c', 3)), \
	FST::NODE(1, FST::RELATION('h', 4)), \
	FST::NODE(1, FST::RELATION('e', 5)), \
	FST::NODE(1, FST::RELATION('c', 6)), \
	FST::NODE(1, FST::RELATION('k', 7)), \
	FST::NODE(1, FST::RELATION('>', 8)), \
	FST::NODE()
// </loop>
#define FST_ENDLOOP 8, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('l', 3)), \
	FST::NODE(1, FST::RELATION('o', 4)), \
	FST::NODE(1, FST::RELATION('o', 5)), \
	FST::NODE(1, FST::RELATION('p', 6)), \
	FST::NODE(1, FST::RELATION('>', 7)), \
	FST::NODE()
// </choose>
#define FST_ENDCHOOSE 10, \
	FST::NODE(1, FST::RELATION('<', 1)), \
	FST::NODE(1, FST::RELATION('/', 2)), \
	FST::NODE(1, FST::RELATION('c', 3)), \
	FST::NODE(1, FST::RELATION('h', 4)), \
	FST::NODE(1, FST::RELATION('o', 5)), \
	FST::NODE(1, FST::RELATION('o', 6)), \
	FST::NODE(1, FST::RELATION('s', 7)), \
	FST::NODE(1, FST::RELATION('e', 8)), \
	FST::NODE(1, FST::RELATION('>', 9)), \
	FST::NODE()

// ---------- идентификатор: буква { буква | цифра } ----------
// 0 --буква--> 1 или 2;  1 --буква|цифра--> 1 или 2;  2 Ч конечное состо€ние
#define FST_ID 3, \
	FST::NODE(52, LETTERS(1), LETTERS(2)), \
	FST::NODE(72, LETTERS(1), DIGITS(1), LETTERS(2), DIGITS(2)), \
	FST::NODE()

// ---------- целочисленный литерал: 0 | цифра1..9 { цифра } ----------
// 0 --'0'--> 2;  0 --1..9--> 1 или 2;  1 --0..9--> 1 или 2;  2 Ч конечное состо€ние
#define FST_INTLIT 3, \
	FST::NODE(19, FST::RELATION('0', 2), NZDIGITS(1), NZDIGITS(2)), \
	FST::NODE(20, DIGITS(1), DIGITS(2)), \
	FST::NODE()

// ---------- символьный литерал: ' символ ' ----------
// Ќе используетс€: узел из 220 символов строитс€ в GraphsInit.cpp (fSymLit)
#define FST_SYMLIT 4, \
	FST::NODE(1, FST::RELATION('\'', 1)), \
	FST::NODE(220, CHRCHARS(2)), \
	FST::NODE(1, FST::RELATION('\'', 3)), \
	FST::NODE()

// ---------- строковый литерал: " { символ } " ----------
// 0 --"--> 1;  1 --символ--> 1 или 2;  1 --"--> 3 (пуста€ строка);  2 --"--> 3;  3 Ч конечное
// Ќе используетс€: узел из 441 символа строитс€ в GraphsInit.cpp (fTextLit)
#define FST_TEXTLIT 4, \
	FST::NODE(1, FST::RELATION('\"', 1)), \
	FST::NODE(441, STRCHARS(1), STRCHARS(2), FST::RELATION('\"', 3)), \
	FST::NODE(1, FST::RELATION('\"', 3)), \
	FST::NODE()

// ---------- границы инструкции, разделители и знаки операций ----------
#define FST_TAGOPEN 2, FST::NODE(1, FST::RELATION('<', 1)), FST::NODE()
#define FST_TAGCLOSE 2, FST::NODE(1, FST::RELATION('>', 1)), FST::NODE()
#define FST_ASSIGN 2, FST::NODE(1, FST::RELATION('=', 1)), FST::NODE()
#define FST_COLON 2, FST::NODE(1, FST::RELATION(':', 1)), FST::NODE()
#define FST_COMMA 2, FST::NODE(1, FST::RELATION(',', 1)), FST::NODE()
#define FST_LEFTHESIS 2, FST::NODE(1, FST::RELATION('(', 1)), FST::NODE()
#define FST_RIGHTHESIS 2, FST::NODE(1, FST::RELATION(')', 1)), FST::NODE()
#define FST_LBRACKET 2, FST::NODE(1, FST::RELATION('[', 1)), FST::NODE()
#define FST_RBRACKET 2, FST::NODE(1, FST::RELATION(']', 1)), FST::NODE()
#define FST_PLUS 2, FST::NODE(1, FST::RELATION('+', 1)), FST::NODE()
#define FST_MINUS 2, FST::NODE(1, FST::RELATION('-', 1)), FST::NODE()
#define FST_STAR 2, FST::NODE(1, FST::RELATION('*', 1)), FST::NODE()
#define FST_DIRSLASH 2, FST::NODE(1, FST::RELATION('/', 1)), FST::NODE()
#define FST_REMAINDER 2, FST::NODE(1, FST::RELATION('%', 1)), FST::NODE()
