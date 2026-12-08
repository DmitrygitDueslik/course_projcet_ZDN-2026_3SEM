# Project1.vcxproj.filters

Настраивает список групп исходников и заголовков в Visual Studio.

[Открыть исходный файл](../../ZDN-2026/Project1/Project1.vcxproj.filters)

## Назначение настроек

### Группы файлов

- **Что делает.** Показывают, где файл виден в обозревателе решений.
- **Главные поля или параметры.** Имена фильтров и записи с путями к файлам проекта.
- **Что получается.** Visual Studio показывает файлы в соответствующих группах.
- **Где используют.** Настройки сборки и фактический список компилируемых файлов задаёт `Project1.vcxproj`.

## Настройки по порядку

#### Блок 1. Описываем проект для сборки

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup>
    <Filter Include="Исходные файлы">
      <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>
      <Extensions>cpp;c;cc;cxx;c++;cppm;ixx;def;odl;idl;hpj;bat;asm;asmx</Extensions>
    </Filter>
    <Filter Include="Файлы заголовков">
      <UniqueIdentifier>{93995380-89BD-4b04-88EB-625FBE52EBFB}</UniqueIdentifier>
      <Extensions>h;hh;hpp;hxx;h++;hm;inl;inc;ipp;xsd</Extensions>
    </Filter>
    <Filter Include="Файлы ресурсов">
      <UniqueIdentifier>{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}</UniqueIdentifier>
```

- Служебная строка XML проекта.
- Описывает проект. Атрибуты `ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- Описывает настройку или группу `ItemGroup`.
- Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Исходные файлы"`.
- Описывает настройку или группу `UniqueIdentifier`. Значение `{4FC737F1-C7A5-4376-A066-2A32D752A2FF}`.
- Описывает настройку или группу `Extensions`. Значение `cpp.c.cc.cxx.c++.cppm.ixx.def.odl.idl.hpj.bat.asm.asmx`.
- Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Файлы заголовков"`.
- Описывает настройку или группу `UniqueIdentifier`. Значение `{93995380-89BD-4b04-88EB-625FBE52EBFB}`.
- Описывает настройку или группу `Extensions`. Значение `h.hh.hpp.hxx.h++.hm.inl.inc.ipp.xsd`.
- Задаёт группу отображения в обозревателе решений. Атрибуты `Include="Файлы ресурсов"`.
- Описывает настройку или группу `UniqueIdentifier`. Значение `{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}`.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L1-L13)

#### Блок 2. Указываем исходники и заголовки проекта

```xml
    <Extensions>rc;ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe;resx;tiff;tif;png;wav;mfcribbon-ms</Extensions>
  </Filter>
</ItemGroup>
<ItemGroup>
  <ClCompile Include="Error.cpp">
    <Filter>Исходные файлы</Filter>
  </ClCompile>
  <ClCompile Include="Parm.cpp">
    <Filter>Исходные файлы</Filter>
  </ClCompile>
  <ClCompile Include="In.cpp">
    <Filter>Исходные файлы</Filter>
  </ClCompile>
```

- Описывает настройку или группу `Extensions`. Значение `rc.ico.cur.bmp.dlg.rc2.rct.bin.rgs.gif.jpg.jpeg.jpe.resx.tiff.tif.png.wav.mfcribbon-ms`.
- Описывает настройку или группу `ItemGroup`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Error.cpp"`.
- Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Parm.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="In.cpp"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L14-L26)

#### Блок 3. Указываем исходники и заголовки проекта

```xml
<ClCompile Include="Log.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="ZDN-2026.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="IT.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="LT.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="Lexer.cpp">
```

- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Log.cpp"`.
- Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDN-2026.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="IT.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="LT.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Lexer.cpp"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 27–39 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L27-L39)

#### Блок 4. Указываем исходники и заголовки проекта

```xml
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="FST.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="GRB.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="Mfst.cpp">
  <Filter>Исходные файлы</Filter>
</ClCompile>
<ClCompile Include="Semantic.cpp">
  <Filter>Исходные файлы</Filter>
```

- Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="FST.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="GRB.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Mfst.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Semantic.cpp"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 40–52 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L40-L52)

#### Блок 5. Указываем исходники и заголовки проекта

```xml
  </ClCompile>
  <ClCompile Include="PolishNotation.cpp">
    <Filter>Исходные файлы</Filter>
  </ClCompile>
  <ClCompile Include="Generator.cpp">
    <Filter>Исходные файлы</Filter>
  </ClCompile>
</ItemGroup>
<ItemGroup>
  <ClInclude Include="Error.h">
    <Filter>Файлы заголовков</Filter>
  </ClInclude>
  <ClInclude Include="Parm.h">
```

- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="PolishNotation.cpp"`.
- Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Generator.cpp"`.
- Описывает настройку или группу `ItemGroup`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Error.h"`.
- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Parm.h"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.

[Строки 53–65 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L53-L65)

#### Блок 6. Указываем исходники и заголовки проекта

```xml
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="In.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="Log.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="LT.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="IT.h">
  <Filter>Файлы заголовков</Filter>
```

- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Регистрирует заголовок в проекте. Атрибуты `Include="In.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Log.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="LT.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="IT.h"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 66–78 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L66-L78)

#### Блок 7. Указываем исходники и заголовки проекта

```xml
</ClInclude>
<ClInclude Include="Lexer.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="FST.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="Graphs.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="Mfst.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
```

- Регистрирует заголовок в проекте. Атрибуты `Include="Lexer.h"`.
- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Регистрирует заголовок в проекте. Атрибуты `Include="FST.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Graphs.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Mfst.h"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 79–91 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L79-L91)

#### Блок 8. Указываем исходники и заголовки проекта

```xml
<ClInclude Include="Lex.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="GRB.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="PolishNotation.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="Semantic.h">
  <Filter>Файлы заголовков</Filter>
</ClInclude>
<ClInclude Include="Header.h">
```

- Регистрирует заголовок в проекте. Атрибуты `Include="Lex.h"`.
- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Регистрирует заголовок в проекте. Атрибуты `Include="GRB.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="PolishNotation.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Semantic.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Header.h"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 92–104 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L92-L104)

#### Блок 9. Указываем исходники и заголовки проекта

```xml
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Generator.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
  </ItemGroup>
</Project>
```

- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Generator.h"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.
- `Filter` связывает исходник с группой обозревателя Visual Studio. Его путь для компилятора остаётся прежним.

[Строки 105–111 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj.filters#L105-L111)

<details>
<summary>Весь исходный файл целиком</summary>

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup>
    <Filter Include="Исходные файлы">
      <UniqueIdentifier>{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</UniqueIdentifier>
      <Extensions>cpp;c;cc;cxx;c++;cppm;ixx;def;odl;idl;hpj;bat;asm;asmx</Extensions>
    </Filter>
    <Filter Include="Файлы заголовков">
      <UniqueIdentifier>{93995380-89BD-4b04-88EB-625FBE52EBFB}</UniqueIdentifier>
      <Extensions>h;hh;hpp;hxx;h++;hm;inl;inc;ipp;xsd</Extensions>
    </Filter>
    <Filter Include="Файлы ресурсов">
      <UniqueIdentifier>{67DA6AB6-F800-4c08-8B7A-83BB121AAD01}</UniqueIdentifier>
      <Extensions>rc;ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe;resx;tiff;tif;png;wav;mfcribbon-ms</Extensions>
    </Filter>
  </ItemGroup>
  <ItemGroup>
    <ClCompile Include="Error.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Parm.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="In.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Log.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="ZDN-2026.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="IT.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="LT.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Lexer.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="FST.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="GRB.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Mfst.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Semantic.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="PolishNotation.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
    <ClCompile Include="Generator.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="Error.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Parm.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="In.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Log.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="LT.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="IT.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Lexer.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="FST.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Graphs.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Mfst.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Lex.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="GRB.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="PolishNotation.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Semantic.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Header.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
    <ClInclude Include="Generator.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
  </ItemGroup>
</Project>
```

</details>
