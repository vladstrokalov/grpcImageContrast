#include <iostream>
#include <fstream>
#include <memory>
#include <grpcpp/grpcpp.h>
#include "image_echo.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using imageecho::ImageEcho;
using imageecho::ImageRequest;
using imageecho::ImageResponse;

class ImageClient {
public:
    ImageClient(std::shared_ptr<Channel> channel)
        : stub_(ImageEcho::NewStub(channel)) {}

    std::string SendImage(const std::string& filepath) {
        std::ifstream file(filepath, std::ios::binary);
        if (!file) {
            std::cerr << "Unable to open file: " << filepath << std::endl;
            return {};
        }

        std::string image_data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

        ImageRequest request;
        request.set_image_data(image_data);
        request.set_alpha(1.8);
        request.set_beta(10.0);

        ImageResponse response;
        ClientContext context;

        Status status = stub_->EchoImage(&context, request, &response);

        if (status.ok()) {
            return response.image_data();
        } else {
            std::cerr << "gRPC call failed: " << status.error_message() << std::endl;
            return {};
        }
    }

private:
    std::unique_ptr<ImageEcho::Stub> stub_;
};

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: image_client <input.jpg> <output.jpg>" << std::endl;
        return 1;
    }

    std::string input_path = argv[1];
    std::string output_path = argv[2];

    ImageClient client(grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials()));

    std::string returned_image = client.SendImage(input_path);

    if (!returned_image.empty()) {
        std::ofstream out_file(output_path, std::ios::binary);
        out_file.write(returned_image.data(), returned_image.size());
        std::cout << "Received image written to: " << output_path << std::endl;
    }

    return 0;
}
