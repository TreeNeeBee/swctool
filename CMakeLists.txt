cmake_minimum_required ( VERSION "3.13.2" )

set ( GLOBAL_SYSTEM_TARGET "swc" )
include ( ../../../1_build/Config.cmake.in )

project ( swctool )

set ( MODULE_NAME "swctool" )
set ( MODULE_VERNO 1.0.0 )

find_package( Boost 1.74 REQUIRED COMPONENTS system filesystem ) 
set ( MODULE_EXTERNAL_LIB Boost::system Boost::filesystem )

set ( MODULE_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR} )
set ( MODULE_SOURCE_DIR ${MODULE_ROOT_DIR}/source )
set ( ENABLE_BUILD_EXECUTABLE ON CACHE BOOL "Build swc tool" FORCE )
include ( ../../../1_build/Executable.cmake.in )

# set ( MODULE_TEST_DIR ${MODULE_ROOT_DIR}/test )
# set ( ENABLE_BUILD_UNITTEST ON CACHE BOOL "Build CPD test" FORCE )
# set ( MODULE_EXTERNAL_TEST_LIB fyds_common fyds_cpd gtest pthread )
# enable_testing()
# find_package ( GTest REQUIRED )
# include ( ../1_build/Test.cmake.in )
