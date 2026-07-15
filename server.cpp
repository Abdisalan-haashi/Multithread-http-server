#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;

int main() {

    int server_fd = socket(AF_INET, SOCK_STREAM,0); // creating socket 

    if(server_fd == -1) { // error checking to see if socket created 
        cerr <<"Failed to create socket" << endl;
        return 1;

    }

    cout<<"Socket created successfully "<< server_fd << endl;

    sockaddr_in address;// hold the specific address of the socket

    address.sin_family = AF_INET; // setting sin_family field to ensure that the address is IPV4
    address.sin_addr.s_addr = INADDR_ANY; // setting the acutal Ip address to allow any connection
    address.sin_port = htons(8080); // allocating the port number to the address

    int bind_result = ::bind(server_fd, (struct sockaddr*)&address, sizeof(address)); // binding the address to socket

    if(bind_result == -1){ // error checking bind
        cerr << "Bind was not successful! " << endl;
        return 1;
    }

    cout<< "Bind was successful! " << bind_result << endl;

    int listen_result = listen(server_fd, 5); // backlog of 5 pending connection allowed

    if(listen_result == -1){
        cerr << "Failed to listen" << endl;
        return 1;
    }

    cout << "Server is listening on port 8080..." << endl;

    sockaddr_in client_address; // holds the clients address
    socklen_t client_len = sizeof(client_address); // we need to both read and write the size used for client_address

    int client_fd = accept(server_fd, (struct sockaddr*)&client_address, &client_len); // accepting connection to this server and passing through client info

    if(client_fd == -1) {
        cerr << "Faild to accept connection" << endl;
        return 1;
    }

    cout<< "Client connected! fd= " << client_fd << endl;

    char buffer[4096] = {0}; // will store what the client sent in memory
    int bytes_read = read(client_fd, buffer ,sizeof(buffer)); // read the message into the buffer array

    if(bytes_read == -1){
        cerr << "Failed to read from client! "<< endl;
        return 1;
    }

    cout <<"-----Request recieved-----" << endl;
    cout << buffer << endl;

    string response = 
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Content-Length: 46\r\n"
    "\r\n"
    "<html><body><h1>Hello, world!</h1></body></html>"; // Response following Http format

    write(client_fd, response.c_str(), response.size()); // writing the Http response to our dedicated socket 

    close(client_fd); // closing the socket as conversation has ended
    close(server_fd);
    
    



    return 0;
}