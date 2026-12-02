cmake_minimum_required(VERSION 3.16)
project(LeetCodeConcurrency LANGUAGES CXX)

include(FetchContent)
include(CTest)

FetchContent_Declare(
	Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.8.1
	GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

include_directories(
	${PROJECT_SOURCE_DIR}/include
	${PROJECT_SOURCE_DIR}/tests/test_data
	${PROJECT_SOURCE_DIR}/tests/support
)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
	"${PROJECT_SOURCE_DIR}/tests/catch2_check/*.cpp"
	"${PROJECT_SOURCE_DIR}/tests/assert_check/*.cpp"
	"${PROJECT_SOURCE_DIR}/tests/assert_check/**/*.cpp"
	"${PROJECT_SOURCE_DIR}/tests/support/*.cpp"
)

file(GLOB_RECURSE SRC_SOURCES CONFIGURE_DEPENDS
	"${PROJECT_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${TEST_SOURCES} ${SRC_SOURCES})
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD_REQUIRED ON)
target_link_libraries(${PROJECT_NAME} PRIVATE Catch2::Catch2WithMain)

if(BUILD_TESTING)
	include(Catch)
	catch_discover_tests(${PROJECT_NAME})
endif()

option(PRINT_ENABLED "Enable printing" OFF)
target_compile_definitions(${PROJECT_NAME} PRIVATE PRINT_ENABLED=$<BOOL:${PRINT_ENABLED}>)