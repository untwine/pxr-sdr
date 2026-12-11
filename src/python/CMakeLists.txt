add_library(pySdr SHARED
    module.cpp
    wrapDeclare.cpp
    wrapDiscoveryPlugin.cpp
    wrapFilesystemDiscovery.cpp
    wrapFilesystemDiscoveryHelpers.cpp
    wrapRegistry.cpp
    wrapSdfTypeIndicator.cpp
    wrapShaderMetadataHelpers.cpp
    wrapShaderNode.cpp
    wrapShaderNodeDiscoveryResult.cpp
    wrapShaderNodeMetadata.cpp
    wrapShaderNodeQuery.cpp
    wrapShaderNodeQueryUtils.cpp
    wrapShaderProperty.cpp
    wrapShaderPropertyMetadata.cpp
)

set_target_properties(pySdr
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _sdr
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/Sdr"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/Sdr"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/Sdr"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pySdr
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pySdr
    PUBLIC
        sdr
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pySdr_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pySdr_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/Sdr"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pySdr_rpath "${_rpath_prefix}/${_pySdr_libdir_rel}")
    endif()

    set_target_properties(pySdr PROPERTIES
        INSTALL_RPATH "${_pySdr_rpath}"
        INSTALL_RPATH_USE_LINK_PATH TRUE
    )
endif()

if(WIN32)
    set_target_properties(pySdr PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pySdr PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pySdr PRIVATE /bigobj)
endif()

target_compile_definitions(
    pySdr
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=Sdr
        MFB_PACKAGE_NAME=sdr
        MFB_ALT_PACKAGE_NAME=sdr
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pySdr>/__init__.py"
    INPUT "__init__.py"
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pySdr>/shaderParserTestUtils.py"
    INPUT "shaderParserTestUtils.py"
)

install(
    TARGETS pySdr EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/Sdr
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/Sdr
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/Sdr
)
install(
    FILES shaderParserTestUtils.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/Sdr
)
