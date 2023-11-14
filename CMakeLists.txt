project(segment-anything-service)
cmake_minimum_required(VERSION 3.5.1)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(OpenCV_DIR /usr/local/)
find_package(OpenCV REQUIRED)

set(ONNXRUNTIME_ROOT_DIR /usr/local/include/onnxruntime/)

include_directories(
    includes
    ${OpenCV_INCLUDE_DIRS}
    nlohmann_json
    segment-anything-cpp-wrapper
    ${ONNXRUNTIME_ROOT_DIR}
)

## grpc
find_package(Threads REQUIRED)

set(protobuf_MODULE_COMPATIBLE TRUE)
find_package(Protobuf CONFIG REQUIRED)
message(STATUS "Using protobuf ${Protobuf_VERSION}")

set(_PROTOBUF_LIBPROTOBUF protobuf::libprotobuf)
set(_REFLECTION gRPC::grpc++_reflection)

# Find gRPC installation
# Looks for gRPCConfig.cmake file installed by gRPC's cmake installation.
find_package(gRPC CONFIG REQUIRED)
message(STATUS "Using gRPC ${gRPC_VERSION}")

set(_GRPC_GRPCPP gRPC::grpc++)
## grpc end

# onnx support
# set(ONNXRUNTIME_ROOT_DIR /usr/local/onnxruntime)
add_library(sam_cpp_lib SHARED 
    segment-anything-cpp-wrapper/sam.h 
    segment-anything-cpp-wrapper/sam.cpp)
# set(onnxruntime_lib ${ONNXRUNTIME_ROOT_DIR}/lib/libonnxruntime.so)
set(onnxruntime_lib 
    /usr/local/lib/libonnxruntime_common.a
    /usr/local/lib/libonnxruntime_flatbuffers.a
    /usr/local/lib/libonnxruntime_framework.a
    /usr/local/lib/libonnxruntime_graph.a
    /usr/local/lib/libonnxruntime_mlas.a
    /usr/local/lib/libonnxruntime_optimizer.a
    /usr/local/lib/libonnxruntime_providers.a
    /usr/local/lib/libonnxruntime_providers_shared.so
    /usr/local/lib/libonnxruntime_session.a
    /usr/local/lib/libonnxruntime_util.a
)
# target_include_directories(sam_cpp_lib PRIVATE ${ONNXRUNTIME_ROOT_DIR}/include)
target_include_directories(sam_cpp_lib PRIVATE /usr/local/include/onnxruntime)
target_link_libraries(sam_cpp_lib PRIVATE
  ${onnxruntime_lib}
  ${OpenCV_LIBRARIES}
)

add_executable(
    segment-anything-service
    segment-anything.grpc.pb.cc
    segment-anything.pb.cc
    grpc_server.cc
)

target_link_libraries(
    segment-anything-service
    ${_REFLECTION}
    ${_GRPC_GRPCPP}
    ${OpenCV_LIBRARIES}
    ${CUDA_LIBRARIES}
    ${CUDNN_LIBRARY}
    sam_cpp_lib
)