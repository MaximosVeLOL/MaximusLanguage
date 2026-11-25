# CMakeList.txt : CMake project for UnisonProg, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

add_subdirectory(implementation)
project ("UnisonProg")

# Add source to this project's executable.
add_executable (UnisonProg "source/main.cpp" "source/lexiler.cpp" "source/runtime.cpp")
target_include_directories(UnisonProg PRIVATE include)
target_link_libraries(UnisonProg PRIVATE UnisonStandardLib)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET UnisonProg PROPERTY CXX_STANDARD 26)
endif()

# TODO: Add tests and install targets if needed.
