cmake_minimum_required(VERSION 3.16)

project(CppExpression LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

# Bibliotheque : classes du modele Expression, partagees par tous les groupes.
# Chaque groupe ajoute ici ses fichiers (voir INTERFACES.md).
add_library(expression STATIC
    include/Expression.h               src/Expression.cpp
    include/Constante.h                src/Constante.cpp
    include/OperateurBinaire.h         src/OperateurBinaire.cpp
    include/operateurs/Addition.h      src/operateurs/Addition.cpp
    include/operateurs/Soustraction.h  src/operateurs/Soustraction.cpp
    include/operateurs/Multiplication.h src/operateurs/Multiplication.cpp
    include/operateurs/Division.h      src/operateurs/Division.cpp
    include/ExpressionManager.h
    include/saisie/ParseurNPI.h        src/saisie/ParseurNPI.cpp
)
target_include_directories(expression PUBLIC include)

if(MSVC)
    target_compile_options(expression PRIVATE /W4)
else()
    target_compile_options(expression PRIVATE -Wall -Wextra)
endif()

# Application Qt en console
add_executable(CppExpression src/main.cpp)
target_link_libraries(CppExpression PRIVATE expression Qt${QT_VERSION_MAJOR}::Core)

include(GNUInstallDirs)
install(TARGETS CppExpression
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Tests (lancer avec : ctest --output-on-failure)
enable_testing()

add_executable(tests_expression tests/test_cas_utilisation.cpp)
target_link_libraries(tests_expression PRIVATE expression)
add_test(NAME cas_utilisation COMMAND tests_expression)

add_executable(tests_integration tests/test_integration.cpp)
target_link_libraries(tests_integration PRIVATE expression)
add_test(NAME integration COMMAND tests_integration)

add_executable(tests_parseur_npi tests/test_parseur_npi.cpp)
target_link_libraries(tests_parseur_npi PRIVATE expression)
add_test(NAME parseur_npi COMMAND tests_parseur_npi)
