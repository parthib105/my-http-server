#include <iostream>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
using namespace std;

void _handle_error(int _val, string type)
{
    if (_val == -1)
    {
        cerr << "Problem with " << type << ", debug DumbAss!" << endl;
        return;
    }
}

int main() 
{
    int BASE_PORT = 54000;

    // create socket
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    _handle_error(listen_fd, "listen_fd");

    // define the server addr
    struct sockaddr_in hint;
    memset(&hint, 0, sizeof(hint));
    hint.sin_family = AF_INET;
    hint.sin_port = htons(BASE_PORT);
    inet_pton(AF_INET, "127.0.0.1", &hint.sin_addr);

    // bind the server
    int b = bind(listen_fd, (struct sockaddr*)&hint, sizeof(hint));
    _handle_error(b, "bind");

    // listen
    int l = listen(listen_fd, SOMAXCONN);
    _handle_error(l, "listen");

    // accept a call
    struct sockaddr_in client;
    socklen_t clientSize = sizeof(client);

    int client_socket = accept(listen_fd, (struct sockaddr*)&client, &clientSize);
    _handle_error(client_socket, "client socket");

    // close the socket
    close(listen_fd);

    char host[NI_MAXHOST];
    char svc[NI_MAXSERV];
    memset(host, 0, NI_MAXHOST);
    memset(svc, 0, NI_MAXSERV);

    int res = getnameinfo((struct sockaddr*)&client, sizeof(client), host, NI_MAXHOST, svc, NI_MAXSERV, 0);
    if (res)
        cout << host << " connected to " << svc << endl;
    else
    {
        inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
        cout << host << " connected on " << ntohs(client.sin_port);
    }

    // while receiving display the message
    char buff[4096];
    while (true)
    {
        // clear the buffer
        memset(buff, 0, 4096);

        // wait for a message
        int byteRecv = recv(client_socket, buff, 4096, 0);
        if (byteRecv == -1)
        {
            cerr << "There was a connection issue" << endl;
            break;
        }
        if (byteRecv == 0)
        {
            cout << "Client disconnected" << endl;
            break;
        }
        
        // display message
        cout << "Received : " << string(buff, 0, byteRecv) << endl;

        // resend message
        send(client_socket, buff, byteRecv + 1, 0);
    }

    close(client_socket);

    return 0;
}