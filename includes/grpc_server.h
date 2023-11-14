#ifndef GRPC_SERVER_DEF_INCLUDED
#define GRPC_SERVER_DEF_INCLUDED
#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>
#include "includes/segment-anything.grpc.pb.h"
#include "includes/segment-anything.pb.h"
#include "nlohmann_json/json.hh"
#include "segment-anything-cpp-wrapper/sam.h"

std::unique_ptr<Sam> sam_service(nullptr);

#endif