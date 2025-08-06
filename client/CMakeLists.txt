add_executable(image_client image_client.cpp)
target_link_libraries(image_client  PRIVATE proto gRPC::grpc++ protobuf::libprotobuf)
