#include <iostream>
#include <memory>
#include <string>
#include <opencv2/opencv.hpp>
#include <grpcpp/grpcpp.h>
#include "image_echo.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using imageecho::ImageEcho;
using imageecho::ImageRequest;
using imageecho::ImageResponse;

class ImageEchoServiceImpl final : public ImageEcho::Service {
    Status EchoImage(ServerContext* context, const ImageRequest* request,
                     ImageResponse* response) override {
        const std::string& jpeg_data = request->image_data();
        std::vector<uchar> buffer(jpeg_data.begin(), jpeg_data.end());
        cv::Mat image = cv::imdecode(buffer, cv::IMREAD_COLOR);  // или IMREAD_UNCHANGED, если нужен альфа-канал
        if (image.empty()) {
            std::cerr << "Failed to decode JPEG image" << std::endl;
            return Status(grpc::StatusCode::INVALID_ARGUMENT, "Invalid JPEG image data");
        }
        float alpha = request->alpha();
        float beta = request->beta();
        if (alpha <= 0.0f) {
            std::cerr << "Invalid alpha value: " << alpha << std::endl;
            return Status(grpc::StatusCode::INVALID_ARGUMENT, "Alpha must be positive");
        }
        cv::Mat processed_image;
        image.convertTo(processed_image, -1, alpha, beta);

        std::vector<uchar> encoded_data;
        std::vector<int> compression_params = {
            cv::IMWRITE_JPEG_QUALITY, 100
        };
        if (!cv::imencode(".jpg", processed_image, encoded_data)) {
            std::cerr << "Failed to encode image to JPEG" << std::endl;
            return Status(grpc::StatusCode::INTERNAL, "Failed to encode JPEG");
        }
        response->set_image_data(reinterpret_cast<const char*>(encoded_data.data()), encoded_data.size());
        return Status::OK;
    }
};

void RunServer() {
    std::string server_address("0.0.0.0:50051");
    ImageEchoServiceImpl service;

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "Server listening on " << server_address << std::endl;

    server->Wait();
}

int main() {
    RunServer();
    return 0;
}
