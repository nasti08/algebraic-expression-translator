add_library(gtest STATIC gtest-all.cc)
target_include_directories(gtest PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(gtest PUBLIC GTEST_HAS_TR1_TUPLE=0)

if((${CMAKE_CXX_COMPILER_ID} MATCHES "GNU" OR
    ${CMAKE_CXX_COMPILER_ID} MATCHES "Clang") AND
    (${CMAKE_SYSTEM_NAME} MATCHES "Linux"))
    target_link_libraries(gtest PUBLIC pthread)
endif()
