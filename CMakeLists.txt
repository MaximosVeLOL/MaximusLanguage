# CMakeList.txt : CMake project for MaximusLanguage, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project (MaximusLanguage)

add_library(MaximusLanguage SHARED "source/lexiler.cpp")
target_include_directories(MaximusLanguage PUBLIC include)


 set_property(TARGET MaximusLanguage PROPERTY CXX_STANDARD 23)

# Add source to this project's executable.
add_executable(ML_Compiler "source/compiler.cpp")
target_link_libraries(ML_Compiler PRIVATE MaximusLanguage)

 set_property(TARGET ML_Compiler PROPERTY CXX_STANDARD 23)




# TODO: Add tests and install targets if needed.
