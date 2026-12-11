if (WIN32)
    # Patch CMake's 'add_test' to extend the DLL search path on Windows. Use the
    # target name associated with the test, if it is also a CMake target.

    macro(add_test)
        _add_test(${ARGV})

        cmake_parse_arguments("" "" "NAME" "" ${ARGV})
        if (TARGET ${_NAME})
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:${_NAME}>)
        else()
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:pySdr>)
        endif()
        set(DLL_DIRS
            ${DLL_DIRS}
            "${onetbb_LIB_DIRS_RELEASE}"
            "${onetbb_BIN_DIRS_RELEASE}"
        )
        set_tests_properties(${_NAME}
            PROPERTIES ENVIRONMENT
            "PATH=$<JOIN:$<SHELL_PATH:${DLL_DIRS}>,\;>")
    endmacro()
endif()

add_subdirectory(plugins)

# Test scripts are laid out per configuration, mirroring upstream's installed
# 'tests' directory.
set(_testDir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

set(PATH_SEP $<IF:$<BOOL:${WIN32}>,$<SEMICOLON>,:>)

set(_plugins
    "$<TARGET_FILE_DIR:sdr>/usd/sdr/resources/plugInfo_$<CONFIG>.json"
    "$<TARGET_FILE_DIR:pxr::ar>/usd/ar/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::sdf>/usd/sdf/resources/plugInfo.json"
)

set(_pythonPath
    "$<TARGET_FILE_DIR:pxr::pyTf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyGf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTrace>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTs>/../.."
    "$<TARGET_FILE_DIR:pxr::pyVt>/../.."
    "$<TARGET_FILE_DIR:pxr::pyWork>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPlug>/../.."
    "$<TARGET_FILE_DIR:pxr::pyAr>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdf>/../.."
    "$<TARGET_FILE_DIR:pySdr>/../.."
)

list(JOIN _plugins "${PATH_SEP}" _plugins)
list(JOIN _pythonPath "${PATH_SEP}" _pythonPath)

set(testWrapper
    "${Python_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/testWrapper.py"
    "--env-var=PXR_PLUGINPATH_NAME=${_plugins}"
)

add_executable(testSdrShaderMetadata testSdrShaderMetadata.cpp)
target_link_libraries(testSdrShaderMetadata PUBLIC pxr::gf pxr::sdf sdr pxr::tf pxr::vt)
add_test(NAME testSdrShaderMetadata
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testSdrShaderMetadata>"
)

add_executable(testSdrParseValue testSdrParseValue.cpp)
target_link_libraries(testSdrParseValue PUBLIC pxr::gf pxr::sdf sdr pxr::tf pxr::vt)
add_test(NAME testSdrParseValue
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testSdrParseValue>"
)

if(BUILD_PYTHON_BINDINGS)
    set(_scripts
        testSdrFilesystemDiscovery.py
        testSdrRegistry.py
        testSdrVersion.py
    )
    foreach(_script ${_scripts})
        file(GENERATE OUTPUT "${_testDir}/${_script}" INPUT "${_script}")
    endforeach()

    list(APPEND testWrapper
        "--env-var=PYTHONPATH=${_pythonPath}"
    )

    add_test(NAME testSdrFilesystemDiscovery
        COMMAND ${testWrapper}
            "${_testDir}/testSdrFilesystemDiscovery.py"
            --testenv-dir=testSdrFilesystemDiscovery.testenv
    )

    add_test(NAME testSdrRegistry
        COMMAND ${testWrapper}
            "${_testDir}/testSdrRegistry.py"
            --env-var=PXR_SDR_SKIP_DISCOVERY_PLUGIN_DISCOVERY=1
            --env-var=PXR_SDR_SKIP_PARSER_PLUGIN_DISCOVERY=1
            "--env-var=SDR_REGISTRY_TEST_PLUGIN=$<TARGET_FILE_DIR:TestSdrRegistry>/plugInfo_$<CONFIG>.json"
    )

    add_test(NAME testSdrVersion
        COMMAND ${testWrapper}
            "${_testDir}/testSdrVersion.py"
    )
endif()
