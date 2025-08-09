#include "timestamp_service_impl.h"
#include <iostream>
#include <ctime>

Status TimestampServiceImpl::GetCurrentTimestamp(ServerContext* context,
                                               const GetCurrentTimestampRequest* request,
                                               GetCurrentTimestampResponse* response) {
    try {
        // Get current time
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto duration = now.time_since_epoch();
        auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
        
        // Set the protobuf timestamp
        auto* timestamp = response->mutable_timestamp();
        timestamp->set_seconds(time_t);
        timestamp->set_nanos((duration - std::chrono::seconds(time_t)).count());
        
        // Set timezone (default to UTC if not specified)
        std::string timezone = request->timezone().empty() ? "UTC" : request->timezone();
        response->set_timezone(timezone);
        
        // Set unix timestamps
        response->set_unix_seconds(time_t);
        response->set_unix_milliseconds(millis);
        
        std::cout << "Current timestamp requested - Unix: " << time_t 
                  << ", Timezone: " << timezone << std::endl;
        
        return Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "Error in GetCurrentTimestamp: " << e.what() << std::endl;
        return Status(grpc::StatusCode::INTERNAL, "Failed to get current timestamp");
    }
}

Status TimestampServiceImpl::GetFormattedTimestamp(ServerContext* context,
                                                 const GetFormattedTimestampRequest* request,
                                                 GetFormattedTimestampResponse* response) {
    try {
        std::chrono::system_clock::time_point timepoint;
        
        // Use provided timestamp or current time
        if (request->has_timestamp()) {
            timepoint = ProtoTimestampToSystemTime(request->timestamp());
            *response->mutable_timestamp() = request->timestamp();
        } else {
            timepoint = std::chrono::system_clock::now();
            *response->mutable_timestamp() = SystemTimeToProtoTimestamp(timepoint);
        }
        
        // Default format if not specified
        std::string format = request->format().empty() ? "%Y-%m-%d %H:%M:%S" : request->format();
        std::string timezone = request->timezone().empty() ? "UTC" : request->timezone();
        
        // Format the timestamp
        std::string formatted = FormatTimestamp(timepoint, format, timezone);
        
        response->set_formatted_timestamp(formatted);
        response->set_format(format);
        response->set_timezone(timezone);
        
        std::cout << "Formatted timestamp requested - Format: " << format 
                  << ", Result: " << formatted << std::endl;
        
        return Status::OK;
    } catch (const std::exception& e) {
        std::cerr << "Error in GetFormattedTimestamp: " << e.what() << std::endl;
        return Status(grpc::StatusCode::INTERNAL, "Failed to format timestamp");
    }
}

std::string TimestampServiceImpl::FormatTimestamp(
    const std::chrono::system_clock::time_point& timepoint,
    const std::string& format,
    const std::string& timezone) {
    
    auto time_t = std::chrono::system_clock::to_time_t(timepoint);
    
    // Handle special format cases
    if (format == "RFC3339") {
        std::ostringstream ss;
        ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%dT%H:%M:%SZ");
        return ss.str();
    }
    
    // Use standard strftime formatting
    std::ostringstream ss;
    if (timezone == "UTC") {
        ss << std::put_time(std::gmtime(&time_t), format.c_str());
    } else {
        // For simplicity, treat non-UTC as local time
        ss << std::put_time(std::localtime(&time_t), format.c_str());
    }
    
    return ss.str();
}

google::protobuf::Timestamp TimestampServiceImpl::SystemTimeToProtoTimestamp(
    const std::chrono::system_clock::time_point& timepoint) {
    
    auto duration = timepoint.time_since_epoch();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(duration);
    auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(duration - seconds);
    
    google::protobuf::Timestamp timestamp;
    timestamp.set_seconds(seconds.count());
    timestamp.set_nanos(static_cast<int32_t>(nanos.count()));
    
    return timestamp;
}

std::chrono::system_clock::time_point TimestampServiceImpl::ProtoTimestampToSystemTime(
    const google::protobuf::Timestamp& timestamp) {
    
    auto duration = std::chrono::seconds(timestamp.seconds()) + 
                   std::chrono::nanoseconds(timestamp.nanos());
    
    return std::chrono::system_clock::time_point(duration);
}
