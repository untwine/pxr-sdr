configure_file(
    pxr/sdr/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/sdr/pxr.h
    @ONLY
)

add_library(sdr
    pxr/sdr/debugCodes.cpp
    pxr/sdr/declare.cpp
    pxr/sdr/discoveryPlugin.cpp
    pxr/sdr/filesystemDiscovery.cpp
    pxr/sdr/filesystemDiscoveryHelpers.cpp
    pxr/sdr/parserPlugin.cpp
    pxr/sdr/registry.cpp
    pxr/sdr/sdfTypeIndicator.cpp
    pxr/sdr/shaderMetadataHelpers.cpp
    pxr/sdr/shaderNode.cpp
    pxr/sdr/shaderNodeMetadata.cpp
    pxr/sdr/shaderNodeQuery.cpp
    pxr/sdr/shaderNodeQueryUtils.cpp
    pxr/sdr/shaderProperty.cpp
    pxr/sdr/shaderPropertyMetadata.cpp
)

target_include_directories(sdr
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(sdr PUBLIC cxx_std_17)

target_link_libraries(sdr
    PUBLIC
        pxr::arch
        pxr::plug
        pxr::trace
        pxr::tf
        pxr::vt
        pxr::work
        pxr::ar
        pxr::sdf
)

if(NOT WIN32 AND NOT SKBUILD)
    set_target_properties(sdr PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(sdr
        PRIVATE
            pxr/sdr/moduleDeps.cpp
    )

    target_link_libraries(sdr
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(sdr
        PRIVATE
            pxr/sdr/pch.h
    )
endif()

if(MSVC)
    target_compile_options(sdr PRIVATE /bigobj)
endif()

set_target_properties(sdr
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrSdr"
)

target_compile_definitions(sdr
    PRIVATE
        SDR_EXPORTS=1
        MFB_PACKAGE_MODULE=Sdr
        MFB_PACKAGE_NAME=sdr
        MFB_ALT_PACKAGE_NAME=sdr
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/sdr/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/sdr/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:sdr>")
configure_file(pxr/sdr/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:sdr>/usd/sdr/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

install(
    FILES "$<TARGET_FILE_DIR:sdr>/usd/sdr/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

target_sources(sdr
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/sdr/pxr.h
            pxr/sdr/api.h
            pxr/sdr/debugCodes.h
            pxr/sdr/declare.h
            pxr/sdr/discoveryPlugin.h
            pxr/sdr/filesystemDiscovery.h
            pxr/sdr/filesystemDiscoveryHelpers.h
            pxr/sdr/parserPlugin.h
            pxr/sdr/registry.h
            pxr/sdr/sdfTypeIndicator.h
            pxr/sdr/shaderMetadataHelpers.h
            pxr/sdr/shaderNode.h
            pxr/sdr/shaderNodeDiscoveryResult.h
            pxr/sdr/shaderNodeMetadata.h
            pxr/sdr/shaderNodeQuery.h
            pxr/sdr/shaderNodeQueryUtils.h
            pxr/sdr/shaderProperty.h
            pxr/sdr/shaderPropertyMetadata.h
)

install(
    TARGETS sdr EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-sdr-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-sdr
)
