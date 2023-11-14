#include "includes/grpc_server.h"
#include <string>
#include <thread>
#include <opencv2/opencv.hpp>

using json = nlohmann::json;
using namespace cv;

// 访问服务实现
class SegmentAnythingServiceImpl : public SegmentAnythingService::Service
{
    grpc::Status DirectAccessSAM(grpc::ServerContext* context, 
        const SegmentAnythingRequest* req, 
        SegmentAnythingReply* rsp){
        // 接受图像，图像必须以JPEG编码格式发送
        auto image_bytes = req->input_image();
        std::vector<uchar> image_bytes_serialized(image_bytes.begin(), image_bytes.end());
        cv::Mat image = cv::imdecode(image_bytes_serialized, IMREAD_COLOR);
        if (image.empty()) {
            std::cout << "Image loading failed" << std::endl;
            return grpc::Status::CANCELLED;
        }
        std::cout << "Resize raw image to STD size" << sam_service->getInputSize() << std::endl;
        cv::resize(image, image, sam_service->getInputSize());
        std::cout << "Loading image to sam..." << std::endl;
        if (!sam_service->loadImage(image)) {
            std::cout << "Image loading failed" << std::endl;
            return grpc::Status::CANCELLED;
        }
        
        // 处理点序列
        /*cv::Rect roi;
        std::list<cv::Point> points, nagativePoints;
        cv::Mat mask = sam_service->getMask(points, nagativePoints, roi);*/
        cv::Size numPoints;
        double iouThreshold, minArea;
        cv::Mat mask = sam_service->autoSegment(numPoints, 0, iouThreshold, minArea);

        std::vector<uchar>({}).swap(image_bytes_serialized);
        cv::imencode(".jpg", mask, image_bytes_serialized);
        rsp->set_output_mask(image_bytes_serialized.data(), image_bytes_serialized.size());
        return grpc::Status::OK;
    }

};

// 启动运行
int main(int argc, char** argv)
{
    if (argc != 2){
        std::cout << "Please input: [config_path]\n";
        std::cout << "\n";
        exit(-1);
    }
    std::string config_path = argv[1];
    std::ifstream fs(config_path.c_str(), std::ios::binary);
    // 读入路径中的CONFIG文件
    json config;
    try{
        if (fs.is_open()){
            fs >> config;
        }

    }
    catch (std::exception e){
        std::cout << "Config| Load config got error: " << e.what() << std::endl;
        exit(-1);
    }

    // 读取模型
    std::cout << "VIT: " << config["preprocess_model_onnx_path"] << "\t";
    std::cout << "EMBED" << config["sam_model_onnx_path"] << "\t";
    Sam::Parameter param(
        config["preprocess_model_onnx_path"], 
        config["sam_model_onnx_path"], 
        std::thread::hardware_concurrency()
    );
    std::cout << "Loading Segment Anything model...\t";
    
    sam_service = std::make_unique<Sam>(param);
    std::cout << "\tLoading Completed!" << std::endl;
    auto inputSize = sam_service->getInputSize();
    if (inputSize.empty()) {
        std::cout << "Sam initialization failed" << std::endl;
        sam_service.reset();
        exit(-1);
    }

    std::string address(config["grpc_address"]);
    SegmentAnythingServiceImpl run_service;

    grpc::ServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    builder.RegisterService(&run_service);

    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    std::cout << "Sam Service Server Listening on port: " << address << std::endl;

    server->Wait();

    sam_service.reset();
    return 0;
}
