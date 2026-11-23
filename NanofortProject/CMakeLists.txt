add_executable(NanofortProject NanofortProject.cpp)
target_compile_definitions(NanofortProject PRIVATE NOMINMAX)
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
  SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
  POINT_DATA_FILE="${POINT_DATA_DIR}/detail.xyzn")
