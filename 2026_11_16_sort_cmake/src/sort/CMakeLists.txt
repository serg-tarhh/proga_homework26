add_library(sort SHARED sort.cpp sort.hpp)
set_target_properties(sort PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_include_directories(sort PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
