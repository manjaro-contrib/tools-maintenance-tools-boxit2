#include "log_controller.h"
#include <fstream>
grpc::Status log_controller::GetLog(grpc::ServerContext *context, const GetLogRequest *request, GetLogResponse *response)
{
    return grpc::Status(grpc::StatusCode::UNIMPLEMENTED, "Logs are not implemented yet!");
}

grpc::Status log_controller::GetErrors(grpc::ServerContext *context, const GetErrorsRequest *request, GetErrorsResponse *response)
{
    return grpc::Status(grpc::StatusCode::UNIMPLEMENTED, "Logs are not implemented yet!");
}
