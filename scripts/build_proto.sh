mkdir ./bin -p
EXPORT_DIR=./bin
PROTO_DIR=./specification
protoc --cpp_out=$EXPORT_DIR  $PROTO_DIR/*.proto --proto_path=$PROTO_DIR

GRPC_CPP_PLUGIN=grpc_cpp_plugin
GRPC_CPP_PLUGIN_PATH=`which ${GRPC_CPP_PLUGIN}`

protoc --grpc_out=./ --plugin=protoc-gen-grpc=${GRPC_CPP_PLUGIN_PATH} $PROTO_DIR/*.proto  --proto_path=$PROTO_DIR
echo "Build proto done!"