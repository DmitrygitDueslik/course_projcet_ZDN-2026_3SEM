# ZDNLib.vcxproj

Настраивает сборку статической библиотеки.

[Открыть исходный файл](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj)

## Основные блоки

### Тип проекта и входные файлы

- **Что делает.** Указывают, что компилятор собирает библиотеку из `ZDNLib.cpp`.
- **Главные поля или параметры.** Конфигурация, платформа, список исходников и заголовков.
- **Что получается.** Результат сборки — файл библиотеки `.lib`.
- **Где используют.** Его использует линковщик при сборке программы из сгенерированного ASM.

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

[Строки 2–7 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L2-L7)

<details>
<summary>Полный код и пояснения по строкам</summary>

## Что делает файл

Управляет сборкой статической библиотеки.

Тип `StaticLibrary` даёт файл `.lib`. Настройки компиляции и выходная папка зависят от выбранной платформы и конфигурации.

## Зачем он нужен

Задаёт сборку ZDNLib.lib, которую затем использует компоновщик сгенерированной программы.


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
  22      <VCProjectVersion>17.0</VCProjectVersion>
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
- **22** — Описывает настройку или группу `VCProjectVersion`. Значение `17.0`.
- **23** — Описывает настройку или группу `Keyword`. Значение `Win32Proj`.

### Начало файла · часть 2 (24–46)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  24      <ProjectGuid>{64e069b2-c112-48df-8e25-11f4546335d9}</ProjectGuid>
  25      <RootNamespace>ZDNLib</RootNamespace>
  26      <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
  27    </PropertyGroup>
  28    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  29    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
  30      <ConfigurationType>StaticLibrary</ConfigurationType>
  31      <UseDebugLibraries>true</UseDebugLibraries>
  32      <PlatformToolset>v143</PlatformToolset>
  33      <CharacterSet>Unicode</CharacterSet>
  34    </PropertyGroup>
  35    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
  36      <ConfigurationType>StaticLibrary</ConfigurationType>
  37      <UseDebugLibraries>false</UseDebugLibraries>
  38      <PlatformToolset>v143</PlatformToolset>
  39      <WholeProgramOptimization>true</WholeProgramOptimization>
  40      <CharacterSet>Unicode</CharacterSet>
  41    </PropertyGroup>
  42    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
  43      <ConfigurationType>StaticLibrary</ConfigurationType>
  44      <UseDebugLibraries>true</UseDebugLibraries>
  45      <PlatformToolset>v143</PlatformToolset>
  46      <CharacterSet>Unicode</CharacterSet>
```

**Что делает код по строкам**

- **24** — Описывает настройку или группу `ProjectGuid`. Значение `{64e069b2-c112-48df-8e25-11f4546335d9}`.
- **25** — Описывает настройку или группу `RootNamespace`. Значение `ZDNLib`.
- **26** — Описывает настройку или группу `WindowsTargetPlatformVersion`. Значение `10.0`.
- **27** — Закрывает XML-элемент `PropertyGroup`.
- **28** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props"`.
- **29** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration"`.
- **30** — Указывает тип результата сборки. Значение `StaticLibrary`.
- **31** — Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- **32** — Выбирает набор инструментов компилятора. Значение `v143`.
- **33** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **34** — Закрывает XML-элемент `PropertyGroup`.
- **35** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration"`.
- **36** — Указывает тип результата сборки. Значение `StaticLibrary`.
- **37** — Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- **38** — Выбирает набор инструментов компилятора. Значение `v143`.
- **39** — Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- **40** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **41** — Закрывает XML-элемент `PropertyGroup`.
- **42** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration"`.
- **43** — Указывает тип результата сборки. Значение `StaticLibrary`.
- **44** — Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- **45** — Выбирает набор инструментов компилятора. Значение `v143`.
- **46** — Устанавливает набор символов конфигурации. Значение `Unicode`.

### Начало файла · часть 3 (47–69)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  47    </PropertyGroup>
  48    <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
  49      <ConfigurationType>StaticLibrary</ConfigurationType>
  50      <UseDebugLibraries>false</UseDebugLibraries>
  51      <PlatformToolset>v143</PlatformToolset>
  52      <WholeProgramOptimization>true</WholeProgramOptimization>
  53      <CharacterSet>Unicode</CharacterSet>
  54    </PropertyGroup>
  55    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  56    <ImportGroup Label="ExtensionSettings">
  57    </ImportGroup>
  58    <ImportGroup Label="Shared">
  59    </ImportGroup>
  60    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  61      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  62    </ImportGroup>
  63    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  64      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  65    </ImportGroup>
  66    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
  67      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  68    </ImportGroup>
  69    <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
```

**Что делает код по строкам**

- **47** — Закрывает XML-элемент `PropertyGroup`.
- **48** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"`.
- **49** — Указывает тип результата сборки. Значение `StaticLibrary`.
- **50** — Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- **51** — Выбирает набор инструментов компилятора. Значение `v143`.
- **52** — Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- **53** — Устанавливает набор символов конфигурации. Значение `Unicode`.
- **54** — Закрывает XML-элемент `PropertyGroup`.
- **55** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.props"`.
- **56** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionSettings"`.
- **57** — Закрывает XML-элемент `ImportGroup`.
- **58** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="Shared"`.
- **59** — Закрывает XML-элемент `ImportGroup`.
- **60** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- **61** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **62** — Закрывает XML-элемент `ImportGroup`.
- **63** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- **64** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **65** — Закрывает XML-элемент `ImportGroup`.
- **66** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- **67** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **68** — Закрывает XML-элемент `ImportGroup`.
- **69** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.

### Начало файла · часть 4 (70–92)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  70      <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  71    </ImportGroup>
  72    <PropertyGroup Label="UserMacros" />
  73    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'">
  74      <ClCompile>
  75        <WarningLevel>Level3</WarningLevel>
  76        <SDLCheck>true</SDLCheck>
  77        <PreprocessorDefinitions>WIN32;_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  78        <ConformanceMode>true</ConformanceMode>
  79        <PrecompiledHeader>NotUsing</PrecompiledHeader>
  80      </ClCompile>
  81      <Link>
  82        <SubSystem>
  83        </SubSystem>
  84        <GenerateDebugInformation>true</GenerateDebugInformation>
  85      </Link>
  86    </ItemDefinitionGroup>
  87    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  88      <ClCompile>
  89        <WarningLevel>Level3</WarningLevel>
  90        <FunctionLevelLinking>true</FunctionLevelLinking>
  91        <IntrinsicFunctions>true</IntrinsicFunctions>
  92        <SDLCheck>true</SDLCheck>
```

**Что делает код по строкам**

- **70** — Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- **71** — Закрывает XML-элемент `ImportGroup`.
- **72** — Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="UserMacros"`.
- **73** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- **74** — Включает исходник или задаёт параметры его компиляции.
- **75** — Устанавливает уровень предупреждений. Значение `Level3`.
- **76** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **77** — Передаёт макросы препроцессору. Значение `WIN32._DEBUG._LIB.%(PreprocessorDefinitions)`.
- **78** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **79** — Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- **80** — Закрывает XML-элемент `ClCompile`.
- **81** — Открывает параметры компоновки.
- **82** — Описывает настройку или группу `SubSystem`.
- **83** — Закрывает XML-элемент `SubSystem`.
- **84** — Управляет выводом данных для отладчика. Значение `true`.
- **85** — Закрывает XML-элемент `Link`.
- **86** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **87** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- **88** — Включает исходник или задаёт параметры его компиляции.
- **89** — Устанавливает уровень предупреждений. Значение `Level3`.
- **90** — Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- **91** — Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- **92** — Описывает настройку или группу `SDLCheck`. Значение `true`.

### Начало файла · часть 5 (93–115)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
  93        <PreprocessorDefinitions>WIN32;NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  94        <ConformanceMode>true</ConformanceMode>
  95        <PrecompiledHeader>NotUsing</PrecompiledHeader>
  96      </ClCompile>
  97      <Link>
  98        <SubSystem>
  99        </SubSystem>
 100        <GenerateDebugInformation>true</GenerateDebugInformation>
 101      </Link>
 102    </ItemDefinitionGroup>
 103    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
 104      <ClCompile>
 105        <WarningLevel>Level3</WarningLevel>
 106        <SDLCheck>true</SDLCheck>
 107        <PreprocessorDefinitions>_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
 108        <ConformanceMode>true</ConformanceMode>
 109        <PrecompiledHeader>NotUsing</PrecompiledHeader>
 110      </ClCompile>
 111      <Link>
 112        <SubSystem>
 113        </SubSystem>
 114        <GenerateDebugInformation>true</GenerateDebugInformation>
 115      </Link>
```

**Что делает код по строкам**

- **93** — Передаёт макросы препроцессору. Значение `WIN32.NDEBUG._LIB.%(PreprocessorDefinitions)`.
- **94** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **95** — Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- **96** — Закрывает XML-элемент `ClCompile`.
- **97** — Открывает параметры компоновки.
- **98** — Описывает настройку или группу `SubSystem`.
- **99** — Закрывает XML-элемент `SubSystem`.
- **100** — Управляет выводом данных для отладчика. Значение `true`.
- **101** — Закрывает XML-элемент `Link`.
- **102** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **103** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- **104** — Включает исходник или задаёт параметры его компиляции.
- **105** — Устанавливает уровень предупреждений. Значение `Level3`.
- **106** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **107** — Передаёт макросы препроцессору. Значение `_DEBUG._LIB.%(PreprocessorDefinitions)`.
- **108** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **109** — Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- **110** — Закрывает XML-элемент `ClCompile`.
- **111** — Открывает параметры компоновки.
- **112** — Описывает настройку или группу `SubSystem`.
- **113** — Закрывает XML-элемент `SubSystem`.
- **114** — Управляет выводом данных для отладчика. Значение `true`.
- **115** — Закрывает XML-элемент `Link`.

### Начало файла · часть 6 (116–138)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
 116    </ItemDefinitionGroup>
 117    <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
 118      <ClCompile>
 119        <WarningLevel>Level3</WarningLevel>
 120        <FunctionLevelLinking>true</FunctionLevelLinking>
 121        <IntrinsicFunctions>true</IntrinsicFunctions>
 122        <SDLCheck>true</SDLCheck>
 123        <PreprocessorDefinitions>NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
 124        <ConformanceMode>true</ConformanceMode>
 125        <PrecompiledHeader>NotUsing</PrecompiledHeader>
 126      </ClCompile>
 127      <Link>
 128        <SubSystem>
 129        </SubSystem>
 130        <GenerateDebugInformation>true</GenerateDebugInformation>
 131      </Link>
 132    </ItemDefinitionGroup>
 133    <ItemGroup>
 134      <ClCompile Include="ZDNLib.cpp" />
 135    </ItemGroup>
 136    <ItemGroup>
 137      <ClInclude Include="ZDNLib.h" />
 138    </ItemGroup>
```

**Что делает код по строкам**

- **116** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **117** — Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- **118** — Включает исходник или задаёт параметры его компиляции.
- **119** — Устанавливает уровень предупреждений. Значение `Level3`.
- **120** — Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- **121** — Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- **122** — Описывает настройку или группу `SDLCheck`. Значение `true`.
- **123** — Передаёт макросы препроцессору. Значение `NDEBUG._LIB.%(PreprocessorDefinitions)`.
- **124** — Описывает настройку или группу `ConformanceMode`. Значение `true`.
- **125** — Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- **126** — Закрывает XML-элемент `ClCompile`.
- **127** — Открывает параметры компоновки.
- **128** — Описывает настройку или группу `SubSystem`.
- **129** — Закрывает XML-элемент `SubSystem`.
- **130** — Управляет выводом данных для отладчика. Значение `true`.
- **131** — Закрывает XML-элемент `Link`.
- **132** — Закрывает XML-элемент `ItemDefinitionGroup`.
- **133** — Описывает настройку или группу `ItemGroup`.
- **134** — Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDNLib.cpp"`.
- **135** — Закрывает XML-элемент `ItemGroup`.
- **136** — Описывает настройку или группу `ItemGroup`.
- **137** — Регистрирует заголовок в проекте. Атрибуты `Include="ZDNLib.h"`.
- **138** — Закрывает XML-элемент `ItemGroup`.

### Начало файла · часть 7 (139–142)

**Зачем** — Этот список помогает MSBuild определить, какие файлы или проекты входят в сборку.

```text
 139    <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
 140    <ImportGroup Label="ExtensionTargets">
 141    </ImportGroup>
 142  </Project>
```

**Что делает код по строкам**

- **139** — Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.targets"`.
- **140** — Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionTargets"`.
- **141** — Закрывает XML-элемент `ImportGroup`.
- **142** — Закрывает XML-элемент `Project`.

</details>
