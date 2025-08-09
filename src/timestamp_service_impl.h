#pragma once

#include "timestamp/v1/timestamp.grpc.pb.h"
#include <grpcpp/grpcpp.h>
#include <chrono>
#include <iomanip>
#include <sstream>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using timestamp::v1::TimestampService;
using timestamp::v1::GetCurrentTimestampRequest;
using timestamp::v1::GetCurrentTimestampResponse;
using timestamp::v1::GetFormattedTimestampRequest;
using timestamp::v1::GetFormattedTimestampResponse;

class TimestampServiceImpl final : public TimestampService::Service {
public:
    Status GetCurrentTimestamp(ServerContext* context,
                              const GetCurrentTimestampRequest* request,
                              GetCurrentTimestampResponse* response) override;
                              
    Status GetFormattedTimestamp(ServerContext* context,
                                const GetFormattedTimestampRequest* request,
                                GetFormattedTimestampResponse* response) override;

private:
    std::string FormatTimestamp(const std::chrono::system_clock::time_point& timepoint,
                               const std::string& format,
                               const std::string& timezone = "UTC");
    
    google::protobuf::Timestamp SystemTimeToProtoTimestamp(
        const std::chrono::system_clock::time_point& timepoint);
        
    std::chrono::system_clock::time_point ProtoTimestampToSystemTime(
        const google::protobuf::Timestamp& timestamp);
};
