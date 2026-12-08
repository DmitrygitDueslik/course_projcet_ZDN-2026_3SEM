# ZDNLib.vcxproj

Настраивает сборку статической библиотеки.

[Открыть исходный файл](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj)

## Назначение настроек

### Тип проекта и входные файлы

- **Что делает.** Указывают, что компилятор собирает библиотеку из `ZDNLib.cpp`.
- **Главные поля или параметры.** Конфигурация, платформа, список исходников и заголовков.
- **Что получается.** Результат сборки — файл библиотеки `.lib`.
- **Где используют.** Его использует линковщик при сборке программы из сгенерированного ASM.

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

[Строки 1–13 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L1-L13)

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
  <VCProjectVersion>17.0</VCProjectVersion>
  <Keyword>Win32Proj</Keyword>
  <ProjectGuid>{64e069b2-c112-48df-8e25-11f4546335d9}</ProjectGuid>
  <RootNamespace>ZDNLib</RootNamespace>
  <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
```

- Указывает платформу. Значение `x64`.
- Описывает сочетание платформы и конфигурации. Атрибуты `Include="Release|x64"`.
- Указывает конфигурацию сборки. Значение `Release`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="Globals"`.
- Описывает настройку или группу `VCProjectVersion`. Значение `17.0`.
- Описывает настройку или группу `Keyword`. Значение `Win32Proj`.
- Описывает настройку или группу `ProjectGuid`. Значение `{64e069b2-c112-48df-8e25-11f4546335d9}`.
- Описывает настройку или группу `RootNamespace`. Значение `ZDNLib`.
- Описывает настройку или группу `WindowsTargetPlatformVersion`. Значение `10.0`.
- Пары конфигурации и платформы дают варианты сборки в Visual Studio.

[Строки 14–26 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L14-L26)

#### Блок 3. Подключаем правила сборки C++

```xml
</PropertyGroup>
<Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
  <ConfigurationType>StaticLibrary</ConfigurationType>
  <UseDebugLibraries>true</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
  <ConfigurationType>StaticLibrary</ConfigurationType>
  <UseDebugLibraries>false</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <WholeProgramOptimization>true</WholeProgramOptimization>
```

- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props"`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration"`.
- Указывает тип результата сборки. Значение `StaticLibrary`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- Выбирает набор инструментов компилятора. Значение `v143`.
- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration"`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- `ConfigurationType` показывает, собирается ли EXE или статическая библиотека. От этого зависит итоговый файл проекта.
- `PlatformToolset` выбирает набор компилятора и линковщика. Конфигурация и платформа рядом определяют, для какой сборки применяется эта настройка.

[Строки 27–39 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L27-L39)

#### Блок 4. Готовим данные и выполняем следующий шаг

```xml
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
  <ConfigurationType>StaticLibrary</ConfigurationType>
  <UseDebugLibraries>true</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <CharacterSet>Unicode</CharacterSet>
</PropertyGroup>
<PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
  <ConfigurationType>StaticLibrary</ConfigurationType>
  <UseDebugLibraries>false</UseDebugLibraries>
  <PlatformToolset>v143</PlatformToolset>
  <WholeProgramOptimization>true</WholeProgramOptimization>
```

- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration"`.
- Указывает тип результата сборки. Значение `StaticLibrary`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `true`.
- Выбирает набор инструментов компилятора. Значение `v143`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration"`.
- Описывает настройку или группу `UseDebugLibraries`. Значение `false`.
- Описывает настройку или группу `WholeProgramOptimization`. Значение `true`.
- `ConfigurationType` показывает, собирается ли EXE или статическая библиотека. От этого зависит итоговый файл проекта.
- `PlatformToolset` выбирает набор компилятора и линковщика. Конфигурация и платформа рядом определяют, для какой сборки применяется эта настройка.

[Строки 40–52 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L40-L52)

#### Блок 5. Подключаем правила сборки C++

```xml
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
```

- Устанавливает набор символов конфигурации. Значение `Unicode`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.props"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionSettings"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="Shared"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- `Import` подключает общие настройки сборки C++. Это позволяет пользоваться стандартными правилами компиляции и линковки.

[Строки 53–65 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L53-L65)

#### Блок 6. Подключаем правила сборки C++

```xml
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
    <PreprocessorDefinitions>WIN32;_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
    <ConformanceMode>true</ConformanceMode>
```

- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- Описывает настройку или группу `PropertyGroup`. Атрибуты `Label="UserMacros"`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"`.
- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `WIN32._DEBUG._LIB.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- `Import` подключает общие настройки сборки C++. Это позволяет пользоваться стандартными правилами компиляции и линковки.

[Строки 66–78 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L66-L78)

#### Блок 7. Задаём параметры выбранной сборки

```xml
    <PrecompiledHeader>NotUsing</PrecompiledHeader>
  </ClCompile>
  <Link>
    <SubSystem>
    </SubSystem>
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
  <ClCompile>
    <WarningLevel>Level3</WarningLevel>
    <FunctionLevelLinking>true</FunctionLevelLinking>
    <IntrinsicFunctions>true</IntrinsicFunctions>
```

- Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- Описывает настройку или группу `SubSystem`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|Win32'"`.
- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- Настройка предкомпилированного заголовка говорит, должен ли компилятор использовать заранее подготовленные объявления.

[Строки 79–91 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L79-L91)

#### Блок 8. Задаём параметры выбранной сборки

```xml
    <SDLCheck>true</SDLCheck>
    <PreprocessorDefinitions>WIN32;NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
    <ConformanceMode>true</ConformanceMode>
    <PrecompiledHeader>NotUsing</PrecompiledHeader>
  </ClCompile>
  <Link>
    <SubSystem>
    </SubSystem>
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
  <ClCompile>
```

- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `WIN32.NDEBUG._LIB.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- Описывает настройку или группу `SubSystem`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Debug|x64'"`.
- Включает исходник или задаёт параметры его компиляции.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- Настройка предкомпилированного заголовка говорит, должен ли компилятор использовать заранее подготовленные объявления.

[Строки 92–104 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L92-L104)

#### Блок 9. Задаём параметры выбранной сборки

```xml
    <WarningLevel>Level3</WarningLevel>
    <SDLCheck>true</SDLCheck>
    <PreprocessorDefinitions>_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
    <ConformanceMode>true</ConformanceMode>
    <PrecompiledHeader>NotUsing</PrecompiledHeader>
  </ClCompile>
  <Link>
    <SubSystem>
    </SubSystem>
    <GenerateDebugInformation>true</GenerateDebugInformation>
  </Link>
</ItemDefinitionGroup>
<ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
```

- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `_DEBUG._LIB.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- Описывает настройку или группу `SubSystem`.
- Управляет выводом данных для отладчика. Значение `true`.
- Описывает настройку или группу `ItemDefinitionGroup`. Атрибуты `Condition="'$(Configuration)|$(Platform)'=='Release|x64'"`.
- Настройки в этой группе относятся к указанным конфигурации и платформе. Например, правила Debug x86 могут отличаться от правил Release.
- Настройка предкомпилированного заголовка говорит, должен ли компилятор использовать заранее подготовленные объявления.

[Строки 105–117 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L105-L117)

#### Блок 10. Готовим данные и выполняем следующий шаг

```xml
<ClCompile>
  <WarningLevel>Level3</WarningLevel>
  <FunctionLevelLinking>true</FunctionLevelLinking>
  <IntrinsicFunctions>true</IntrinsicFunctions>
  <SDLCheck>true</SDLCheck>
  <PreprocessorDefinitions>NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
  <ConformanceMode>true</ConformanceMode>
  <PrecompiledHeader>NotUsing</PrecompiledHeader>
</ClCompile>
<Link>
  <SubSystem>
  </SubSystem>
  <GenerateDebugInformation>true</GenerateDebugInformation>
```

- Включает исходник или задаёт параметры его компиляции.
- Устанавливает уровень предупреждений. Значение `Level3`.
- Описывает настройку или группу `FunctionLevelLinking`. Значение `true`.
- Описывает настройку или группу `IntrinsicFunctions`. Значение `true`.
- Описывает настройку или группу `SDLCheck`. Значение `true`.
- Передаёт макросы препроцессору. Значение `NDEBUG._LIB.%(PreprocessorDefinitions)`.
- Описывает настройку или группу `ConformanceMode`. Значение `true`.
- Выбирает режим предкомпилированных заголовков. Значение `NotUsing`.
- Описывает настройку или группу `SubSystem`.
- Управляет выводом данных для отладчика. Значение `true`.
- Настройка предкомпилированного заголовка говорит, должен ли компилятор использовать заранее подготовленные объявления.
- `SubSystem` определяет способ запуска Windows-программы. Для консольного приложения нужен консольный вход.

[Строки 118–130 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L118-L130)

#### Блок 11. Указываем исходники и заголовки проекта

```xml
    </Link>
  </ItemDefinitionGroup>
  <ItemGroup>
    <ClCompile Include="ZDNLib.cpp" />
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="ZDNLib.h" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets">
  </ImportGroup>
</Project>
```

- Описывает настройку или группу `ItemGroup`.
- Включает исходник или задаёт параметры его компиляции. Атрибуты `Include="ZDNLib.cpp"`.
- Регистрирует заголовок в проекте. Атрибуты `Include="ZDNLib.h"`.
- Подключает правила сборки MSBuild. Атрибуты `Project="$(VCTargetsPath)\Microsoft.Cpp.targets"`.
- Описывает настройку или группу `ImportGroup`. Атрибуты `Label="ExtensionTargets"`.
- Каждая строка `ClCompile Include` добавляет исходник к сборке. Из него получается объектный файл, который затем использует линковщик.
- `ClInclude` указывает заголовки проекта. Компилятор подставляет их в исходники через `#include`, поэтому отдельного объектного файла для заголовка нет.

[Строки 131–142 в исходнике](../../ZDN-2026/ZDNLib/ZDNLib.vcxproj#L131-L142)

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
    <VCProjectVersion>17.0</VCProjectVersion>
    <Keyword>Win32Proj</Keyword>
    <ProjectGuid>{64e069b2-c112-48df-8e25-11f4546335d9}</ProjectGuid>
    <RootNamespace>ZDNLib</RootNamespace>
    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'" Label="Configuration">
    <ConfigurationType>StaticLibrary</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'" Label="Configuration">
    <ConfigurationType>StaticLibrary</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <WholeProgramOptimization>true</WholeProgramOptimization>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
    <ConfigurationType>StaticLibrary</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
    <CharacterSet>Unicode</CharacterSet>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
    <ConfigurationType>StaticLibrary</ConfigurationType>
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
      <PreprocessorDefinitions>WIN32;_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <PrecompiledHeader>NotUsing</PrecompiledHeader>
    </ClCompile>
    <Link>
      <SubSystem>
      </SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|Win32'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>WIN32;NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <PrecompiledHeader>NotUsing</PrecompiledHeader>
    </ClCompile>
    <Link>
      <SubSystem>
      </SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>_DEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <PrecompiledHeader>NotUsing</PrecompiledHeader>
    </ClCompile>
    <Link>
      <SubSystem>
      </SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <ClCompile>
      <WarningLevel>Level3</WarningLevel>
      <FunctionLevelLinking>true</FunctionLevelLinking>
      <IntrinsicFunctions>true</IntrinsicFunctions>
      <SDLCheck>true</SDLCheck>
      <PreprocessorDefinitions>NDEBUG;_LIB;%(PreprocessorDefinitions)</PreprocessorDefinitions>
      <ConformanceMode>true</ConformanceMode>
      <PrecompiledHeader>NotUsing</PrecompiledHeader>
    </ClCompile>
    <Link>
      <SubSystem>
      </SubSystem>
      <GenerateDebugInformation>true</GenerateDebugInformation>
    </Link>
  </ItemDefinitionGroup>
  <ItemGroup>
    <ClCompile Include="ZDNLib.cpp" />
  </ItemGroup>
  <ItemGroup>
    <ClInclude Include="ZDNLib.h" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets">
  </ImportGroup>
</Project>
```

</details>
