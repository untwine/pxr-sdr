add_library(TestSdrRegistry SHARED argsParserPlugin.cpp discoveryPlugin.cpp oslParserPlugin.cpp)
target_link_libraries(TestSdrRegistry PUBLIC sdr pxr::tf)
file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:TestSdrRegistry>/plugInfo_$<CONFIG>.json"
    INPUT plugInfo.json
)
