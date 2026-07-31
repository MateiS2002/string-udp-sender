from socket import *

# Create a UDP socket
serverSocket = socket(AF_INET, SOCK_DGRAM)

# Assign IP address and port number to socket
serverSocket.bind(('', 8888))

while True:
    message, address = serverSocket.recvfrom(1024)

    print(message.decode("utf-8"))