#include "timestamp_service_impl.h"
#include <iostream>
#include <memory>
#include <string>
#include <grpcpp/grpcpp.h>

using grpc::Server;
using grpc::ServerBuilder;

void RunServer() {
    std::string server_address("0.0.0.0:50051");
    TimestampServiceImpl service;

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    
    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "Timestamp Server listening on " << server_address << std::endl;
    std::cout << "Press Ctrl+C to stop the server" << std::endl;

    server->Wait();
}

int main(int argc, char** argv) {
    std::cout << "Starting Timestamp Service..." << std::endl;
    
    try {
        RunServer();
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
