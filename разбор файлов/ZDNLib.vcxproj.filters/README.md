# ZDNLib.vcxproj.filters

Настраивает представление файлов библиотеки в Visual Studio.

[Открыть исходный файл](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj.filters)

## Назначение настроек

### Группы библиотеки

- **Что делает.** Разносят реализацию и заголовок по группам.
- **Главные поля или параметры.** Записи о `ZDNLib.cpp`, `ZDNLib.h` и группах.
- **Что получается.** Файлы видны в удобных разделах обозревателя решений.
- **Где используют.** Компилируемые файлы задаются в `ZDNLib.vcxproj`.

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

[Строки 1–13 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj.filters#L1-L13)

#### Блок 2. Указываем исходники и заголовки проекта

```xml
      <Extensions>rc;ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe;resx;tiff;tif;png;wav;mfcribbon-ms</Extensions>
    </Filter>
  </ItemGroup>
  <ItemGroup>
    <ClCompile Include="ZDNLib.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="ZDNLib.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
  </ItemGroup>
</Project>
```

- Описывает настройку или группу `Extensions`. Значение `rc.ico.cur.bmp.dlg.rc2.rct.bin.rgs.gif.jpg.jpeg.jpe.resx.tiff.tif.png.wav.mfcribbon-ms`.
- Описывает настройку или группу `ItemGroup`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDNLib.cpp"`.
- Задаёт группу отображения в обозревателе решений. Значение `Исходные файлы`.
- Регистрирует заголовок в проекте. Атрибуты `Include="ZDNLib.h"`.
- Задаёт группу отображения в обозревателе решений. Значение `Файлы заголовков`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.

[Строки 14–27 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj.filters#L14-L27)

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
    <ClCompile Include="ZDNLib.cpp">
      <Filter>Исходные файлы</Filter>
    </ClCompile>
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="ZDNLib.h">
      <Filter>Файлы заголовков</Filter>
    </ClInclude>
  </ItemGroup>
</Project>
```

</details>
