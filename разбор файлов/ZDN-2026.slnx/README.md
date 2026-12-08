# ZDN-2026.slnx

Описывает решение Visual Studio.

[Открыть исходный файл](../../ZDN-2026/ZDN-2026.slnx)

## Назначение настроек

### Проекты и порядок сборки

- **Что делает.** Объединяют транслятор и библиотеку в одном решении.
- **Главные поля или параметры.** Пути к обоим проектам, платформы и зависимость сборки.
- **Что получается.** Visual Studio открывает оба проекта и может собрать их в установленном порядке.
- **Где используют.** Для показа из MASM и библиотеки нужны совместимые сборки x86.

## Настройки по порядку

#### Блок 1. Готовим данные и выполняем следующий шаг

```xml
<Solution>
  <Configurations>
    <Platform Name="x64" />
    <Platform Name="x86" />
  </Configurations>
  <Project Path="Project1/Project1.vcxproj" Id="9d568f95-e980-46be-8854-0147bcea198e">
    <BuildDependency Project="ZDNLib/ZDNLib.vcxproj" />
  </Project>
  <Project Path="ZDNLib/ZDNLib.vcxproj" Id="64e069b2-c112-48df-8e25-11f4546335d9" />
</Solution>
```

- Описывает настройку или группу `Solution`.
- Описывает настройку или группу `Configurations`.
- Указывает платформу. Атрибуты `Name="x64"`.
- Указывает платформу. Атрибуты `Name="x86"`.
- Описывает проект. Атрибуты `Path="Project1/Project1.vcxproj" Id="9d568f95-e980-46be-8854-0147bcea198e"`.
- Связывает проект с проектом, который необходимо собрать раньше. Атрибуты `Project="ZDNLib/ZDNLib.vcxproj"`.
- Описывает проект. Атрибуты `Path="ZDNLib/ZDNLib.vcxproj" Id="64e069b2-c112-48df-8e25-11f4546335d9"`.
- `BuildDependency` задаёт порядок. Проект, на который она указывает, собирается раньше зависимого.

[Строки 1–10 в исходнике](../../ZDN-2026/ZDN-2026.slnx#L1-L10)

<details>
<summary>Весь исходный файл целиком</summary>

```xml
<Solution>
  <Configurations>
    <Platform Name="x64" />
    <Platform Name="x86" />
  </Configurations>
  <Project Path="Project1/Project1.vcxproj" Id="9d568f95-e980-46be-8854-0147bcea198e">
    <BuildDependency Project="ZDNLib/ZDNLib.vcxproj" />
  </Project>
  <Project Path="ZDNLib/ZDNLib.vcxproj" Id="64e069b2-c112-48df-8e25-11f4546335d9" />
</Solution>
```

</details>
