void* receive(void* args){
    int sfd=*(int *)args;
    while(1){
        char buff[100];
        int k=recv(sfd, buff, sizeof(buff), 0);
        buff[k]='\0';
        printf("\rReceived : %s\n", buff);
    }
}