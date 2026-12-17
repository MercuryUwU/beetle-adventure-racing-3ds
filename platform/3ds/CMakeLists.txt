# Beetle Adventure Racing (BeetleRecomp) for the Nintendo 3DS on rt64-3ds. Boot-test build.
cmake_minimum_required(VERSION 3.20)
project(BeetleRecomp3DS LANGUAGES C CXX ASM)

set(BAR_ROOT "${CMAKE_CURRENT_LIST_DIR}/../..")
set(RT64_3DS_DIR "${BAR_ROOT}/lib/rt64-3ds" CACHE PATH "rt64-3ds checkout")
set(RT64_3DS_NMR_DIR "${BAR_ROOT}/lib/N64ModernRuntime")
add_subdirectory("${RT64_3DS_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/rt64-3ds")

set(GEN_INCLUDES "${RT64_3DS_NMR_DIR}/N64Recomp/include" "${RT64_3DS_NMR_DIR}/ultramodern/include" "${RT64_3DS_NMR_DIR}/librecomp/include")
file(GLOB FUNC_SOURCES CONFIGURE_DEPENDS "${BAR_ROOT}/RecompiledFuncs/*.c")
add_library(RecompiledFuncs STATIC ${FUNC_SOURCES} "${BAR_ROOT}/RecompiledFuncs/lookup.cpp")
target_include_directories(RecompiledFuncs PRIVATE "${BAR_ROOT}/RecompiledFuncs" ${GEN_INCLUDES})
target_compile_options(RecompiledFuncs PRIVATE
    -O2 -fno-strict-aliasing -funwind-tables -w -Wno-implicit-function-declaration -Wno-error=implicit-function-declaration
    $<$<COMPILE_LANGUAGE:C>:-include> $<$<COMPILE_LANGUAGE:C>:${CMAKE_CURRENT_LIST_DIR}/bar_host_protos.h>)

set(BAR_SRC "${BAR_ROOT}/src/main")
add_executable(BeetleRecomp3DS
    main_3ds.cpp
    bar_3ds_glue.cpp
    "${BAR_SRC}/os_unimpl_stubs.cpp"
    "${BAR_SRC}/register_overlays.cpp"
    "${BAR_SRC}/overlay_bridge.cpp"
    "${BAR_SRC}/hw_stubs.cpp"
    "${BAR_SRC}/bar_pi.cpp"
    "${BAR_SRC}/bar_config.cpp"
    "${BAR_SRC}/bar_frustum.cpp"
    "${BAR_ROOT}/rsp/aspMain.cpp"
)
target_include_directories(BeetleRecomp3DS PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/shim" "${CMAKE_CURRENT_LIST_DIR}" "${BAR_ROOT}/src" "${BAR_ROOT}/RecompiledFuncs"
    "${RT64_3DS_DIR}/src/platform" ${GEN_INCLUDES} "${RT64_3DS_NMR_DIR}/thirdparty")
target_compile_options(BeetleRecomp3DS PRIVATE -O2 -Wno-unused-parameter -fno-strict-aliasing)
set_source_files_properties("${BAR_ROOT}/rsp/aspMain.cpp" PROPERTIES COMPILE_OPTIONS "-O3;-fno-strict-aliasing")
target_link_libraries(BeetleRecomp3DS PRIVATE recomp_3ds rt64_3ds RecompiledFuncs ultramodern librecomp citro3d ctru m)
target_link_options(BeetleRecomp3DS PRIVATE "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/BeetleRecomp3DS.map")

set(BAR_TITLE "Beetle Adventure Racing!")
set(BAR_DESC "Native build 0.3")
add_3dsx(BeetleRecomp3DS TITLE "${BAR_TITLE}" DESCRIPTION "${BAR_DESC}" ICON "${CMAKE_CURRENT_LIST_DIR}/icon.png")
include("${RT64_3DS_DIR}/cmake/Cia.cmake")
add_cia(BeetleRecomp3DS RSF "${RT64_3DS_DIR}/cia/template.rsf" TITLE "${BAR_TITLE}" PRODUCT "BARRECOMP" UNIQUEID 0xF8B02
        ICON "${CMAKE_CURRENT_LIST_DIR}/icon.png" DESCRIPTION "${BAR_DESC}"
        OLD3DS_MODE 80MB)
