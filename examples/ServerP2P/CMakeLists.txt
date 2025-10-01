# game/CMakeLists.txt
file(GLOB_RECURSE FILE_SOURCES "*.cpp" "*.cc" "*.c" "*.h" "*.hpp")

add_executable(ServerP2P ${FILE_SOURCES})

target_link_libraries(ServerP2P
	tnet::tnet

	${GameNetworkingSockets_LIBRARIES}
)

target_include_directories(ServerP2P PUBLIC
	${GameNetworkingSockets_INCLUDE_DIR}
)