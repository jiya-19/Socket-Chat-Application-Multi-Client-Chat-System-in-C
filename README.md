# Socket Chat Application

**Author:** Jiya Raval  
**Enrolment Number:** 230272  
**Batch:** CSE-C4  
**Semester:** 4  
**Subject:** Data Communication and Networking (DCN)

## Overview
This project is a lightweight socket-based chat application designed to demonstrate key networking concepts. It includes a multi-threaded server and a simple client with a clean user interface.

## Features
- **Authentication:** Users can log in using a username and password.  
- **Public Chat:** Messages can be broadcasted to all connected users.  
- **Private Messaging:** Send direct messages using the `@username` syntax.  
- **Thread-Safe Handling:** Ensures smooth operation with multiple clients.  
- **Graceful Disconnects:** Handles client disconnections seamlessly.

## Technical Details
- **Server:** Multi-threaded implementation in C.  
- **Client:** Lightweight and user-friendly interface.  
- **Dependencies:** Requires GCC compiler for compilation.


## How to Compile
To compile the server and client programs, use the following commands:
```bash
# Compile the server
gcc server.c -o server -lws2_32
# Compile the client
gcc client.c -o client -lws2_32
```

## How to Use
1. **Start the Server:**  
    Run the server executable:  
    ```bash
    ./server
    ```
2. **Run the Client:**  
    Launch the client executable:  
    ```bash
    ./client
    ```
3. **Log In:**  
    Use credentials from the `users.txt` file. For example:  
    ```
    Username: a  
    Password: password123
    ```

## Commands
- **Send a Public Message:** Type your message and press Enter.  
  Example: `Hello!`  
- **Send a Private Message:** Use the `@username` syntax.  
  Example: `@b Can we talk?`  
- **Exit the Chat:** Type `exit` to disconnect.


## Testing Results
- Multiple clients can connect simultaneously.  
- Efficient public and private messaging functionality.  
- Authentication with both valid and invalid credentials.
- Exits application if invalid credentials are entered.
