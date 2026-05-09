cmake_minimum_required(VERSION 3.10)

project(
  P2  # 项目名称
  LANGUAGES C
  VERSION 3
  DESCRIPTION "A SDL2 project"
)

# 设置 C 语言标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 编译选项
add_compile_options(
  # 基础警告
  -Wall

  # 警告视为错误
  -Werror

  # 可能未初始化警告
  -Werror=maybe-uninitialized

  # 数组访问是否越界
  -Warray-bounds

  # 禁止空参数列表
  -Wstrict-prototypes

  # 调试标记
  -g
)

# 设置输出文件夹
set(
  CMAKE_RUNTIME_OUTPUT_DIRECTORY
  "${CMAKE_BINARY_DIR}/.."
)

#### 源码管理 ####
# 模块化管理
# set(SOURCES
#   src/bullet.c
#   src/draw.c
#   src/entity.c
#   src/entity_group.c
#   src/init.c
#   src/input.c
#   src/list.c
#   src/main.c
#   src/player.c
#   src/player_entity.c
#   src/queue.c
#   src/shooter.c
#   src/shooter_group.c
#   src/stage.c
#   src/vector.c
# )
# 整体管理
file(GLOB SOURCES "src/*.c")
#### 源码管理 ####

# 使用 FindPkgConfig 搜索 SDL 相关库
include(FindPkgConfig)
pkg_search_module(SDL2 REQUIRED sdl2)
pkg_search_module(SDL2_MIXER REQUIRED SDL2_mixer)
pkg_search_module(SDL2_IMAGE REQUIRED SDL2_image)
pkg_search_module(SDL2_TTF REQUIRED SDL2_ttf)

# 为添加的 SDL 库添加 include 目录
include_directories(
  ${SDL2_INCLUDE_DIRS}
  ${SDL2_MIXER_INCLUDE_DIRS}
  ${SDL2_IMAGE_INCLUDE_DIRS}
  ${SDL2_TTF_INCLUDE_DIRS}
)

# 添加可执行文件
add_executable(${CMAKE_PROJECT_NAME}
  WIN32
  ${SOURCES}
)

# 链接库
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
  ${SDL2_LIBRARIES}
  ${SDL2_MIXER_LIBRARIES}
  ${SDL2_IMAGE_LIBRARIES}
  ${SDL2_TTF_LIBRARIES}
  m
)
