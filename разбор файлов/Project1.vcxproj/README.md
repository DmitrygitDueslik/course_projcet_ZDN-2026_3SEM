# Project1.vcxproj

Файл настроек сборки C++-транслятора.

[Открыть исходный файл](../../ZDN-2026/Project1/Project1.vcxproj)

## Основные блоки

### Платформа, исходники и выходной файл

- **Что делает.** Указывают, что Visual Studio и MSBuild собирают для транслятора.
- **Главные поля или параметры.** Выбор платформы и конфигурации, список `ClCompile` и параметры сборки.
- **Что получается.** В выбранной папке сборки появляется `ZDN-2026.exe`, если компиляция и линковка прошли.
- **Где используют.** Этот EXE запускают для перевода исходника ZDN в MASM.

#### Что видно в этом блоке

##### Фрагмент 1

```xml
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|Win32">
      <Configuration>Debug</Configuration>
      <Platform>Win32</Platform>
    </ProjectConfiguration>
```

- Описывает проект. Атрибуты `DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- Описывает настройку или группу `ItemGroup`. Атрибуты `Label="ProjectConfigurations"`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Debug|Win32"`.
- Указывает конфигурацию сборки. Значение `Debug`.
- Указывает платформу. Значение `Win32`.

[Строки 2–7 в исходнике](../../ZDN-2026/Project1/Project1.vcxproj#L2-L7)

<details>
<summary>Полный код и пояснения по строкам</summary>

## Что делает файл

Управляет сборкой рабочего транслятора.

`ClCompile` включает `.cpp` в компиляцию, `ClInclude` перечисляет заголовки проекта. Условные группы задают настройки конкретной платформы и конфигурации.

## Зачем он нужен

MSBuild узнаёт, какие файлы компилировать, какой компилятор применять и где создавать ZDN-2026.exe.


[Разбор по строкам](#разбор-по-строкам)

## Разбор по строкам

Код показан отдельными фрагментами. Под каждым фрагментом идут пояснения с теми же номерами строк.

### Начало файла (1–23)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
   1  <?xml version="1.0" encoding="utf-8"?>
   2  <Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
   3    <ItemGroup Label="ProjectConfigurations">
   4      <ProjectConfiguration Include="Debug|Win32">
   5        <Configuration>Debug</Configuration>
   6        <Platform>Win32</Platform>
   7      </ProjectConfiguration>
   8      <ProjectConfiguration Include="Release|Win32">
   9        <Configuration>Release</Configuration>
  10        <Platform>Win32</Platform>
  11      </ProjectConfiguration>
  12      <ProjectConfiguration Include="Debug|x64">
  13        <Configuration>Debug</Configuration>
  14        <Platform>x64</Platform>
  15      </ProjectConfiguration>
  16      <ProjectConfiguration Include="Release|x64">
  17        <Configuration>Release</Configuration>
  18        <Platform>x64</Platform>
  19      </ProjectConfiguration>
  20    </ItemGroup>
  21    <PropertyGroup Label="Globals">
  22      <VCProjectVersion>18.0</VCProjectVersion>
  23      <Keyword>Win32Proj</Keyword>
```

**Что делает код по строкам**

- **1** — Служебная строка XML проекта.
- **2** — Описывает проект. Атрибуты `DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"`.
- **3** — Описывает настройку или группу `ItemGroup`. Атрибуты `Label="ProjectConfigurations"`.
- **4** — Описывает сочетание платформы и конфигурации. Атрибуты `Include="Debug|Win32"`.
- **5** — Указывает конфигурацию сборки. Значение `Debug`.
- **6** — Указывает платформу. Значение `Win32`.
- **7** — Закрывает XML-элемент `ProjectConfiguration`.
- **8** — Описывает сочетание платформы и конфигурации. Атрибуты `Include="Release|Win32"`.
- **9** — Указывает конфигурацию сборки. Значение `Release`.
- **10** — Указывает платформу. Значение `Win32`.
- **11** — Закрывает XML-элемент `ProjectConfiguration`.
- **12** — Описывает сочетание платформы и конфигурации. Атрибуты `Include="Debug|x64"`.
- **13** — Указывает конфигурацию сборки. Значение `Debug`.
- **14** — Указывает платформу. Значение `x64`.
- **15** — Закрывает XML-элемент `ProjectConfiguration`.
- **16** — Описывает сочетание платформы и конфигурации. Атрибуты `Include="Release|x64"`.
- **17** — Указывает конфигурацию сборки. Значение `Release`.
- **18** — Указывает платформу. Значение `x64`.
- **19** — Закрывает XML-элемент `ProjectConfiguration`.
- **20** — Закрывает XML-элемент `ItemGroup`.
- **21** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="Globals"`.
- **22** — Описывает настройку или группу `VCProjectVersion`. Значение `18.0`.
- **23** — Описывает настройку или группу `Keyword`. Значение `Win32Proj`.

### Начало файла · часть 2 (24–46)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  24      <ProjectGuid>{9d568f95-e980-46be-8854-0147bcea198e}</ProjectGuid>
  25      <RootNamespace>Project1</RootNamespace>
  26      <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
  27      <ProjectName>ZDN-2026</ProjectName>
  28    </PropertyGroup>
  29    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  30    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
  31      <ConfigurationType>Application</ConfigurationType>
  32      <UseDebugLibraries>true</UseDebugLibraries>
  33      <PlatformToolset>v143</PlatformToolset>
  34      <CharacterSet>Unicode</CharacterSet>
  35    </PropertyGroup>
  36    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
  37      <ConfigurationType>Application</ConfigurationType>
  38      <UseDebugLibraries>false</UseDebugLibraries>
  39      <PlatformToolset>v143</PlatformToolset>
  40      <WholeProgramOptimization>true</WholeProgramOptimization>
  41      <CharacterSet>Unicode</CharacterSet>
  42    </PropertyGroup>
  43    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
  44      <ConfigurationType>Application</ConfigurationType>
  45      <UseDebugLibraries>true</UseDebugLibraries>
  46      <PlatformToolset>v143</PlatformToolset>
```

**Что делает код по строкам**

- **24** — Описывает настройку или группу `ProjectGuid`. Значение `{9d568f95-e980-46be-8854-0147bcea198e}`.
- **25** — Описывает настройку или группу `RootNamespace`. Значение `Project1`.
- **26** — Описывает настройку или группу `WindowsTargetPlatformVersion`. Значение `10.0`.
- **27** — Описывает настройку или группу `ProjectName`. Значение `ZDN-2026`.
- **28** — Закрывает XML-элемент `PropertyGroup`.
- **29** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props"`.
- **30** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration"`.
- **31** — Указывает тип результата сборки. Значение `Application`.
- **32** — Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- **33** — Выбирает набор инструментов компилятора. Значение `v143`.
- **34** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **35** — Закрывает XML-элемент `PropertyGroup`.
- **36** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration"`.
- **37** — Указывает тип результата сборки. Значение `Application`.
- **38** — Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- **39** — Выбирает набор инструментов компилятора. Значение `v143`.
- **40** — Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- **41** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **42** — Закрывает XML-элемент `PropertyGroup`.
- **43** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration"`.
- **44** — Указывает тип результата сборки. Значение `Application`.
- **45** — Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- **46** — Выбирает набор инструментов компилятора. Значение `v143`.

### Начало файла · часть 3 (47–69)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  47      <CharacterSet>Unicode</CharacterSet>
  48    </PropertyGroup>
  49    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
  50      <ConfigurationType>Application</ConfigurationType>
  51      <UseDebugLibraries>false</UseDebugLibraries>
  52      <PlatformToolset>v143</PlatformToolset>
  53      <WholeProgramOptimization>true</WholeProgramOptimization>
  54      <CharacterSet>Unicode</CharacterSet>
  55    </PropertyGroup>
  56    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  57    <ImportGroup Label="ExtensionSettings">
  58    </ImportGroup>
  59    <ImportGroup Label="Shared">
  60    </ImportGroup>
  61    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  62      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  63    </ImportGroup>
  64    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  65      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  66    </ImportGroup>
  67    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
  68      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  69    </ImportGroup>
```

**Что делает код по строкам**

- **47** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **48** — Закрывает XML-элемент `PropertyGroup`.
- **49** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"`.
- **50** — Указывает тип результата сборки. Значение `Application`.
- **51** — Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- **52** — Выбирает набор инструментов компилятора. Значение `v143`.
- **53** — Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- **54** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **55** — Закрывает XML-элемент `PropertyGroup`.
- **56** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.props"`.
- **57** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionSettings"`.
- **58** — Закрывает XML-элемент `ImportGroup`.
- **59** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="Shared"`.
- **60** — Закрывает XML-элемент `ImportGroup`.
- **61** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- **62** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **63** — Закрывает XML-элемент `ImportGroup`.
- **64** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- **65** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **66** — Закрывает XML-элемент `ImportGroup`.
- **67** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- **68** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **69** — Закрывает XML-элемент `ImportGroup`.

### Начало файла · часть 4 (70–92)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  70    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
  71      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  72    </ImportGroup>
  73    <PropertyGroup Label="UserMacros" />
  74    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  75      <ClCompile>
  76        <WarningLevel>Level3</WarningLevel>
  77        <SDLCheck>true</SDLCheck>
  78        <PreprocessorDefinitions>WIN32;_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  79        <ConformanceMode>true</ConformanceMode>
  80        <LanguageStandard>stdcpp17</LanguageStandard>
  81      </ClCompile>
  82      <Link>
  83        <SubSystem>Console</SubSystem>
  84        <GenerateDebugInformation>true</GenerateDebugInformation>
  85      </Link>
  86      <Manifest>
  87        <EnableSegmentHeap>true</EnableSegmentHeap>
  88      </Manifest>
  89    </ItemDefinitionGroup>
  90    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  91      <ClCompile>
  92        <WarningLevel>Level3</WarningLevel>
```

**Что делает код по строкам**

- **70** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- **71** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **72** — Закрывает XML-элемент `ImportGroup`.
- **73** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="UserMacros"`.
- **74** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- **75** — Включает исходник или задаёт параметры его компиляции.
- **76** — Устанавливает уровень предупреждений. Значение `Level3`.
- **77** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **78** — Передаёт макросы препроцессору. Значение `WIN32._DEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- **79** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **80** — Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- **81** — Закрывает XML-элемент `ClCompile`.
- **82** — Открывает параметры компоновки.
- **83** — Описывает настройку или группу `SubSystem`. Значение `Console`.
- **84** — Управляет выводом данных для отладчика. Значение `true`.
- **85** — Закрывает XML-элемент `Link`.
- **86** — Описывает настройку или группу `Manifest`.
- **87** — Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- **88** — Закрывает XML-элемент `Manifest`.
- **89** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **90** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- **91** — Включает исходник или задаёт параметры его компиляции.
- **92** — Устанавливает уровень предупреждений. Значение `Level3`.

### Начало файла · часть 5 (93–115)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  93        <FunctionLevelLinking>true</FunctionLevelLinking>
  94        <IntrinsicFunctions>true</IntrinsicFunctions>
  95        <SDLCheck>true</SDLCheck>
  96        <PreprocessorDefinitions>WIN32;NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  97        <ConformanceMode>true</ConformanceMode>
  98        <LanguageStandard>stdcpp17</LanguageStandard>
  99      </ClCompile>
 100      <Link>
 101        <SubSystem>Console</SubSystem>
 102        <GenerateDebugInformation>true</GenerateDebugInformation>
 103      </Link>
 104      <Manifest>
 105        <EnableSegmentHeap>true</EnableSegmentHeap>
 106      </Manifest>
 107    </ItemDefinitionGroup>
 108    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
 109      <ClCompile>
 110        <WarningLevel>Level3</WarningLevel>
 111        <SDLCheck>true</SDLCheck>
 112        <PreprocessorDefinitions>_DEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
 113        <ConformanceMode>true</ConformanceMode>
 114        <LanguageStandard>stdcpp17</LanguageStandard>
 115      </ClCompile>
```

**Что делает код по строкам**

- **93** — Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- **94** — Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- **95** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **96** — Передаёт макросы препроцессору. Значение `WIN32.NDEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- **97** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **98** — Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- **99** — Закрывает XML-элемент `ClCompile`.
- **100** — Открывает параметры компоновки.
- **101** — Описывает настройку или группу `SubSystem`. Значение `Console`.
- **102** — Управляет выводом данных для отладчика. Значение `true`.
- **103** — Закрывает XML-элемент `Link`.
- **104** — Описывает настройку или группу `Manifest`.
- **105** — Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- **106** — Закрывает XML-элемент `Manifest`.
- **107** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **108** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- **109** — Включает исходник или задаёт параметры его компиляции.
- **110** — Устанавливает уровень предупреждений. Значение `Level3`.
- **111** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **112** — Передаёт макросы препроцессору. Значение `_DEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- **113** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **114** — Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- **115** — Закрывает XML-элемент `ClCompile`.

### Начало файла · часть 6 (116–138)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
 116      <Link>
 117        <SubSystem>Console</SubSystem>
 118        <GenerateDebugInformation>true</GenerateDebugInformation>
 119      </Link>
 120      <Manifest>
 121        <EnableSegmentHeap>true</EnableSegmentHeap>
 122      </Manifest>
 123    </ItemDefinitionGroup>
 124    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
 125      <ClCompile>
 126        <WarningLevel>Level3</WarningLevel>
 127        <FunctionLevelLinking>true</FunctionLevelLinking>
 128        <IntrinsicFunctions>true</IntrinsicFunctions>
 129        <SDLCheck>true</SDLCheck>
 130        <PreprocessorDefinitions>NDEBUG;_CONSOLE;%(PreprocessorDefinitions)</PreprocessorDefinitions>
 131        <ConformanceMode>true</ConformanceMode>
 132        <LanguageStandard>stdcpp17</LanguageStandard>
 133      </ClCompile>
 134      <Link>
 135        <SubSystem>Console</SubSystem>
 136        <GenerateDebugInformation>true</GenerateDebugInformation>
 137      </Link>
 138      <Manifest>
```

**Что делает код по строкам**

- **116** — Открывает параметры компоновки.
- **117** — Описывает настройку или группу `SubSystem`. Значение `Console`.
- **118** — Управляет выводом данных для отладчика. Значение `true`.
- **119** — Закрывает XML-элемент `Link`.
- **120** — Описывает настройку или группу `Manifest`.
- **121** — Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- **122** — Закрывает XML-элемент `Manifest`.
- **123** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **124** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- **125** — Включает исходник или задаёт параметры его компиляции.
- **126** — Устанавливает уровень предупреждений. Значение `Level3`.
- **127** — Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- **128** — Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- **129** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **130** — Передаёт макросы препроцессору. Значение `NDEBUG._CONSOLE.%(PreprocessorDefinitions)`.
- **131** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **132** — Выбирает редакцию стандарта C++. Значение `stdcpp17`.
- **133** — Закрывает XML-элемент `ClCompile`.
- **134** — Открывает параметры компоновки.
- **135** — Описывает настройку или группу `SubSystem`. Значение `Console`.
- **136** — Управляет выводом данных для отладчика. Значение `true`.
- **137** — Закрывает XML-элемент `Link`.
- **138** — Описывает настройку или группу `Manifest`.

### Начало файла · часть 7 (139–161)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
 139        <EnableSegmentHeap>true</EnableSegmentHeap>
 140      </Manifest>
 141    </ItemDefinitionGroup>
 142    <ItemGroup>
 143      <ClCompile Include="Error.cpp" />
 144      <ClCompile Include="FST.cpp" />
 145      <ClCompile Include="Generator.cpp" />
 146      <ClCompile Include="GRB.cpp" />
 147      <ClCompile Include="In.cpp" />
 148      <ClCompile Include="IT.cpp" />
 149      <ClCompile Include="Lexer.cpp" />
 150      <ClCompile Include="Log.cpp" />
 151      <ClCompile Include="LT.cpp" />
 152      <ClCompile Include="Mfst.cpp" />
 153      <ClCompile Include="Parm.cpp" />
 154      <ClCompile Include="ZDN-2026.cpp" />
 155      <ClCompile Include="PolishNotation.cpp" />
 156      <ClCompile Include="Semantic.cpp" />
 157    </ItemGroup>
 158    <ItemGroup>
 159      <ClInclude Include="Error.h" />
 160      <ClInclude Include="FST.h" />
 161      <ClInclude Include="Generator.h" />
```

**Что делает код по строкам**

- **139** — Описывает настройку или группу `EnableSegmentHeap`. Значение `true`.
- **140** — Закрывает XML-элемент `Manifest`.
- **141** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **142** — Описывает настройку или группу `ItemGroup`.
- **143** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Error.cpp"`.
- **144** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="FST.cpp"`.
- **145** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Generator.cpp"`.
- **146** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="GRB.cpp"`.
- **147** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="In.cpp"`.
- **148** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="IT.cpp"`.
- **149** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Lexer.cpp"`.
- **150** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Log.cpp"`.
- **151** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="LT.cpp"`.
- **152** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Mfst.cpp"`.
- **153** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Parm.cpp"`.
- **154** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDN-2026.cpp"`.
- **155** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="PolishNotation.cpp"`.
- **156** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="Semantic.cpp"`.
- **157** — Закрывает XML-элемент `ItemGroup`.
- **158** — Описывает настройку или группу `ItemGroup`.
- **159** — Регистрирует заголовок в проекте. Атрибуты `Include="Error.h"`.
- **160** — Регистрирует заголовок в проекте. Атрибуты `Include="FST.h"`.
- **161** — Регистрирует заголовок в проекте. Атрибуты `Include="Generator.h"`.

### Начало файла · часть 8 (162–179)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
 162      <ClInclude Include="Header.h" />
 163      <ClInclude Include="Graphs.h" />
 164      <ClInclude Include="GRB.h" />
 165      <ClInclude Include="In.h" />
 166      <ClInclude Include="IT.h" />
 167      <ClInclude Include="Lex.h" />
 168      <ClInclude Include="Lexer.h" />
 169      <ClInclude Include="Log.h" />
 170      <ClInclude Include="LT.h" />
 171      <ClInclude Include="Mfst.h" />
 172      <ClInclude Include="Parm.h" />
 173      <ClInclude Include="PolishNotation.h" />
 174      <ClInclude Include="Semantic.h" />
 175    </ItemGroup>
 176    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
 177    <ImportGroup Label="ExtensionTargets">
 178    </ImportGroup>
 179  </Project>
```

**Что делает код по строкам**

- **162** — Регистрирует заголовок в проекте. Атрибуты `Include="Header.h"`.
- **163** — Регистрирует заголовок в проекте. Атрибуты `Include="Graphs.h"`.
- **164** — Регистрирует заголовок в проекте. Атрибуты `Include="GRB.h"`.
- **165** — Регистрирует заголовок в проекте. Атрибуты `Include="In.h"`.
- **166** — Регистрирует заголовок в проекте. Атрибуты `Include="IT.h"`.
- **167** — Регистрирует заголовок в проекте. Атрибуты `Include="Lex.h"`.
- **168** — Регистрирует заголовок в проекте. Атрибуты `Include="Lexer.h"`.
- **169** — Регистрирует заголовок в проекте. Атрибуты `Include="Log.h"`.
- **170** — Регистрирует заголовок в проекте. Атрибуты `Include="LT.h"`.
- **171** — Регистрирует заголовок в проекте. Атрибуты `Include="Mfst.h"`.
- **172** — Регистрирует заголовок в проекте. Атрибуты `Include="Parm.h"`.
- **173** — Регистрирует заголовок в проекте. Атрибуты `Include="PolishNotation.h"`.
- **174** — Регистрирует заголовок в проекте. Атрибуты `Include="Semantic.h"`.
- **175** — Закрывает XML-элемент `ItemGroup`.
- **176** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.targets"`.
- **177** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionTargets"`.
- **178** — Закрывает XML-элемент `ImportGroup`.
- **179** — Закрывает XML-элемент `Project`.

</details>
