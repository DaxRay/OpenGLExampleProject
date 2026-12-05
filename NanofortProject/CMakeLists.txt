add_executable(NanofortProject
  NanofortProject.cpp
  Camera.cpp
  Renderer.cpp
  ShaderProgram.cpp
  Window.cpp
  PointReader.cpp
  Point.cpp)
if(WIN32)
  target_compile_definitions(NanofortProject PRIVATE NOMINMAX)
endif()
if(MSVC)
  target_compile_options(NanofortProject PRIVATE /W4 /utf-8)
endif()

set(POINT_DATA_DIR "${CMAKE_CURRENT_BINARY_DIR}/data")
file(MAKE_DIRECTORY "${POINT_DATA_DIR}")
if(NOT EXISTS "${POINT_DATA_DIR}/detail.xyzn")
  execute_process(
    COMMAND "${CMAKE_COMMAND}" -E tar xf "${CMAKE_SOURCE_DIR}/data/detail.zip"
    WORKING_DIRECTORY "${POINT_DATA_DIR}"
    RESULT_VARIABLE DATA_RESULT)
  if(NOT DATA_RESULT EQUAL 0)
    message(FATAL_ERROR "Cannot extract detail.zip")
  endif()
endif()
target_compile_definitions(NanofortProject PRIVATE
  SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders")

add_custom_command(TARGET NanofortProject POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different
    "${POINT_DATA_DIR}/detail.xyzn"
    "$<TARGET_FILE_DIR:NanofortProject>/detail.xyzn")
option(USE_DEFAULT_POINT_FILE "Use detail.xyzn without prompting" OFF)
if(USE_DEFAULT_POINT_FILE)
  target_compile_definitions(NanofortProject PRIVATE USE_DEFAULT_POINT_FILE)
endif()

add_custom_target(run
  COMMAND "$<TARGET_FILE:NanofortProject>"
  WORKING_DIRECTORY "$<TARGET_FILE_DIR:NanofortProject>"
  DEPENDS NanofortProject
  USES_TERMINAL)
