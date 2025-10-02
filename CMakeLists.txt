cmake_minimum_required(VERSION 3.19)

project(tnetwork)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH
	${CMAKE_MODULE_PATH}
	"${CMAKE_CURRENT_SOURCE_DIR}/buildtool"
)

include(Utils)

option(BUILD_EXAMPLES "Build examples" ON)
option(LOCAL_DEPENDENCIES "Local dependencies" OFF)

if (MSVC)
    # Add the /Zc:__cplusplus flag to all targets globally
    add_compile_options("/Zc:__cplusplus")
    add_compile_options("/Zc:preprocessor")
endif()

set(CMAKE_CONFIGURATION_TYPES "Debug;Release;MinSizeRel;RelWithDebInfo" CACHE STRING "Configurations" FORCE)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo,Release>:ProgramDatabase>")

if(WIN32)
	set_property(GLOBAL PROPERTY USE_FOLDERS ON)
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Zi")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /DEBUG")

    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
    if (MSVC)
        add_compile_options(/MP)
    endif()
	
	set(OPENSSL_ROOT_DIR "C:/OpenSSL-Win64")

else()
    add_compile_options("$<$<CXX_COMPILER_ID:GNU>:-finput-charset=UTF-8>")
endif()

find_package(OpenSSL REQUIRED)

set(TNET_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(TNET_VENDOR ${TNET_ROOT}/vendor CACHE STRING "Vendors")

if (NOT LOCAL_DEPENDENCIES)
	include(ExternalProject)

	string(TOLOWER "${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}-${CMAKE_CXX_COMPILER_ID}-${CMAKE_CXX_COMPILER_VERSION}" DEPENDECIES_TRIPLET)
	set(INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/.deps/${DEPENDECIES_TRIPLET}")

	## PROTOBUF BEGIN
	include(InstallProtobuf)
	include_directories(${Protobuf_INCLUDE_DIR})
	## PROTOBUF END

	## PROTOBUF BEGIN
	include(InstallGameNetworkingSockets)
	## PROTOBUF END
endif()

add_subdirectory(lib)
if (BUILD_EXAMPLES)
	add_subdirectory(examples)
endif()
