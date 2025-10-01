cmake_minimum_required(VERSION 3.19)
project(tnetwork-lib CXX)

include_directories(${CMAKE_CURRENT_BINARY_DIR}/include)

file(GLOB_RECURSE SOURCE_FILES "*.cpp" "*.cc" "*.c" "*.h" "*.hpp")

add_library(tnet STATIC ${SOURCE_FILES})
add_library(tnet::tnet ALIAS tnet)

target_include_directories(tnet
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>  # what consumers will use after install
		${GameNetworkingSockets_INCLUDE_DIR}
)

target_link_libraries(tnet
	PUBLIC
		${GameNetworkingSockets_LIBRARIES}
)

set_target_properties(tnet PROPERTIES FOLDER Lib)