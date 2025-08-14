cmake_minimum_required(VERSION 3.12)
project(DebugWatcher CXX)

add_executable(DebugWatcher DebugWatcher.cpp)

set_target_properties(DebugWatcher PROPERTIES CXX_EXTENSIONS OFF)
target_compile_features(DebugWatcher PRIVATE cxx_std_14)

target_compile_options(DebugWatcher PRIVATE /W4)

target_link_libraries(DebugWatcher PRIVATE dbgeng)
