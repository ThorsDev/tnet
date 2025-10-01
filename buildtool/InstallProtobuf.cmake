ExternalProject_Add(protobuf
    GIT_REPOSITORY https://github.com/protocolbuffers/protobuf.git
    GIT_TAG v25.0
	UPDATE_DISCONNECTED 1
	GIT_SHALLOW    1
	BUILD_IN_SOURCE 1
	SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/protobuf-src
	CMAKE_ARGS
		-DCMAKE_INSTALL_PREFIX=${INSTALL_PREFIX}
		-DCMAKE_CXX_STANDARD=17
		-DCMAKE_CXX_STANDARD_REQUIRED=ON
		-Dprotobuf_INSTALL=ON
		-Dprotobuf_BUILD_CONFORMANCE=OFF
		-Dprotobuf_BUILD_EXAMPLES=OFF
		-Dprotobuf_BUILD_PROTOBUF_BINARIES=ON
		-Dprotobuf_BUILD_PROTOC_BINARIES=ON
		-Dprotobuf_BUILD_LIBPROTOC=ON
		-Dprotobuf_BUILD_TESTS=OFF
		-Dprotobuf_BUILD_SHARED_LIBS=ON
		-Dprotobuf_WITH_ZLIB=OFF
		-Dprotobuf_FORCE_FETCH_DEPENDENCIES=ON
		-Dprotobuf_MSVC_STATIC_RUNTIME=ON
)

set(abseil_LIBRARIES 
	"${INSTALL_PREFIX}/lib/abseil_dll.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_internal.lib"
	)
set(Protobuf_SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/protobuf-src)

set(Protobuf_MODULE_PATH ${INSTALL_PREFIX}/cmake)
set(Protobuf_INCLUDE_DIR ${INSTALL_PREFIX}/include)
set(Protobuf_LIBRARIES 	
	"${INSTALL_PREFIX}/lib/absl_base.lib"
	"${INSTALL_PREFIX}/lib/absl_city.lib"
	"${INSTALL_PREFIX}/lib/absl_civil_time.lib"
	"${INSTALL_PREFIX}/lib/absl_cord.lib"
	"${INSTALL_PREFIX}/lib/absl_cordz_functions.lib"
	"${INSTALL_PREFIX}/lib/absl_cordz_handle.lib"
	"${INSTALL_PREFIX}/lib/absl_cordz_info.lib"
	"${INSTALL_PREFIX}/lib/absl_cordz_sample_token.lib"
	"${INSTALL_PREFIX}/lib/absl_cord_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_crc32c.lib"
	"${INSTALL_PREFIX}/lib/absl_crc_cord_state.lib"
	"${INSTALL_PREFIX}/lib/absl_crc_cpu_detect.lib"
	"${INSTALL_PREFIX}/lib/absl_crc_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_debugging_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_decode_rust_punycode.lib"
	"${INSTALL_PREFIX}/lib/absl_demangle_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_demangle_rust.lib"
	"${INSTALL_PREFIX}/lib/absl_die_if_null.lib"
	"${INSTALL_PREFIX}/lib/absl_examine_stack.lib"
	"${INSTALL_PREFIX}/lib/absl_exponential_biased.lib"
	"${INSTALL_PREFIX}/lib/absl_failure_signal_handler.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_commandlineflag.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_commandlineflag_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_config.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_marshalling.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_parse.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_private_handle_accessor.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_program_name.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_reflection.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_usage.lib"
	"${INSTALL_PREFIX}/lib/absl_flags_usage_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_graphcycles_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_hash.lib"
	"${INSTALL_PREFIX}/lib/absl_hashtablez_sampler.lib"
	"${INSTALL_PREFIX}/lib/absl_int128.lib"
	"${INSTALL_PREFIX}/lib/absl_kernel_timeout_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_leak_check.lib"
	"${INSTALL_PREFIX}/lib/absl_log_flags.lib"
	"${INSTALL_PREFIX}/lib/absl_log_globals.lib"
	"${INSTALL_PREFIX}/lib/absl_log_initialize.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_check_op.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_conditions.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_fnmatch.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_format.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_globals.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_log_sink_set.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_message.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_nullguard.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_proto.lib"
	"${INSTALL_PREFIX}/lib/absl_log_internal_structured_proto.lib"
	"${INSTALL_PREFIX}/lib/absl_log_severity.lib"
	"${INSTALL_PREFIX}/lib/absl_log_sink.lib"
	"${INSTALL_PREFIX}/lib/absl_low_level_hash.lib"
	"${INSTALL_PREFIX}/lib/absl_malloc_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_periodic_sampler.lib"
	"${INSTALL_PREFIX}/lib/absl_poison.lib"
	"${INSTALL_PREFIX}/lib/absl_random_distributions.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_distribution_test_util.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_entropy_pool.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_platform.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_randen.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_randen_hwaes.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_randen_hwaes_impl.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_randen_slow.lib"
	"${INSTALL_PREFIX}/lib/absl_random_internal_seed_material.lib"
	"${INSTALL_PREFIX}/lib/absl_random_seed_gen_exception.lib"
	"${INSTALL_PREFIX}/lib/absl_random_seed_sequences.lib"
	"${INSTALL_PREFIX}/lib/absl_raw_hash_set.lib"
	"${INSTALL_PREFIX}/lib/absl_raw_logging_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_scoped_set_env.lib"
	"${INSTALL_PREFIX}/lib/absl_spinlock_wait.lib"
	"${INSTALL_PREFIX}/lib/absl_stacktrace.lib"
	"${INSTALL_PREFIX}/lib/absl_status.lib"
	"${INSTALL_PREFIX}/lib/absl_statusor.lib"
	"${INSTALL_PREFIX}/lib/absl_strerror.lib"
	"${INSTALL_PREFIX}/lib/absl_strings.lib"
	"${INSTALL_PREFIX}/lib/absl_strings_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_string_view.lib"
	"${INSTALL_PREFIX}/lib/absl_str_format_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_symbolize.lib"
	"${INSTALL_PREFIX}/lib/absl_synchronization.lib"
	"${INSTALL_PREFIX}/lib/absl_throw_delegate.lib"
	"${INSTALL_PREFIX}/lib/absl_time.lib"
	"${INSTALL_PREFIX}/lib/absl_time_zone.lib"
	"${INSTALL_PREFIX}/lib/absl_tracing_internal.lib"
	"${INSTALL_PREFIX}/lib/absl_utf8_for_code_point.lib"
	"${INSTALL_PREFIX}/lib/absl_vlog_config_internal.lib"
	"${INSTALL_PREFIX}/lib/libprotobuf$<$<CONFIG:Debug>:d>.lib"
	"${INSTALL_PREFIX}/lib/libprotoc$<$<CONFIG:Debug>:d>.lib"
	"${INSTALL_PREFIX}/lib/libupb$<$<CONFIG:Debug>:d>.lib"
	"${INSTALL_PREFIX}/lib/libutf8_range.lib"
	"${INSTALL_PREFIX}/lib/libutf8_validity.lib"
)

set(Protobuf_PROTOC_EXECUTABLE
	"${INSTALL_PREFIX}/bin/protoc.exe"
)

set(Protobuf_PROTOC_INCLUDE_DIR ${INSTALL_PREFIX}/include)

set(Protobuf_PROTOC_LIBRARIES
	"${INSTALL_PREFIX}/lib/libprotoc$<$<CONFIG:Debug>:d>.lib"
)

set(Protobuf_PROTOC
	"${INSTALL_PREFIX}/bin/protoc.exe"
)

set(absl_DIR "${INSTALL_PREFIX}/lib/cmake/absl")
set(utf8_range_DIR "${INSTALL_PREFIX}/lib/cmake/utf8_range")
set(Protobuf_DIR "${INSTALL_PREFIX}/lib/cmake/protobuf")

message("Absl DIR: ${absl_DIR}")
message("utf8_range DIR: ${utf8_range_DIR}")
message("protobuf DIR: ${Protobuf_DIR}")