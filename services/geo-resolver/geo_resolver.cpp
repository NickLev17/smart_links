#include "proto/geo.grpc.pb.h"
#include <grpcpp/grpcpp.h>
#include <string>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

struct GeoResolverService final : public geo::GeoResolver::Service {
    Status Resolve(ServerContext*, const geo::ResolveRequest* req, geo::ResolveResponse* resp) override {
        resp->set_country_code("RU");
        return Status::OK;
    }
};

int main() {
    GeoResolverService svc;
    ServerBuilder builder;
    builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
    builder.RegisterService(&svc);
    std::unique_ptr<Server> server(builder.BuildAndStart());
    server->Wait();
}