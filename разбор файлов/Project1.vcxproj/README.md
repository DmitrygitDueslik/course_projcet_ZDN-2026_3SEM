# Project1.vcxproj

Файл настроек сборки C++-транслятора.

[Открыть исходный файл](../../ZDN-2026/Project1/Project1.vcxproj)

## Назначение настроек

### Платформа, исходники и выходной файл

- **Что делает.** Указывают, что Visual Studio и MSBuild собирают для транслятора.
- **Главные поля или параметры.** Выбор платформы и конфигурации, список `ClCompile` и параметры сборки.
- **Что получается.** В выбранной папке сборки появляется `ZDN-2026.exe`, если компиляция и линковка прошли.
- **Где используют.** Этот EXE запускают для перевода исходника ZDN в MASM.

## Настройки по порядку

#### Блок 1. Описываем проект для сборки

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|Win32">
      <Configuration>Debug</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|Win32">
      <Configuration>Release</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
```

- Служебная строка XML проекта.
- Описывает проект. Атрибуты `DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- Описывает настройку или группу `ItemGroup`. Атрибуты `Label="ProjectConfigurations"`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Debug|Win32"`.
- Указывает конфигурацию сборки. Значение `Debug`.
- Указывает платформу. Значение `Win32`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Release|Win32"`.
- Указывает конфигурацию сборки. Значение `Release`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Debug|x64"`.
- Пары конфигурации и платформы дают варианты сборки в Visual Studio.

[Строки 1–13 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L1-L13)

#### Блок 2. Готовим данные и выполняем следующий шаг

```xml
    <Platform>x64</Platform>
  </ProjectConfiguration>
  <ProjectConfiguration Include="Release|x64">
    <Configuration>Release</Configuration>
    <Platform>x64</Platform>
  </ProjectConfiguration>
</ItemGroup>
<PropertyGroup Label="Globals">
  <VCProjectVersion>18.0</VCProjectVersion>
  <Keyword>Win32Proj</Keyword>
  <ProjectGuid>{9d568f95-e980-46be-8854-0147bcea198e}</ProjectGuid>
  <RootNamespace>Project1</RootNamespace>
  <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
```

- Указывает платформу. Значение `x64`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Release|x64"`.
- Указывает конфигурацию сборки. Значение `Release`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="Globals"`.
- Описывает настройку или группу `VCProjectVersion`. Значение `18.0`.
- Описывает настройку или группу `Keyword`. Значение `Win32Proj`.
- Описывает настройку или группу `ProjectGuid`. Значение `{9d568f95-e980-46be-8854-0147bcea198e}`.
- Описывает настройку или группу `RootNamespace`. Значение `Project1`.
- Описывает настройку или группу `WindowsTargetPlatformVersion`. Значение `10.0`.
- Пары конфигурации и платформы дают варианты сборки в Visual Studio.

[Строки 14–26 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L14-L26)

#### Блок 3. Подключаем правила сборки C++

```xml
  <ProjectName>ZDN-2026</ProjectName>
</PropertyGroup>
<Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
  <ConfigurationType>Application</ConfigurationType>
  <UseDebugLibraries>true</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
  <ConfigurationType>Application</ConfigurationType>
  <UseDebugLibraries>false</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
```

- Описывает настройку или группу `ProjectName`. Значение `ZDN-2026`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props"`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration"`.
- Указывает тип результата сборки. Значение `Application`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- Выбирает набор инструментов компилятора. Значение `v143`.
- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration"`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- `ConfigurationType` показывает, собирается ли EXE или статическая библиотека. От этого зависит итоговый файл проекта.
- `PlatformToolset` выбирает набор компилятора и линковщика. Конфигурация и платформа рядом определяют, для какой сборки применяется эта настройка.

[Строки 27–39 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L27-L39)

#### Блок 4. Готовим данные и выполняем следующий шаг

```xml
  <WholeProgramOptimization>true</WholeProgramOptimization>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
  <ConfigurationType>Application</ConfigurationType>
  <UseDebugLibraries>true</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
  <ConfigurationType>Application</ConfigurationType>
  <UseDebugLibraries>false</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
```

- Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration"`.
- Указывает тип результата сборки. Значение `Application`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- Выбирает набор инструментов компилятора. Значение `v143`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- `ConfigurationType` показывает, собирается ли EXE или статическая библиотека. От этого зависит итоговый файл проекта.
- `PlatformToolset` выбирает набор компилятора и линковщика. Конфигурация и платформа рядом определяют, для какой сборки применяется эта настройка.

[Строки 40–52 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L40-L52)

#### Блок 5. Подключаем правила сборки C++

```xml
  <WholeProgramOptimization>true</WholeProgramOptimization>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
<ImportGroup Label="ExtensionSettings">
</ImportGroup>
<ImportGroup Label="Shared">
</ImportGroup>
<ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
</ImportGroup>
<ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
```

- Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.props"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionSettings"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="Shared"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- `Import` подключает общие настройки сборки C++. Это позволяет пользоваться стандартными правилами компиляции и линковки.

[Строки 53–65 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L53-L65)

#### Блок 6. Подключаем правила сборки C++

```xml
</ImportGroup>
<ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
  <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
</ImportGroup>
<ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
  <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
</ImportGroup>
<PropertyGroup Label="UserMacros" />
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  <ClCompile>
    <WarningLevel>Level3</WarningLevel>
    <SDLCheck>true</SDLCheck>
    <PreprocessorDefinitions>WIN32;_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
```

- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="UserMacros"`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `WIN32._DEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- `Import` подключает общие настройки сборки C++. Это позволяет пользоваться стандартными правилами компиляции и линковки.

[Строки 66–78 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L66-L78)

#### Блок 7. Задаём параметры выбранной сборки

```xml
    <ConformanceMode>true</ConformanceMode>
    <LanguageStandard>stdcpp17</LanguageStandard>
  </ClCompile>
  <Link>
    <SubSystem>Console</SubSystem>
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
  <Manifest>
    <EnableSegmentHeap>true</EnableSegmentHeap>
  </Manifest>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  <ClCompile>
```

- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- Описывает настройку или группу `SubSystem`. Значение `Console`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `Manifest`.
- Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- Включает исходник или задаёт параметры его компиляции.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- `SubSystem` определяет способ запуска Windows-программы. Для консольного приложения нужен консольный вход.

[Строки 79–91 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L79-L91)

#### Блок 8. Готовим данные и выполняем следующий шаг

```xml
  <WarningLevel>Level3</WarningLevel>
  <FunctionLevelLinking>true</FunctionLevelLinking>
  <IntrinsicFunctions>true</IntrinsicFunctions>
  <SDLCheck>true</SDLCheck>
  <PreprocessorDefinitions>WIN32;NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  <ConformanceMode>true</ConformanceMode>
  <LanguageStandard>stdcpp17</LanguageStandard>
</ClCompile>
<Link>
  <SubSystem>Console</SubSystem>
  <GenerateDebugInformation>true</GenerateDebugInformation>
</Link>
<Manifest>
```

- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `WIN32.NDEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- Описывает настройку или группу `SubSystem`. Значение `Console`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `Manifest`.
- `SubSystem` определяет способ запуска Windows-программы. Для консольного приложения нужен консольный вход.

[Строки 92–104 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L92-L104)

#### Блок 9. Задаём параметры выбранной сборки

```xml
    <EnableSegmentHeap>true</EnableSegmentHeap>
  </Manifest>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
  <ClCompile>
    <WarningLevel>Level3</WarningLevel>
    <SDLCheck>true</SDLCheck>
    <PreprocessorDefinitions>_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
    <ConformanceMode>true</ConformanceMode>
    <LanguageStandard>stdcpp17</LanguageStandard>
  </ClCompile>
  <Link>
    <SubSystem>Console</SubSystem>
```

- Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `_DEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- Описывает настройку или группу `SubSystem`. Значение `Console`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- `SubSystem` определяет способ запуска Windows-программы. Для консольного приложения нужен консольный вход.

[Строки 105–117 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L105-L117)

#### Блок 10. Задаём параметры выбранной сборки

```xml
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
  <Manifest>
    <EnableSegmentHeap>true</EnableSegmentHeap>
  </Manifest>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
  <ClCompile>
    <WarningLevel>Level3</WarningLevel>
    <FunctionLevelLinking>true</FunctionLevelLinking>
    <IntrinsicFunctions>true</IntrinsicFunctions>
    <SDLCheck>true</SDLCheck>
    <PreprocessorDefinitions>NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
```

- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `Manifest`.
- Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `NDEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.

[Строки 118–130 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L118-L130)

#### Блок 11. Указываем исходники и заголовки проекта

```xml
    <ConformanceMode>true</ConformanceMode>
    <LanguageStandard>stdcpp17</LanguageStandard>
  </ClCompile>
  <Link>
    <SubSystem>Console</SubSystem>
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
  <Manifest>
    <EnableSegmentHeap>true</EnableSegmentHeap>
  </Manifest>
</ItemDefinitionGroup>
<ItemGroup>
  <ClCompile Include="Error.cpp" />
```

- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- Описывает настройку или группу `SubSystem`. Значение `Console`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `Manifest`.
- Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- Описывает настройку или группу `ItemGroup`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Error.cpp"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.

[Строки 131–143 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L131-L143)

#### Блок 12. Указываем исходники и заголовки проекта

```xml
<ClCompile Include="FST.cpp" />
<ClCompile Include="Generator.cpp" />
<ClCompile Include="GRB.cpp" />
<ClCompile Include="In.cpp" />
<ClCompile Include="IT.cpp" />
<ClCompile Include="Lexer.cpp" />
<ClCompile Include="Log.cpp" />
<ClCompile Include="LT.cpp" />
<ClCompile Include="Mfst.cpp" />
<ClCompile Include="Parm.cpp" />
<ClCompile Include="ZDN-2026.cpp" />
<ClCompile Include="PolishNotation.cpp" />
<ClCompile Include="Semantic.cpp" />
```

- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="FST.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Generator.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="GRB.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="In.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="IT.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Lexer.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Log.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="LT.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Mfst.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Parm.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDN-2026.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="PolishNotation.cpp"`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Semantic.cpp"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.

[Строки 144–156 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L144-L156)

#### Блок 13. Указываем исходники и заголовки проекта

```xml
</ItemGroup>
<ItemGroup>
  <ClInclude Include="Error.h" />
  <ClInclude Include="FST.h" />
  <ClInclude Include="Generator.h" />
  <ClInclude Include="Header.h" />
  <ClInclude Include="Graphs.h" />
  <ClInclude Include="GRB.h" />
  <ClInclude Include="In.h" />
  <ClInclude Include="IT.h" />
  <ClInclude Include="Lex.h" />
  <ClInclude Include="Lexer.h" />
  <ClInclude Include="Log.h" />
```

- Описывает настройку или группу `ItemGroup`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Error.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="FST.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Generator.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Header.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Graphs.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="GRB.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="In.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="IT.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Lex.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Lexer.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Log.h"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.

[Строки 157–169 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L157-L169)

#### Блок 14. Указываем исходники и заголовки проекта

```xml
    <ClInclude Include="LT.h" />
    <ClInclude Include="Mfst.h" />
    <ClInclude Include="Parm.h" />
    <ClInclude Include="PolishNotation.h" />
    <ClInclude Include="Semantic.h" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets">
  </ImportGroup>
</Project>
```

- Регистрирует заголовок в проекте. Атрибуты `Include="LT.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Mfst.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Parm.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="PolishNotation.h"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="Semantic.h"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.targets"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionTargets"`.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.
- `Import` подключает общие настройки сборки C++. Это позволяет пользоваться стандартными правилами компиляции и линковки.

[Строки 170–179 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L170-L179)

<details>
<summary>Весь исходный файл целиком</summary>

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|Win32">
      <Configuration>Debug</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|Win32">
      <Configuration>Release</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|x64">
      <Configuration>Release</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
  </ItemGroup>
  <PropertyGroup Label="Globals">
    <VCProjectVersion>18.0</VCProjectVersion>
    <Keyword>Win32Proj</Keyword>
    <ProjectGuid>{9d568f95-e980-46be-8854-0147bcea198e}</ProjectGuid>
    <RootNamespace>Project1</RootNamespace>
    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
    <ProjectName>ZDN-2026</ProjectName>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
    <ConfigurationType>Application</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  <ImportGroup Label="ExtensionSettings">
  </ImportGroup>
  <ImportGroup Label="Shared">
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <PropertyGroup Label="UserMacros" />
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>WIN32;_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>WIN32;NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <LanguageStandard>stdcpp17</LanguageStandard>
    </ClCompile>
    <Link>
      <SubSystem>Console</SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
    <Manifest>
      <EnableSegmentHeap>true</EnableSegmentHeap>
    </Manifest>
  </ItemDefinitionGroup>
  <ItemGroup>
    <ClCompile Include="Error.cpp" />
    <ClCompile Include="FST.cpp" />
    <ClCompile Include="Generator.cpp" />
    <ClCompile Include="GRB.cpp" />
    <ClCompile Include="In.cpp" />
    <ClCompile Include="IT.cpp" />
    <ClCompile Include="Lexer.cpp" />
    <ClCompile Include="Log.cpp" />
    <ClCompile Include="LT.cpp" />
    <ClCompile Include="Mfst.cpp" />
    <ClCompile Include="Parm.cpp" />
    <ClCompile Include="ZDN-2026.cpp" />
    <ClCompile Include="PolishNotation.cpp" />
    <ClCompile Include="Semantic.cpp" />
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="Error.h" />
    <ClInclude Include="FST.h" />
    <ClInclude Include="Generator.h" />
    <ClInclude Include="Header.h" />
    <ClInclude Include="Graphs.h" />
    <ClInclude Include="GRB.h" />
    <ClInclude Include="In.h" />
    <ClInclude Include="IT.h" />
    <ClInclude Include="Lex.h" />
    <ClInclude Include="Lexer.h" />
    <ClInclude Include="Log.h" />
    <ClInclude Include="LT.h" />
    <ClInclude Include="Mfst.h" />
    <ClInclude Include="Parm.h" />
    <ClInclude Include="PolishNotation.h" />
    <ClInclude Include="Semantic.h" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets">
  </ImportGroup>
</Project>
```

</details>
