# ExternalProject_Add(GameNetworkingSockets
    # GIT_REPOSITORY https://github.com/ThorsDev/GameNetworkingSockets.git
	# UPDATE_DISCONNECTED 0
	# GIT_SHALLOW    1
	# BUILD_IN_SOURCE 1
	# SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/GameNetworkingSockets-src
	# CMAKE_ARGS
		# -DCMAKE_INSTALL_PREFIX=${INSTALL_PREFIX}
		# -DCMAKE_CXX_STANDARD=17
		# -DCMAKE_CXX_STANDARD_REQUIRED=ON
		# -DProtobuf_PROTOC_INCLUDE_DIR=${Protobuf_PROTOC_INCLUDE_DIR}
		# -DProtobuf_PROTOC_LIBRARIES=${Protobuf_PROTOC_LIBRARIES}
		# -DProtobuf_INCLUDE_DIR=${Protobuf_INCLUDE_DIR}
		# -DProtobuf_LIBRARIES=${Protobuf_LIBRARIES}
		# -DProtobuf_PROTOC_EXECUTABLE=${Protobuf_PROTOC_EXECUTABLE}
		# -DProtobuf_PROTOC=${Protobuf_PROTOC}
		# -DProtobuf_DIR:PATH=${Protobuf_DIR}
		# -Dutf8_range_DIR:PATH=${utf8_range_DIR}
		# -Dabsl_DIR:PATH=${absl_DIR}
		# -DProtobuf_MODULE_PATH=${Protobuf_MODULE_PATH}
		# -DProtobuf_SOURCE_DIR=${Protobuf_SOURCE_DIR}
		# -DBUILD_SHARED_LIB=ON
	# DEPENDS
		# protobuf
# )

# set(GameNetworkingSockets_INCLUDE_DIR ${INSTALL_PREFIX}/include/GameNetworkingSockets)
# set(GameNetworkingSockets_LIBRARIES ${INSTALL_PREFIX}/lib/GameNetworkingSockets_s.lib)

ExternalProject_Add(ValveNetworkingSockets
  SOURCE_DIR ${TNET_VENDOR}/ValveNetworkingSockets
  CMAKE_ARGS
    -DCMAKE_PREFIX_PATH=${INSTALL_PREFIX}        # lets CMake find config packages under this prefix
    -DCMAKE_INSTALL_PREFIX=${INSTALL_PREFIX}        # lets CMake find config packages under this prefix
    -DProtobuf_DIR=${Protobuf_DIR}          # explicit hint if needed
    -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
	-Dabseil_LIBRARIES=${abseil_LIBRARIES}
	-DCMAKE_CXX_STANDARD=17
  DEPENDS protobuf
)

set(GameNetworkingSockets_INCLUDE_DIR ${INSTALL_PREFIX}/include/GameNetworkingSockets)
set(GameNetworkingSockets_LIBRARIES ${INSTALL_PREFIX}/lib/GameNetworkingSockets.lib)