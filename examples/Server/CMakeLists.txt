# game/CMakeLists.txt
file(GLOB_RECURSE FILE_SOURCES "*.cpp" "*.cc" "*.c" "*.h" "*.hpp")

add_executable(Server ${FILE_SOURCES})

target_link_libraries(Server
	tnet::tnet

	${GameNetworkingSockets_LIBRARIES}
)

target_include_directories(Server PUBLIC
	${GameNetworkingSockets_INCLUDE_DIR}
)