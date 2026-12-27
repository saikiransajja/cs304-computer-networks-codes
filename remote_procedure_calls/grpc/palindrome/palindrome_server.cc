#include <iostream>
#include <string>
#include <grpcpp/grpcpp.h>
#include "welcome.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using welcome::WelcomeService;
using welcome::WelcomeRequest;
using welcome::WelcomeReply;

using namespace std;

//ServerImplementation
class WelcomeServiceImplementation final : public WelcomeService::Service{
    bool check_palindrome(string a, int low, int high){
        if(low>=high)
            return true;
        else if(a[low]==a[high]){
            return check_palindrome(a, low+1, high-1);
        }
        else
            return false;
    }
    Status sendRequest(ServerContext* context, const WelcomeRequest* request, WelcomeReply* reply) override {
        string a=request->original();
        if(check_palindrome(a, 0, a.size()-1)){
            reply->set_reply("Palindrome");//set_x("Palindrom") if x is used
        }
        else{
            reply->set_reply("Not a Palindrome");
        }
        return Status::OK;
    }
};

void RunServer(){
    string server_address("0.0.0.0:50051");
    WelcomeServiceImplementation service;

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    unique_ptr<Server> server(builder.BuildAndStart());
    cout<<"Server listening or port no : "<<server_address<<endl;
    server->Wait();
}

int main(){
    RunServer();
    return 0;
}