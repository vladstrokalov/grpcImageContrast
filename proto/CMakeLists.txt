file(GLOB PROTO_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.proto")

find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)

set(GENERATED_SRC_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY ${GENERATED_SRC_DIR})

set(PROTO_SRCS "")
set(PROTO_HDRS "")
set(GRPC_SRCS "")
set(GRPC_HDRS "")

foreach(proto_file ${PROTO_FILES})
  get_filename_component(fname ${proto_file} NAME_WE)

  add_custom_command(
    OUTPUT ${GENERATED_SRC_DIR}/${fname}.pb.cc ${GENERATED_SRC_DIR}/${fname}.pb.h
    COMMAND protobuf::protoc
    ARGS --proto_path=${CMAKE_CURRENT_SOURCE_DIR}
         --cpp_out=${GENERATED_SRC_DIR}
         ${proto_file}
    DEPENDS ${proto_file}
  )

  add_custom_command(
    OUTPUT ${GENERATED_SRC_DIR}/${fname}.grpc.pb.cc ${GENERATED_SRC_DIR}/${fname}.grpc.pb.h
    COMMAND protobuf::protoc
    ARGS --proto_path=${CMAKE_CURRENT_SOURCE_DIR}
         --grpc_out=${GENERATED_SRC_DIR}
         --plugin=protoc-gen-grpc=$<TARGET_FILE:gRPC::grpc_cpp_plugin>
         ${proto_file}
    DEPENDS ${proto_file}
  )

  list(APPEND PROTO_SRCS ${GENERATED_SRC_DIR}/${fname}.pb.cc)
  list(APPEND PROTO_HDRS ${GENERATED_SRC_DIR}/${fname}.pb.h)
  list(APPEND GRPC_SRCS ${GENERATED_SRC_DIR}/${fname}.grpc.pb.cc)
  list(APPEND GRPC_HDRS ${GENERATED_SRC_DIR}/${fname}.grpc.pb.h)
endforeach()

add_library(proto
  ${PROTO_SRCS}
  ${GRPC_SRCS}
)

target_include_directories(proto PUBLIC
  ${GENERATED_SRC_DIR}
)

target_link_libraries(proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)
