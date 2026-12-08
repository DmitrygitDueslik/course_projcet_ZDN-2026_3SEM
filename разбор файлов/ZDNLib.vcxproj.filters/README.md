# ZDNLib.vcxproj.filters

Настраивает представление файлов библиотеки в Visual Studio.

[Открыть исходный файл](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj.filters)

## Основные блоки

### Группы библиотеки

- **Что делает.** Разносят реализацию и заголовок по группам.
- **Главные поля или параметры.** Записи о `ZDNLib.cpp`, `ZDNLib.h` и группах.
- **Что получается.** Файлы видны в удобных разделах обозревателя решений.
- **Где используют.** Компилируемые файлы задаются в `ZDNLib.vcxproj`.

#### Что видно в этом блоке

##### Фрагмент 1

```xml
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup>
    <Filter Include="Исходные файлы">
      <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>
      <Extensions>cpp;c;cc;cxx;c++;cppm;ixx;def;odl;idl;hpj;bat;asm;asmx</Extensions>
    </Filter>
```

- Описывает проект. Атрибуты `ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- Описывает настройку или группу `ItemGroup`.
- Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Исходные файлы"`.
- Описывает настройку или группу `UniqueIdentifier`. Значение `{4FC737F1-C7A5-4376-A066-2A32D752A2FF}`.
- Описывает настройку или группу `Extensions`. Значение `cpp.c.cc.cxx.c++.cppm.ixx.def.odl.idl.hpj.bat.asm.asmx`.

[Строки 2–7 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj.filters#L2-L7)

<details>
<summary>Полный код и пояснения по строкам</summary>

## Что делает файл

Распределяет заголовки и исходники библиотеки в Visual Studio.

Файлы остаются по указанным в `Include` путям. Фильтр влияет на их отображение в IDE.

## Зачем он нужен

Размещает файлы библиотеки в понятных группах обозревателя решений.


[Разбор по строкам](#разбор-по-строкам)

## Разбор по строкам

Код показан отдельными фрагментами. Под каждым фрагментом идут пояснения с теми же номерами строк.

### Начало файла (1–23)

**Зачем** — Группы и привязки файлов нужны для навигации по решению в Visual Studio.

```text
   1  <?xml version="1.0" encoding="utf-8"?>
   2  <Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
   3    <ItemGroup>
   4      <Filter Include="Исходные файлы">
   5        <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>
   6        <Extensions>cpp;c;cc;cxx;c++;cppm;ixx;def;odl;idl;hpj;bat;asm;asmx</Extensions>
   7      </Filter>
   8      <Filter Include="Файлы заголовков">
   9        <UniqueIdentifier>{93995380-89BD-4b04-88EB-625FBE52EBFB}</UniqueIdentifier>
  10        <Extensions>h;hh;hpp;hxx;h++;hm;inl;inc;ipp;xsd</Extensions>
  11      </Filter>
  12      <Filter Include="Файлы ресурсов">
  13        <UniqueIdentifier>{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}</UniqueIdentifier>
  14        <Extensions>rc;ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe;resx;tiff;tif;png;wav;mfcribbon-ms</Extensions>
  15      </Filter>
  16    </ItemGroup>
  17    <ItemGroup>
  18      <ClCompile Include="ZDNLib.cpp">
  19        <Filter>Исходные файлы</Filter>
  20      </ClCompile>
  21    </ItemGroup>
  22    <ItemGroup>
  23      <ClInclude Include="ZDNLib.h">
```

**Что делает код по строкам**

- **1** — Служебная строка XML проекта.
- **2** — Описывает проект. Атрибуты `ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- **3** — Описывает настройку или группу `ItemGroup`.
- **4** — Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Исходные файлы"`.
- **5** — Описывает настройку или группу `UniqueIdentifier`. Значение `{4FC737F1-C7A5-4376-A066-2A32D752A2FF}`.
- **6** — Описывает настройку или группу `Extensions`. Значение `cpp.c.cc.cxx.c++.cppm.ixx.def.odl.idl.hpj.bat.asm.asmx`.
- **7** — Закрывает XML-элемент `Filter`.
- **8** — Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Файлы заголовков"`.
- **9** — Описывает настройку или группу `UniqueIdentifier`. Значение `{93995380-89BD-4b04-88EB-625FBE52EBFB}`.
- **10** — Описывает настройку или группу `Extensions`. Значение `h.hh.hpp.hxx.h++.hm.inl.inc.ipp.xsd`.
- **11** — Закрывает XML-элемент `Filter`.
- **12** — Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Файлы ресурсов"`.
- **13** — Описывает настройку или группу `UniqueIdentifier`. Значение `{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}`.
- **14** — Описывает настройку или группу `Extensions`. Значение `rc.ico.cur.bmp.dlg.rc2.rct.bin.rgs.gif.jpg.jpeg.jpe.resx.tiff.tif.png.wav.mfcribbon-ms`.
- **15** — Закрывает XML-элемент `Filter`.
- **16** — Закрывает XML-элемент `ItemGroup`.
- **17** — Описывает настройку или группу `ItemGroup`.
- **18** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDNLib.cpp"`.
- **19** — Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- **20** — Закрывает XML-элемент `ClCompile`.
- **21** — Закрывает XML-элемент `ItemGroup`.
- **22** — Описывает настройку или группу `ItemGroup`.
- **23** — Регистрирует заголовок в проекте. Атрибуты `Include="ZDNLib.h"`.

### Начало файла · часть 2 (24–27)

**Зачем** — Группы и привязки файлов нужны для навигации по решению в Visual Studio.

```text
  24        <Filter>Файлы заголовков</Filter>
  25      </ClInclude>
  26    </ItemGroup>
  27  </Project>
```

**Что делает код по строкам**

- **24** — Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- **25** — Закрывает XML-элемент `ClInclude`.
- **26** — Закрывает XML-элемент `ItemGroup`.
- **27** — Закрывает XML-элемент `Project`.

</details>
