#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>




void handle_client(int client_fd){
        char buffer[4096] = {0}; // will store what the client sent in memory
        int bytes_read = read(client_fd, buffer ,sizeof(buffer)); // read the message into the buffer array

        if(bytes_read == -1){
            std:: cerr << "Failed to read from client! "<< std:: endl;
            return;
        }

        std:: string buffer_string(buffer,bytes_read); // converting the request to string and extracting only the HTTP request

        int start = buffer_string.find(' '); // finding starting index the position of the path
        int end = buffer_string.find(' ', start+1); // finding ending index the position of the path

        std:: string path = buffer_string.substr(start + 1, end-(start + 1)); // extracting the path using the index postions 

        std:: string message = " ";

        std:: string status = " ";

        if(path == "/"){
            message = "<html><body><h1>Hello, world!</h1></body></html>";
            status = "HTTP/1.1 200 OK\r\n";
        } else if (path == "/contact")
        {
            message = "<html><body><h1>Contact Page!</h1></body></html>";
            status = "HTTP/1.1 200 OK\r\n";
        } else{
            message = "<html><body><h1>404 Unauthorised!</h1></body></html>";
            status = "HTTP/1.1 404 Not Found\r\n";
        }
        


       std::  cout <<"-----Request recieved-----" << std:: endl;
       std::  cout << buffer << std:: endl;


      std::string response = 
        status +
        "Content-Type: text/html\r\n"
        "Content-Length: " + std:: to_string(message.size()) + "\r\n"
        "\r\n" +
        message; // Response following Http format
         

        write(client_fd, response.c_str(), response.size()); // writing the Http response to our dedicated socket 
        close(client_fd);  // closing the socket as conversation has ended
}










int main() {

    int server_fd = socket(AF_INET, SOCK_STREAM,0); // creating socket 

    if(server_fd == -1) { // error checking to see if socket created 
      std:: cerr <<"Failed to create socket" <<std:: endl;
        return 1;

    }

    std:: cout<<"Socket created successfully "<< server_fd <<std:: endl;

    sockaddr_in address;// hold the specific address of the socket

    address.sin_family = AF_INET; // setting sin_family field to ensure that the address is IPV4
    address.sin_addr.s_addr = INADDR_ANY; // setting the acutal Ip address to allow any connection
    address.sin_port = htons(8080); // allocating the port number to the address

    int bind_result = ::bind(server_fd, (struct sockaddr*)&address, sizeof(address)); // binding the address to socket

    if(bind_result == -1){ // error checking bind
        std:: cerr << "Bind was not successful! " << std:: endl;
        return 1;
    }

    std:: cout<< "Bind was successful! " << bind_result <<std:: endl;

    int listen_result = listen(server_fd, 5); // backlog of 5 pending connection allowed

    if(listen_result == -1){
    std:: cerr << "Failed to listen" <<std:: endl;
        return 1;
    }

    std:: cout << "Server is listening on port 8080..." << std:: endl;

    while (true) { // To accept multiple clients 
        sockaddr_in client_address; // holds the clients address
        socklen_t client_len = sizeof(client_address); // we need to both read and write the size used for client_address

        int client_fd = accept(server_fd, (struct sockaddr*)&client_address, &client_len); // accepting connection to this server and passing through client info

        if(client_fd == -1) {
           std:: cerr << "Faild to accept connection" << std::endl;
            continue;
        }

        std::cout<< "Client connected! fd= " << client_fd << std::endl;

        std::thread client_thread(handle_client, client_fd); // creating a new thread to run client handling in parrallel with main thread
        client_thread.detach(); // ensuring that the new thread runs independently

       
    }


    close(server_fd);
    
    return 0;
}