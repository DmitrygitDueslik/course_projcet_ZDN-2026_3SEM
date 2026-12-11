#include "Header.h"

namespace Error
{
	ERROR errors[ERROR_MAX_ENTRY] =
	{
		// 0–99 системные
		ERROR_ENTRY ( 0, "Недопустимый код ошибки" ),
		ERROR_ENTRY ( 1, "Системный сбой" ),
		ERROR_ENTRY_NODEF ( 2 ), ERROR_ENTRY_NODEF ( 3 ), ERROR_ENTRY_NODEF ( 4 ), ERROR_ENTRY_NODEF ( 5 ),
		ERROR_ENTRY_NODEF ( 6 ), ERROR_ENTRY_NODEF ( 7 ), ERROR_ENTRY_NODEF ( 8 ), ERROR_ENTRY_NODEF ( 9 ),
		ERROR_ENTRY_NODEF10 ( 10 ), ERROR_ENTRY_NODEF10 ( 20 ), ERROR_ENTRY_NODEF10 ( 30 ),
		ERROR_ENTRY_NODEF10 ( 40 ), ERROR_ENTRY_NODEF10 ( 50 ), ERROR_ENTRY_NODEF10 ( 60 ),
		ERROR_ENTRY_NODEF10 ( 70 ), ERROR_ENTRY_NODEF10 ( 80 ), ERROR_ENTRY_NODEF10 ( 90 ),

		// 100–109 параметры
		ERROR_ENTRY ( 100, "Параметр -in должен быть задан" ),
		ERROR_ENTRY ( 101, "Превышена длина параметра" ),
		ERROR_ENTRY ( 102, "Неизвестный параметр" ),
		ERROR_ENTRY ( 103, "Параметр задан повторно" ),
		ERROR_ENTRY ( 104, "Не указано имя файла в параметре" ),
		ERROR_ENTRY_NODEF ( 105 ), ERROR_ENTRY_NODEF ( 106 ), ERROR_ENTRY_NODEF ( 107 ),
		ERROR_ENTRY_NODEF ( 108 ), ERROR_ENTRY_NODEF ( 109 ),

		// 110–119 файлы
		ERROR_ENTRY ( 110, "Ошибка открытия файла -in" ),
		ERROR_ENTRY ( 111, "Недопустимый символ в исходном файле" ),
		ERROR_ENTRY ( 112, "Ошибка создания файла -log" ),
		ERROR_ENTRY ( 113, "Ошибка создания файла -out" ),
		ERROR_ENTRY ( 114, "Файлы -in, -out и -log должны различаться" ),
		ERROR_ENTRY ( 115, "Не удалось проверить путь файла" ),
		ERROR_ENTRY_NODEF ( 116 ),
		ERROR_ENTRY_NODEF ( 117 ), ERROR_ENTRY_NODEF ( 118 ), ERROR_ENTRY_NODEF ( 119 ),

		// 120–199 лексические
		ERROR_ENTRY ( 120, "Переполнение таблицы лексем" ),
		ERROR_ENTRY ( 121, "Переполнение таблицы идентификаторов" ),
		ERROR_ENTRY ( 122, "Нераспознанная цепочка" ),
		ERROR_ENTRY ( 123, "Идентификатор длиннее 8 символов" ),
		ERROR_ENTRY ( 124, "Не закрыт символьный литерал" ),
		ERROR_ENTRY ( 125, "Не закрыт строковый литерал" ),
		ERROR_ENTRY ( 126, "Символьный литерал не из одного символа" ),
		ERROR_ENTRY ( 127, "Строковый литерал длиннее 255 символов" ),
		ERROR_ENTRY ( 128, "Целый литерал больше 2147483647" ),
		ERROR_ENTRY ( 129, "Целый литерал с ведущим нулем" ),
		ERROR_ENTRY_NODEF10 ( 130 ), ERROR_ENTRY_NODEF10 ( 140 ), ERROR_ENTRY_NODEF10 ( 150 ),
		ERROR_ENTRY_NODEF10 ( 160 ), ERROR_ENTRY_NODEF10 ( 170 ), ERROR_ENTRY_NODEF10 ( 180 ),
		ERROR_ENTRY_NODEF10 ( 190 ),

		ERROR_ENTRY_NODEF100 ( 200 ),

		// 300–399 семантические
		ERROR_ENTRY ( 300, "Отсутствует точка входа <origin>" ),
		ERROR_ENTRY ( 301, "Несколько точек входа <origin>" ),
		ERROR_ENTRY ( 302, "Повторное объявление идентификатора" ),
		ERROR_ENTRY ( 303, "Повторное определение подпрограммы" ),
		ERROR_ENTRY ( 304, "Необъявленный идентификатор" ),
		ERROR_ENTRY ( 305, "Вызов неопределенной подпрограммы" ),
		ERROR_ENTRY ( 306, "Несоответствие типов в присваивании" ),
		ERROR_ENTRY ( 307, "Арифметическая операция не над digit" ),
		ERROR_ENTRY ( 308, "Сравнение порядка не над digit" ),
		ERROR_ENTRY ( 309, "Логическая операция не над logic" ),
		ERROR_ENTRY ( 310, "Разные типы операндов equal, noteq" ),
		ERROR_ENTRY ( 311, "Условие не типа logic" ),
		ERROR_ENTRY ( 312, "Тип <give> не совпадает с типом функции" ),
		ERROR_ENTRY ( 313, "Нет <give> в функции" ),
		ERROR_ENTRY ( 314, "Неверное количество аргументов" ),
		ERROR_ENTRY ( 315, "Неверный тип аргумента" ),
		ERROR_ENTRY ( 316, "Больше 5 параметров" ),
		ERROR_ENTRY ( 317, "Деление на ноль" ),
		ERROR_ENTRY ( 318, "Размер массива вне 1–1000" ),
		ERROR_ENTRY ( 319, "Недопустимый тип элементов массива" ),
		ERROR_ENTRY ( 320, "Индексация не массива" ),
		ERROR_ENTRY ( 321, "Индекс не типа digit" ),
		ERROR_ENTRY ( 322, "Индекс вне границ массива" ),
		ERROR_ENTRY ( 323, "Массив используется целиком" ),
		ERROR_ENTRY ( 324, "Недопустимый операнд <ask>" ),
		ERROR_ENTRY ( 325, "<give> вне функции" ),
		ERROR_ENTRY ( 326, "Процедура в выражении" ),
		ERROR_ENTRY ( 327, "<run> применен к функции" ),
		ERROR_ENTRY ( 328, "Счетчик цикла loop не типа digit" ),
		ERROR_ENTRY ( 329, "Границы цикла loop не типа digit" ),
		ERROR_ENTRY ( 330, "Изменение счетчика в теле цикла loop" ),
		ERROR_ENTRY ( 331, "Выражение choose не типа digit или letter" ),
		ERROR_ENTRY ( 332, "Значение when не литерал того же типа" ),
		ERROR_ENTRY ( 333, "Повторяющееся значение when" ),
		ERROR_ENTRY ( 334, "Операции сравнения неассоциативны" ),
		ERROR_ENTRY ( 335, "Рекурсивный вызов запрещен" ), ERROR_ENTRY_NODEF ( 336 ),
		ERROR_ENTRY_NODEF ( 337 ), ERROR_ENTRY_NODEF ( 338 ), ERROR_ENTRY_NODEF ( 339 ),
		ERROR_ENTRY_NODEF10 ( 340 ), ERROR_ENTRY_NODEF10 ( 350 ), ERROR_ENTRY_NODEF10 ( 360 ),
		ERROR_ENTRY_NODEF10 ( 370 ), ERROR_ENTRY_NODEF10 ( 380 ), ERROR_ENTRY_NODEF10 ( 390 ),

		ERROR_ENTRY_NODEF100 ( 400 ), ERROR_ENTRY_NODEF100 ( 500 ),

		// 600–699 синтаксические
		ERROR_ENTRY ( 600, "Неверная структура программы" ),
		ERROR_ENTRY ( 601, "Ошибка в заголовке функции" ),
		ERROR_ENTRY ( 602, "Ошибка в заголовке процедуры" ),
		ERROR_ENTRY ( 603, "Ошибка в списке параметров" ),
		ERROR_ENTRY ( 604, "Ошибка в объявлении" ),
		ERROR_ENTRY ( 605, "Ошибка в присваивании" ),
		ERROR_ENTRY ( 606, "Ошибка в выражении" ),
		ERROR_ENTRY ( 607, "Ошибка в вызове подпрограммы" ),
		ERROR_ENTRY ( 608, "Ошибка в цикле <spin>" ),
		ERROR_ENTRY ( 609, "Ошибка в условии <check>" ),
		ERROR_ENTRY ( 610, "Ошибка в инструкции ввода или вывода" ),
		ERROR_ENTRY ( 611, "Ошибка в инструкции <give>" ),
		ERROR_ENTRY ( 612, "Ожидается закрывающая инструкция" ),
		ERROR_ENTRY ( 613, "Ожидается символ >" ),
		ERROR_ENTRY ( 614, "Ошибка в цикле loop" ),
		ERROR_ENTRY ( 615, "Ошибка в операторе выбора choose" ),
		ERROR_ENTRY_NODEF ( 616 ), ERROR_ENTRY_NODEF ( 617 ), ERROR_ENTRY_NODEF ( 618 ),
		ERROR_ENTRY_NODEF ( 619 ),
		ERROR_ENTRY_NODEF10 ( 620 ), ERROR_ENTRY_NODEF10 ( 630 ), ERROR_ENTRY_NODEF10 ( 640 ),
		ERROR_ENTRY_NODEF10 ( 650 ), ERROR_ENTRY_NODEF10 ( 660 ), ERROR_ENTRY_NODEF10 ( 670 ),
		ERROR_ENTRY_NODEF10 ( 680 ), ERROR_ENTRY_NODEF10 ( 690 ),

		ERROR_ENTRY ( 700, "Ошибка преобразования выражения в польскую запись" ),
		ERROR_ENTRY_NODEF10 ( 701 ), ERROR_ENTRY_NODEF10 ( 711 ), ERROR_ENTRY_NODEF10 ( 721 ), ERROR_ENTRY_NODEF10 ( 731 ), ERROR_ENTRY_NODEF10 ( 741 ), ERROR_ENTRY_NODEF10 ( 751 ), ERROR_ENTRY_NODEF10 ( 761 ), ERROR_ENTRY_NODEF10 ( 771 ), ERROR_ENTRY_NODEF10 ( 781 ),
		ERROR_ENTRY_NODEF ( 791 ), ERROR_ENTRY_NODEF ( 792 ), ERROR_ENTRY_NODEF ( 793 ), ERROR_ENTRY_NODEF ( 794 ), ERROR_ENTRY_NODEF ( 795 ), ERROR_ENTRY_NODEF ( 796 ), ERROR_ENTRY_NODEF ( 797 ), ERROR_ENTRY_NODEF ( 798 ), ERROR_ENTRY_NODEF ( 799 ),
		ERROR_ENTRY_NODEF100 ( 800 ), ERROR_ENTRY_NODEF100 ( 900 )
	};

	ERROR geterror ( int id )
	{
		ERROR err;
		if ( id > 0 && id < ERROR_MAX_ENTRY ) {
			err = errors[id];
		}
		else {
			err = errors[0];
		}
		return err;
	}

	ERROR geterrorin ( int id, int line, int col )
	{
		ERROR err = geterror ( id );
		err.inext.line = (short)line;
		err.inext.col = (short)col;
		return err;
	}
}