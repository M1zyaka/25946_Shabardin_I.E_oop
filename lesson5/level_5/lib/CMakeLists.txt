# 5.II, 5.V. Отдельная библиотека с шаблонами в заголовке.
add_library(average INTERFACE)
target_include_directories(average INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
