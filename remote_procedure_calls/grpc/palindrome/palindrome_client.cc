#include <grpcpp/grpcpp.h>
#include <iostream>
#include <string>
#include "welcome.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using welcome::WelcomeService;
using welcome::WelcomeRequest;
using welcome::WelcomeReply;

using namespace std;

class WelcomeClient{
    public :
        WelcomeClient(shared_ptr<Channel> channel) : stub_(WelcomeService::NewStub(channel)) {}
        string sendRequest(string a){
            WelcomeRequest request;
            WelcomeReply reply;
            ClientContext context;
            request.set_original(a);
            Status status=stub_->sendRequest(&context, request, &reply);

            if(status.ok()){
                return reply.reply();
            } else{
                cout<<status.error_code()<<" : "<<status.error_message()<<endl;
                return "RPC Failed";
            }
        }
    private :
        unique_ptr<WelcomeService::Stub> stub_;
};

void RunClient(string s){
    string target_address("0.0.0.0:50051");
    WelcomeClient client(grpc::CreateChannel(target_address, grpc::InsecureChannelCredentials()));
    string response;
    response=client.sendRequest(s);
    cout<<"Server : "<<response<<endl;
}

int main(int argc, char** argv){
    if(argc==1){
        printf("Usage : ./client <string>\n");
        exit(0);
    }
    RunClient(argv[1]);
    return 0;
}