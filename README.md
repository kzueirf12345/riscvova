# RISCVOVA

risc-v интерпретатор 

## Сборка

```bash
$ cd /path/to/riscvova
$ cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
$ cmake --build build -j$(nproc)    
$ ./build/riscvova --help
```

## Описание

```
.
├── CMakeLists.txt
├── isa
│   ├── configs/... # yaml конфиги расширений. ЧТобы добавить своё. надо положить сюда конфиг
│   └── extensions # исходники расширений
│       ├── CMakeLists.txt
│       ├── rv32f
│       │   ├── decoder.cpp # сгенерированный файл с экспортируемой функцией создания
│       │   ├── execution.cpp # Так должен называться ваш файл с имплементацией инструкций расширения
│       │   ├── ...
│       ├── rv32i
│       │   ├── ...
│       ├── ...
├── source
│   ├── arg_parser/... # Парсинг аргументов командной строки
│   ├── common/... # Хендлинг ошибок и конфигурация
│   ├── elf_parser/... # Парсит бинарник, проверяет на корреткность.
│   ├── elf_loader/... # Аллоцирует сегменты в gmemory
│   ├── extension_tools/... Вспомогательные штуки, чтобы удобнее писать execution расширений 
│   ├── g_memory/include/g_memory
│   │   ├── GMemory.hpp # Память, которая даёт интерфейсы в виде указателя и стека
│   │   ├── GRegisters.hpp # Integer и float регистры
│   ├── gpu/source
│   │   ├── GPU.cpp #GuestProcessingUnit, executor
│   │   ├── GuestContext.cpp # Контекст передаваемый расширениям
│   │   ├── PrepareGuestStack.cpp # Загрузка аргументов командной строки в гостевой стэк
│   │   └── system_calls
│   │       ├── implementations/... Реализации конкретных сисколов (exit, read, write)
│   │       ├── ISystemCall.cpp
│   │       ├── ISystemCall.hpp
│   │       ├── SystemCallHandler.cpp
│   │       └── SystemCallHandler.hpp
│   ├── isa/include/isa/plugin
│   │               ├── Encoding.hpp # Структуры для описания кодировки инструкций
│   │               ├── ExecutionAction.hpp # Исполнение может вернуть действие, которые здесь описаны (пока связанные только с PC)
│   │               ├── GDecodedInstruction.hpp # Декодированная инстуркция с executor`ом внутри
│   │               ├── IInstructionDecoder.hpp # Интерфейс декодера инструкции (реализуется плагином)
│   │               ├── InstructionExecution.hpp # Тип обхект исполняющего инструкцию
│   │               └── PluginApi.hpp # Апи плагина (IPluginDecoder, типа и функция дял экспорта)
│   └── plugin_manager/... # Менеджер плагинов, подгружает динамические либы расширений и возвращает компиляцию декодеров для единого интерфейса
│   ├── main.cpp
└── tools
    └── decode_gen
        ├── cpp_codegen/... # кодогенерация decoder.cpp 
        ├── __init__.py
        ├── instruction.py # Описание инструкции
        ├── __main__.py
        ├── parser.py # парсер конфигов
        ├── reference_decoder.py # референсный декодер через тупой обход
        ├── requirements.txt # зависимости
        ├── tree.py # Структура дерева разбора инструкций
        └── validator.py #Проверяет overlap инструкций => детерминированность декодинга

```
