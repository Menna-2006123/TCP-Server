#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsaData;

    
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    cout << "Winsock initialized successfully!" << endl;

    
    SOCKET serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        IPPROTO_TCP
    );

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;

        WSACleanup();
        return 1;
    }

    cout << "TCP Socket created successfully!" << endl;

    
    sockaddr_in serverAddress;

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    result = bind(
        serverSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    if (result == SOCKET_ERROR)
    {
        cout << "Bind failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Socket bind successfully!" << endl;

    // Listen for incoming connections
    result = listen(serverSocket, SOMAXCONN);

    if (result == SOCKET_ERROR)
    {
        cout << "Listen failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Server is listening successfully!" << endl;


    cout << "Waiting for a client connection..." << endl;

    SOCKET clientSocket = accept(
        serverSocket,
        NULL,
        NULL
    );

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Accept failed! Error: "
             << WSAGetLastError() << endl;

        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected successfully!" << endl;

    char buffer[1024];

int bytesReceived = recv(
    clientSocket,
    buffer,
    sizeof(buffer) - 1,
    0
);

if (bytesReceived > 0)
{
    buffer[bytesReceived] = '\0';

    cout << "Message received from client: "
         << buffer << endl;
}
else if (bytesReceived == 0)
{
    cout << "Client disconnected!" << endl;
}
else
{
    cout << "Receive failed! Error: "
         << WSAGetLastError() << endl;
}

closesocket(clientSocket);
closesocket(serverSocket);

WSACleanup();

return 0;


}

