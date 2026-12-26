# codbo - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(codbo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(CODBO_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/error_log.cpp
    src/frame_limit.cpp
    src/glyph_trace.cpp
    src/route_anchor.cpp
    src/xdk_natives.cpp
)

if(WIN32)
    add_executable(codbo WIN32 ${CODBO_SOURCES})
else()
    add_executable(codbo ${CODBO_SOURCES})
endif()

rexglue_setup_target(codbo)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(CODBO_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${CODBO_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(codbo PRIVATE any360_host_rexglue)
# The C runtime functions Any360 has natives for, found in the generated code by their instructions (Any360's
# tools/xdk_crt.py) and bound at build time; those src/xdk_natives.cpp binds itself are left out.
any360_bind_xdk_crt(codbo "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
# The title's D3D device layout (codbo_d3d::kLayout), written at build time from Any360's titles/codbo/d3d_layout.json
# into the build folder (Any360's tools/d3d_layout_header.py).
any360_d3d_layout(codbo codbo "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
# D3DDevice_CreateTexture, found by its instructions (Any360's tools/d3d_textures.py) and bound at build time with its
# self-test case; it runs natively with --any360_xdk_unchecked until its in-game check.
any360_bind_d3d_textures(codbo "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")

# -DCODBO_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(CODBO_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(CODBO_ASAN)
  foreach(_asan_target codbo any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  target_link_options(codbo PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(codbo PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET codbo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:codbo>
        VERBATIM)
    endif()
  endforeach()
endif()
