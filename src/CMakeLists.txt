add_library(
  ${libappstate} STATIC
  "appstate.cpp"
)

target_include_directories(
  ${libappstate} PUBLIC
  ${PROJECT_INCLUDE_DIR}
)

# add_library(
#   ${libacommun} INTERFACE
#   "${PROJECT_INCLUDE_DIR}/commun.hpp"
# )

# target_include_directories(
#   ${libacommun} PUBLIC
#   ${PROJECT_INCLUDE_DIR}/incl
# )

add_executable(${exec} main.cpp)