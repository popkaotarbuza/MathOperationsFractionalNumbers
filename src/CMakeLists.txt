cmake_minimum_required(VERSION 3.10)  # Используем более современную версию CMake

project(MainProgram)

# Исходные файлы для разных библиотек
set(SOURCE_EXE main.cpp)

# Для каждой библиотеки свой набор исходных файлов
set(SOURCE_LIB_EXPRESSION Expression.cpp)
set(SOURCE_LIB_LONGFLOATNUMBER LongFloatNumber.cpp)
set(SOURCE_LIB_ERROR Error.cpp)

# Создание статических библиотек
add_library(Expression STATIC ${SOURCE_LIB_EXPRESSION})
add_library(LongFloatNumber STATIC ${SOURCE_LIB_LONGFLOATNUMBER})
add_library(Error STATIC ${SOURCE_LIB_ERROR})

# Создание исполнимого файла
add_executable(main ${SOURCE_EXE})

# Линковка с библиотеками
target_link_libraries(main Expression LongFloatNumber Error)

set_target_properties(
	main PROPERTIES
	CXX_STANDART 11
	CXX_STANDART_REQUIRED ON
)
